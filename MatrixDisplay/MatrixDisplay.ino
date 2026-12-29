// ----------------------------
// CJs Matrix - WiFi clock / message display
//
// Keep these three files together in a folder called "MatrixDisplay":
//   MatrixDisplay.ino   this file
//   web_pages.h         the web interface
//   tz_data.h           country list with time zone and daylight saving rules
// ----------------------------
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>
#include <time.h>            // Clock, time zones and NTP are built in to the ESP8266 core

// ----------------------------
// Additional Libraries - each one of these will need to be installed.
// ----------------------------
#include <MD_MAX72xx.h>  // Library used for interfacing with the 8x8x4 led matrix
#include <MD_Parola.h>   // Library used for displaying info on the matrix

#include "web_pages.h"
#include "tz_data.h"

// LED MATRIX DISPLAY DEFINITION
#define HARDWARE_TYPE MD_MAX72XX::DR1CR0RR1_HW
#define MAX_DEVICES  8 //8
#define CLK_PIN   D5  // or SCK
#define DATA_PIN  D7  // or MOSI
#define CS_PIN    D6  // or SS
#define DISPLAY_COLUMNS  (MAX_DEVICES * 8)

#define WIFI_STATION_RUNNING_OK     5       //seconds
#define WIFI_RETRY_MS               30000UL
#define WIFI_SSID_LEN_MAX           128      //bytes
#define WIFI_PASSWORD_LEN_MAX       128      //bytes
#define WIFI_AP_SSID         "MatrixDisplay"
#define WIFI_AP_GUIDE_TEXT          "Connect to MatrixDisplay through WiFi... Then go to 192.168.4.1 in a browser"
#define START_MODE_COUNTER_MAX      0x03
#define RUNNING_MODE_WIFI_AP        0x01
#define RUNNING_MODE_WIFI_STATION    0x02

#define NTP_SERVER_1  "pool.ntp.org"
#define NTP_SERVER_2  "time.google.com"
#define TIME_VALID_AFTER  1700000000L   // the clock starts near 1970 until the first NTP reply

#define EP_CAPACITY                 576     //bytes
#define EP_IDENTIFIER               0xAA
#define EP_IDENTIFIER_ADDR          0x00
#define EP_START_MODE_ADDR          0x01
#define EP_WIFI_SSID_ADDR           0x02
#define EP_WIFI_PASSWORD_ADDR       (EP_WIFI_SSID_ADDR + WIFI_SSID_LEN_MAX)
#define EP_USERNAME_ADDR     (EP_WIFI_PASSWORD_ADDR + WIFI_PASSWORD_LEN_MAX)

#define EP_SETTINGS_IDENTIFIER        0xBB
#define EP_SETTINGS_IDENTIFIER_ADDR   EP_USERNAME_ADDR
#define EP_DISPLAY_SETTINGS_ADDR      (EP_SETTINGS_IDENTIFIER_ADDR + 1)

// Time zone is stored after everything else, so existing saved settings stay valid.
#define EP_TZ_IDENTIFIER              0xCC
#define EP_TZ_IDENTIFIER_ADDR         512
#define EP_TZ_SETTINGS_ADDR           (EP_TZ_IDENTIFIER_ADDR + 1)

#define FLAG_TIME           (1 << 0)
#define FLAG_DAY            (1 << 1)
#define FLAG_DATE           (1 << 2)
#define FLAG_24_HOUR        (1 << 3)
#define FLAG_CUSTOM_MESSAGE (1 << 4)
#define FLAG_SECONDS        (1 << 5)
#define FLAG_COUNTDOWN      (1 << 6)
#define FLAG_COUNTUP        (1 << 7)
#define FLAG_IP_ADDRESS     (1 << 8)
#define DATE_FORMAT_SHIFT   9          // bits 9-10: 0=Mon D, YYYY, 1=DD/MM/YYYY, 2=DD/MM/YY

struct DisplaySettings {
  uint16_t flags;                      // FLAG_xxx above
  uint16_t duration_time;
  uint16_t duration_day;
  uint16_t duration_date;
  uint16_t duration_ip_address;
  uint16_t duration_custom_message;
  uint16_t duration_countdown;
  uint16_t duration_countup;
  uint16_t fade_time;
  uint8_t scroll_speed;
  uint8_t max_brightness;
  char custom_message[128];
  time_t countdown_target;             // UTC
  char countdown_complete_message[64];
};
static_assert(EP_DISPLAY_SETTINGS_ADDR + sizeof(DisplaySettings) <= EP_TZ_IDENTIFIER_ADDR, "DisplaySettings overlaps the time zone settings");

struct TimeZoneSettings {
  char country[3];                     // two-letter code, empty = not chosen yet
  char rule[48];                       // POSIX TZ rule, e.g. "GMT0BST,M3.5.0/1,M10.5.0"
};

static_assert(EP_TZ_SETTINGS_ADDR + sizeof(TimeZoneSettings) <= EP_CAPACITY, "EP_CAPACITY is too small");

DisplaySettings g_displaySettings;
TimeZoneSettings g_tzSettings;

MD_Parola myDisplay = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// Count-up timer variables
unsigned long g_countup_start_time = 0;
unsigned long g_countup_elapsed_time = 0;
boolean g_countup_running = false;

enum class DisplayState : uint8_t {
  FADE_IN,
  SHOWING,
  SCROLLING,
  FADE_OUT,
  NEXT_ITEM
};

enum class Values : uint8_t {
  curTime = 0,
  weekDay = 1,
  curDate = 2,
  ipAddress = 3,
  customMessage = 4,
  countdown = 5,
  countUp = 6,
  count = 7
};

typedef enum {
  E_SCROLL_SPEED_SLOW = (0),
  E_SCROLL_SPEED_MEDIUM,
  E_SCROLL_SPEED_FAST
} e_ScrollSpeed;

boolean g_dispState[(uint8_t)Values::count];

static int g_dispTextIdx = 0;
DisplayState g_displaySm = DisplayState::FADE_IN;
DisplayState g_lastDisplaySm = DisplayState::NEXT_ITEM;
uint32_t g_lastChangeTime = 0;

#define TEXT_REFRESH_MS  100          // how often the text is worked out again
static char g_text[128] = "";         // text of the current item
static int g_textItem = -1;           // which item g_text belongs to, -1 = work it out again
static uint32_t g_textTime = 0;

// What the matrix is showing now, so it is only redrawn when something changes. The
// display library also keeps a pointer to this while scrolling.
static char g_shownText[128] = "Loading...";   // printed by setup()
static bool g_isScrolling = false;
static int g_shownBrightness = -1;

const char* const weekDays[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
const char* const monthNames[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

/* Wifi credentials are configurated at runtime and stored on EEPROM */
char ssid[33];       // 32 characters is the WiFi maximum
char password[65];

// Web server
ESP8266WebServer apserver(80);

static bool g_wifiStarted = false;
static unsigned long g_lastConnectTry = 0;
static int g_lastWifiStatus = -1;

static uint8_t g_runningMode = RUNNING_MODE_WIFI_AP;
static boolean g_isWifiStationOk = false;
static int g_wifiSsidID = -1;

typedef String (*TemplateResolver)(const char* key);

int LocalGetScrollSpeedMs(uint8_t type);
bool needsScroll(const char* text);
void startScroll(const char* text, uint8_t speed);
void showText(const char* text);
void clearDisplay(void);
void setBrightness(uint8_t level);
const char* itemText(int item);
void buildText(Values item, char* buf, size_t size);
void updateDisplayStates(void);
void initializeDefaultDisplaySettings(void);
void loadDisplaySettings(void);
void loadTimeZone(void);
bool isValidTimeZone(const String& country, const String& rule);
bool isTimeValid(void);
void maintainWifi(void);
void statemachine(void);
String htmlEscape(const String& in);
String noValues(const char* key);
String settingsValue(const char* key);
String networksValue(const char* key);
String passwordValue(const char* key);
void sendTemplate(PGM_P tpl, TemplateResolver resolve);
void sendPage(PGM_P body, TemplateResolver resolve);
uint16_t argMs(const char* name, uint16_t minimum);
void restartAfter(unsigned long ms);
void handleWebRoot(void);
void handleSelectNetwork(void);
void handleInputPassword(void);
void handleConnectWifi(void);
void handleNotFound(void);
void handleSettings(void);
void handleSaveSettings(void);
void handleTzJs(void);
void handleConfirmResetPage(void);
void handleFactoryReset(void);
void handleStartTimer(void);
void handleStopTimer(void);
void handleResetTimer(void);
void handleGetTimer(void);

// ============================================================
// Setup
// ============================================================
void setup() {
  delay(1000);
  Serial.begin(115200);

  //initialize the LED MAtrix 8, 8x8
  myDisplay.begin();
  myDisplay.setZoneEffect(0, true, PA_FLIP_LR);
  myDisplay.setIntensity(0);
  myDisplay.setTextAlignment(PA_CENTER);
  myDisplay.displayClear();
  myDisplay.print(g_shownText);
  delay(1000);

  Serial.println(F("Checking EEPROM for settings..."));
  EEPROM.begin(EP_CAPACITY);
  uint8_t epId = EEPROM.read(EP_IDENTIFIER_ADDR);

  if (epId != EP_IDENTIFIER)
  {
    // This is a true factory reset or first boot.
    Serial.print(F("EEPROM has wrong ID: ")); Serial.println(epId, DEC);
    EEPROM.write(EP_IDENTIFIER_ADDR, EP_IDENTIFIER);
    EEPROM.write(EP_START_MODE_ADDR, 0x00);
    EEPROM.write(EP_TZ_IDENTIFIER_ADDR, 0x00);
    initializeDefaultDisplaySettings(); // This also commits the main identifier.
  }
  else
  {
    // Every boot counts down; 5 seconds of running sets it back to the maximum.
    // So switching off and on quickly three times brings back Access Point mode.
    uint8_t startMode = EEPROM.read(EP_START_MODE_ADDR);
    Serial.print(F("Start mode counter: ")); Serial.println(startMode, DEC);
    if (startMode > 0) {
      startMode--;
      EEPROM.write(EP_START_MODE_ADDR, startMode);
      EEPROM.commit();
    }

    if (startMode > 0) {
      g_runningMode = RUNNING_MODE_WIFI_STATION;
      for (int i = 0; i < (int)sizeof(ssid) - 1; i++) ssid[i] = EEPROM.read(EP_WIFI_SSID_ADDR + i);
      for (int i = 0; i < (int)sizeof(password) - 1; i++) password[i] = EEPROM.read(EP_WIFI_PASSWORD_ADDR + i);

      // An empty password is fine (open network); 1-7 characters can never be valid.
      size_t passLen = strlen(password);
      if (strlen(ssid) == 0 || (passLen > 0 && passLen < 8)) {
        Serial.println(F("Invalid WiFi credentials in EEPROM, falling back to AP mode."));
        g_runningMode = RUNNING_MODE_WIFI_AP;
      }
    }
    loadDisplaySettings();
  }

  loadTimeZone();
  updateDisplayStates();
  configTime(g_tzSettings.rule, NTP_SERVER_1, NTP_SERVER_2);

  apserver.on("/", handleWebRoot);
  apserver.on("/home", handleWebRoot);
  apserver.on("/select-network", handleSelectNetwork);
  apserver.on("/input-password", handleInputPassword);
  apserver.on("/connect-wifi", HTTP_POST, handleConnectWifi);
  apserver.on("/settings", handleSettings);
  apserver.on("/save-settings", HTTP_POST, handleSaveSettings);
  apserver.on("/tz.js", handleTzJs);
  apserver.on("/confirm-reset", handleConfirmResetPage);
  apserver.on("/factory-reset", HTTP_POST, handleFactoryReset);
  apserver.on("/start-timer", handleStartTimer);
  apserver.on("/stop-timer", handleStopTimer);
  apserver.on("/reset-timer", handleResetTimer);
  apserver.on("/get-timer", handleGetTimer);
  apserver.onNotFound(handleNotFound);

  WiFi.persistent(false);   // credentials are kept in our own EEPROM area
  if (g_runningMode == RUNNING_MODE_WIFI_AP)
  {
    Serial.println(F("WIFI Access Point mode"));
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_AP_SSID);
    startScroll(WIFI_AP_GUIDE_TEXT, E_SCROLL_SPEED_MEDIUM);
  } else {
    Serial.println(F("WIFI Client mode"));
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
  }
  apserver.begin();
}

// ============================================================
// Main loop
// ============================================================
void loop() {
  if (g_countup_running) {
    g_countup_elapsed_time = millis() - g_countup_start_time;
  }

  if (g_runningMode == RUNNING_MODE_WIFI_STATION)
  {
    if (!g_isWifiStationOk && millis() > WIFI_STATION_RUNNING_OK * 1000UL)
    {
      g_isWifiStationOk = true;
      EEPROM.write(EP_START_MODE_ADDR, START_MODE_COUNTER_MAX);
      EEPROM.commit();
    }

    maintainWifi();

    uint8_t enabled_modes = 0;
    int single_mode_idx = -1;
    for (int i = 0; i < (int)Values::count; i++) {
      if (g_dispState[i]) {
        enabled_modes++;
        single_mode_idx = i;
      }
    }

    if (enabled_modes > 1) {
      statemachine();
    } else if (enabled_modes == 1) {
      const char* text = itemText(single_mode_idx);
      setBrightness(g_displaySettings.max_brightness);
      if (!needsScroll(text)) {
        showText(text);
      } else if (!g_isScrolling || strcmp(text, g_shownText) != 0 || myDisplay.displayAnimate()) {
        startScroll(text, g_displaySettings.scroll_speed);
      }
    } else {
      clearDisplay();
    }
  }
  else  //WIFI Access Point mode
  {
    if (myDisplay.displayAnimate()) {
      startScroll(WIFI_AP_GUIDE_TEXT, E_SCROLL_SPEED_MEDIUM);
    }
  }
  apserver.handleClient();
  delay(1);   // lets the WiFi radio and CPU idle, so the board runs cooler
}

// Connects in the background, and keeps retrying for as long as the network is missing.
void maintainWifi() {
  int s = WiFi.status();

  if (s != g_lastWifiStatus) {
    Serial.print(F("WiFi status: ")); Serial.println(s);
    g_lastWifiStatus = s;
    if (s == WL_CONNECTED) {
      Serial.print(F("Connected to ")); Serial.println(ssid);
      Serial.print(F("IP address: ")); Serial.println(WiFi.localIP());
      configTime(g_tzSettings.rule, NTP_SERVER_1, NTP_SERVER_2);  // ask for the time straight away
    }
  }

  if (s == WL_CONNECTED) {
    g_lastConnectTry = millis();   // after a drop, give auto-reconnect a chance first
  } else if (!g_wifiStarted || millis() - g_lastConnectTry >= WIFI_RETRY_MS) {
    Serial.println(F("Connecting as wifi station..."));
    if (g_wifiStarted) WiFi.disconnect();
    g_wifiStarted = true;
    g_lastConnectTry = millis();
    WiFi.begin(ssid, password);
  }
}

// ============================================================
// Display
// ============================================================
int LocalGetScrollSpeedMs(uint8_t type)
{
  switch (type)
  {
    case E_SCROLL_SPEED_MEDIUM: return 50;
    case E_SCROLL_SPEED_FAST:   return 25;
    default:                    return 100;
  }
}

// True if the text is wider than the matrix (measured in LED columns, not characters).
bool needsScroll(const char* text) {
  return myDisplay.getTextColumns(text) > DISPLAY_COLUMNS;
}

void startScroll(const char* text, uint8_t speed) {
  strlcpy(g_shownText, text, sizeof(g_shownText));
  g_isScrolling = true;
  myDisplay.displayScroll(g_shownText, PA_CENTER, PA_SCROLL_RIGHT, LocalGetScrollSpeedMs(speed));
}

void showText(const char* text) {
  if (!g_isScrolling && strcmp(text, g_shownText) == 0) return;
  strlcpy(g_shownText, text, sizeof(g_shownText));
  g_isScrolling = false;
  myDisplay.print(g_shownText);
}

void clearDisplay() {
  if (!g_isScrolling && g_shownText[0] == '\0') return;
  g_shownText[0] = '\0';
  g_isScrolling = false;
  myDisplay.displayClear();
}

void setBrightness(uint8_t level) {
  if (level == g_shownBrightness) return;
  g_shownBrightness = level;
  myDisplay.setIntensity(level);
}

void statemachine() {
  uint16_t fade_time = g_displaySettings.fade_time;
  if (fade_time == 0) fade_time = 1; // prevent division by zero
  const uint8_t max_brightness = g_displaySettings.max_brightness;
  const char* text = itemText(g_dispTextIdx);

  if (g_displaySm != g_lastDisplaySm) {
    g_lastChangeTime = millis();
    g_lastDisplaySm = g_displaySm;
  }
  unsigned long elapsed = millis() - g_lastChangeTime;

  switch (g_displaySm) {
    case DisplayState::FADE_IN:
      if (needsScroll(text)) {
        setBrightness(max_brightness);
        startScroll(text, g_displaySettings.scroll_speed);
        g_displaySm = DisplayState::SCROLLING;
      } else {
        showText(text);
        if (elapsed < fade_time) {
          setBrightness(map(elapsed, 0, fade_time, 0, max_brightness));
        } else {
          setBrightness(max_brightness);
          g_displaySm = DisplayState::SHOWING;
        }
      }
      break;

    case DisplayState::SHOWING:
    {
      if (needsScroll(text)) {   // e.g. a countdown just finished and its message is long
        g_displaySm = DisplayState::FADE_IN;
        break;
      }
      showText(text);
      uint16_t display_time = 5000;
      switch ((Values)g_dispTextIdx)
      {
        case Values::curTime:       display_time = g_displaySettings.duration_time; break;
        case Values::weekDay:       display_time = g_displaySettings.duration_day; break;
        case Values::curDate:       display_time = g_displaySettings.duration_date; break;
        case Values::ipAddress:     display_time = g_displaySettings.duration_ip_address; break;
        case Values::customMessage: display_time = g_displaySettings.duration_custom_message; break;
        case Values::countdown:     display_time = g_displaySettings.duration_countdown; break;
        case Values::countUp:       display_time = g_displaySettings.duration_countup; break;
        default: break;
      }
      if (elapsed > display_time || !g_dispState[g_dispTextIdx]) {
        g_displaySm = DisplayState::FADE_OUT;
      }
      break;
    }

    case DisplayState::SCROLLING:
      if (myDisplay.displayAnimate()) {
        g_displaySm = DisplayState::NEXT_ITEM;
      }
      break;

    case DisplayState::FADE_OUT:
      showText(text);
      if (elapsed < fade_time) {
        setBrightness(map(elapsed, 0, fade_time, max_brightness, 0));
      } else {
        setBrightness(0);
        g_displaySm = DisplayState::NEXT_ITEM;
      }
      break;

    case DisplayState::NEXT_ITEM:
      for (int n = 0; n < (int)Values::count; n++) {
        g_dispTextIdx = (g_dispTextIdx + 1) % (int)Values::count;
        if (g_dispState[g_dispTextIdx]) break;
      }
      clearDisplay();
      g_displaySm = DisplayState::FADE_IN;
      break;
  }
}

bool isTimeValid() {
  return time(nullptr) > TIME_VALID_AFTER;
}

// Text for one item, worked out at most every TEXT_REFRESH_MS.
const char* itemText(int item) {
  if (item != g_textItem || millis() - g_textTime >= TEXT_REFRESH_MS) {
    g_textItem = item;
    g_textTime = millis();
    buildText((Values)item, g_text, sizeof(g_text));
  }
  return g_text;
}

// localtime_r() applies the chosen country's offset and daylight saving.
void buildText(Values item, char* buf, size_t size) {
  // Items that do not need the clock
  if (item == Values::customMessage) {
    strlcpy(buf, g_displaySettings.custom_message, size);
    return;
  }
  if (item == Values::ipAddress) {
    IPAddress ip = WiFi.localIP();
    snprintf_P(buf, size, PSTR("%d.%d.%d.%d"), ip[0], ip[1], ip[2], ip[3]);
    return;
  }
  if (item == Values::countUp) {
    unsigned long secs = g_countup_elapsed_time / 1000;
    snprintf_P(buf, size, PSTR("%02lu:%02lu:%02lu"), secs / 3600, (secs % 3600) / 60, secs % 60);
    return;
  }

  if (!isTimeValid()) {
    strlcpy(buf, (WiFi.status() == WL_CONNECTED) ? "Syncing..." : "WiFi...", size);
    return;
  }
  time_t now = time(nullptr);

  if (item == Values::countdown) {
    long diff = (long)(g_displaySettings.countdown_target - now);
    if (diff <= 0) {
      const char* done = g_displaySettings.countdown_complete_message;
      strlcpy(buf, done[0] ? done : "Time's Up!", size);
      return;
    }
    int days = diff / 86400;
    int hours = (diff % 86400) / 3600;
    int minutes = (diff % 3600) / 60;
    int secs = diff % 60;
    if (days > 0)         snprintf_P(buf, size, PSTR("%dd %dh"), days, hours);
    else if (hours > 0)   snprintf_P(buf, size, PSTR("%dh %dm"), hours, minutes);
    else if (minutes > 0) snprintf_P(buf, size, PSTR("%dm %ds"), minutes, secs);
    else                  snprintf_P(buf, size, PSTR("%ds"), secs);
    return;
  }

  struct tm t;
  localtime_r(&now, &t);

  if (item == Values::weekDay) {
    strlcpy(buf, weekDays[t.tm_wday], size);
  } else if (item == Values::curDate) {
    int year = t.tm_year + 1900;
    switch ((g_displaySettings.flags >> DATE_FORMAT_SHIFT) & 0x3) {
      case 1:  snprintf_P(buf, size, PSTR("%02d/%02d/%d"), t.tm_mday, t.tm_mon + 1, year); break;
      case 2:  snprintf_P(buf, size, PSTR("%02d/%02d/%02d"), t.tm_mday, t.tm_mon + 1, year % 100); break;
      default: snprintf_P(buf, size, PSTR("%s %d, %d"), monthNames[t.tm_mon], t.tm_mday, year); break;
    }
  } else {   // time
    bool seconds = g_displaySettings.flags & FLAG_SECONDS;
    if (g_displaySettings.flags & FLAG_24_HOUR) {
      if (seconds) snprintf_P(buf, size, PSTR("%02d:%02d:%02d"), t.tm_hour, t.tm_min, t.tm_sec);
      else         snprintf_P(buf, size, PSTR("%02d:%02d"), t.tm_hour, t.tm_min);
    } else {
      const char* ampm = (t.tm_hour >= 12) ? "PM" : "AM";
      int hour12 = (t.tm_hour % 12 == 0) ? 12 : t.tm_hour % 12;
      if (seconds) snprintf_P(buf, size, PSTR("%d:%02d:%02d %s"), hour12, t.tm_min, t.tm_sec, ampm);
      else         snprintf_P(buf, size, PSTR("%d:%02d %s"), hour12, t.tm_min, ampm);
    }
  }
}

// ============================================================
// Saved settings
// ============================================================
void updateDisplayStates() {
  const uint16_t f = g_displaySettings.flags;
  g_dispState[(uint8_t)Values::curTime]       = (f & FLAG_TIME) != 0;
  g_dispState[(uint8_t)Values::weekDay]       = (f & FLAG_DAY) != 0;
  g_dispState[(uint8_t)Values::curDate]       = (f & FLAG_DATE) != 0;
  g_dispState[(uint8_t)Values::ipAddress]     = (f & FLAG_IP_ADDRESS) != 0;
  g_dispState[(uint8_t)Values::customMessage] = (f & FLAG_CUSTOM_MESSAGE) != 0;
  g_dispState[(uint8_t)Values::countdown]     = (f & FLAG_COUNTDOWN) != 0;
  g_dispState[(uint8_t)Values::countUp]       = (f & FLAG_COUNTUP) != 0;

  // Start with the first enabled item
  for (int i = 0; i < (int)Values::count; i++) {
    if (g_dispState[i]) { g_dispTextIdx = i; break; }
  }
  g_displaySm = DisplayState::FADE_IN;
  g_lastDisplaySm = DisplayState::NEXT_ITEM;
  g_textItem = -1;
}

void initializeDefaultDisplaySettings() {
  Serial.println(F("Initializing default display settings..."));
  memset(&g_displaySettings, 0, sizeof(g_displaySettings));
  g_displaySettings.flags = FLAG_TIME;
  g_displaySettings.duration_time = 5000;
  g_displaySettings.duration_day = 5000;
  g_displaySettings.duration_date = 5000;
  g_displaySettings.duration_ip_address = 5000;
  g_displaySettings.duration_custom_message = 5000;
  g_displaySettings.duration_countdown = 5000;
  g_displaySettings.duration_countup = 5000;
  g_displaySettings.countdown_target = 0;
  g_displaySettings.fade_time = 200;
  g_displaySettings.scroll_speed = E_SCROLL_SPEED_MEDIUM;
  g_displaySettings.max_brightness = 15;
  strcpy(g_displaySettings.custom_message, "Hello World!");
  strcpy(g_displaySettings.countdown_complete_message, "Time's Up!");
  EEPROM.write(EP_SETTINGS_IDENTIFIER_ADDR, EP_SETTINGS_IDENTIFIER);
  EEPROM.put(EP_DISPLAY_SETTINGS_ADDR, g_displaySettings);
  EEPROM.commit();
}

void loadDisplaySettings() {
  if (EEPROM.read(EP_SETTINGS_IDENTIFIER_ADDR) != EP_SETTINGS_IDENTIFIER) {
    initializeDefaultDisplaySettings();
    return;
  }
  EEPROM.get(EP_DISPLAY_SETTINGS_ADDR, g_displaySettings);
  g_displaySettings.custom_message[sizeof(g_displaySettings.custom_message) - 1] = '\0';
  g_displaySettings.countdown_complete_message[sizeof(g_displaySettings.countdown_complete_message) - 1] = '\0';
}

void loadTimeZone() {
  if (EEPROM.read(EP_TZ_IDENTIFIER_ADDR) == EP_TZ_IDENTIFIER) {
    EEPROM.get(EP_TZ_SETTINGS_ADDR, g_tzSettings);
    g_tzSettings.country[sizeof(g_tzSettings.country) - 1] = '\0';
    g_tzSettings.rule[sizeof(g_tzSettings.rule) - 1] = '\0';
    if (isValidTimeZone(g_tzSettings.country, g_tzSettings.rule)) return;
  }
  // Nothing chosen yet: UTC until a country is picked on the settings page.
  memset(&g_tzSettings, 0, sizeof(g_tzSettings));
  strcpy(g_tzSettings.rule, "UTC0");
}

// Only accept what the country list can produce.
bool isValidTimeZone(const String& country, const String& rule) {
  if (country.length() != 2 || !isupper(country[0]) || !isupper(country[1])) return false;
  if (rule.length() < 4 || rule.length() >= sizeof(g_tzSettings.rule)) return false;
  for (size_t i = 0; i < rule.length(); i++) {
    char c = rule[i];
    if (!isalnum(c) && !strchr("<>+-:,./", c)) return false;
  }
  return true;
}

// ============================================================
// Web server helpers
// ============================================================
String htmlEscape(const String& in) {
  String out;
  out.reserve(in.length() + 16);
  for (size_t i = 0; i < in.length(); i++) {
    char c = in[i];
    switch (c) {
      case '&':  out += F("&amp;");  break;
      case '<':  out += F("&lt;");   break;
      case '>':  out += F("&gt;");   break;
      case '"':  out += F("&quot;"); break;
      case '\'': out += F("&#39;");  break;
      default:   out += c;
    }
  }
  return out;
}

// Streams a page from flash about 1 KB at a time, replacing each {{key}}. Building the
// settings page as one String would take most of the ESP8266's free memory.
void sendTemplate(PGM_P tpl, TemplateResolver resolve) {
  String out;
  out.reserve(1200);
  char c;
  while ((c = pgm_read_byte(tpl)) != '\0') {
    if (c == '{' && pgm_read_byte(tpl + 1) == '{') {
      tpl += 2;
      char key[40];
      size_t n = 0;
      while ((c = pgm_read_byte(tpl)) != '\0' && c != '}') {
        if (n < sizeof(key) - 1) key[n++] = c;
        tpl++;
      }
      key[n] = '\0';
      if (c == '}') tpl += 2;
      out += resolve(key);
    } else {
      out += c;
      tpl++;
    }
    if (out.length() >= 1024) {
      apserver.sendContent(out);
      out = "";      // keeps its buffer
      yield();
    }
  }
  if (out.length() > 0) apserver.sendContent(out);
}

void sendPage(PGM_P body, TemplateResolver resolve) {
  apserver.sendHeader(F("Cache-Control"), F("no-store"));
  apserver.setContentLength(CONTENT_LENGTH_UNKNOWN);
  apserver.send(200, "text/html", "");
  sendTemplate(PAGE_HEAD, noValues);
  sendTemplate(body, resolve);
  sendTemplate(PAGE_FOOT, noValues);
  apserver.sendContent("");   // end of page
}

String noValues(const char*) {
  return String();
}

void restartAfter(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) delay(10);
  ESP.restart();
}

// ============================================================
// Settings page
// ============================================================
String settingsValue(const char* key) {
  const DisplaySettings& s = g_displaySettings;
  const uint8_t date_format = (s.flags >> DATE_FORMAT_SHIFT) & 0x3;
#define KEY(name) (strcmp_P(key, PSTR(name)) == 0)
#define CHECKED(cond)  String((cond) ? "checked" : "")
#define SELECTED(cond) String((cond) ? "selected" : "")

  if (KEY("tz_country")) return String(g_tzSettings.country);
  if (KEY("tz_version")) return String(F(TZ_DATA_VERSION));
  if (KEY("tz_rule_js")) {
    // Goes inside a script, where only < and > need care
    String rule = g_tzSettings.country[0] ? g_tzSettings.rule : "";
    rule.replace("<", "\\x3c");
    rule.replace(">", "\\x3e");
    return rule;
  }
  if (KEY("device_time")) {
    if (!isTimeValid()) return String(F("not set yet (needs internet)"));
    char buf[48];
    time_t now = time(nullptr);
    struct tm t;
    localtime_r(&now, &t);
    strftime(buf, sizeof(buf), "%a %d %b %Y, %H:%M (UTC%z)", &t);
    return String(buf);
  }

  if (KEY("time_checked"))           return CHECKED(s.flags & FLAG_TIME);
  if (KEY("day_checked"))            return CHECKED(s.flags & FLAG_DAY);
  if (KEY("date_checked"))           return CHECKED(s.flags & FLAG_DATE);
  if (KEY("ip_address_checked"))     return CHECKED(s.flags & FLAG_IP_ADDRESS);
  if (KEY("custom_message_checked")) return CHECKED(s.flags & FLAG_CUSTOM_MESSAGE);
  if (KEY("countdown_checked"))      return CHECKED(s.flags & FLAG_COUNTDOWN);
  if (KEY("countup_checked"))        return CHECKED(s.flags & FLAG_COUNTUP);
  if (KEY("show_seconds_checked"))   return CHECKED(s.flags & FLAG_SECONDS);
  if (KEY("12hr_selected"))          return SELECTED(!(s.flags & FLAG_24_HOUR));
  if (KEY("24hr_selected"))          return SELECTED(s.flags & FLAG_24_HOUR);
  if (KEY("date_format_0_selected")) return SELECTED(date_format == 0);
  if (KEY("date_format_1_selected")) return SELECTED(date_format == 1);
  if (KEY("date_format_2_selected")) return SELECTED(date_format == 2);
  if (KEY("scroll_slow_selected"))   return SELECTED(s.scroll_speed == E_SCROLL_SPEED_SLOW);
  if (KEY("scroll_medium_selected")) return SELECTED(s.scroll_speed == E_SCROLL_SPEED_MEDIUM);
  if (KEY("scroll_fast_selected"))   return SELECTED(s.scroll_speed == E_SCROLL_SPEED_FAST);

  if (KEY("duration_time"))           return String(s.duration_time);
  if (KEY("duration_day"))            return String(s.duration_day);
  if (KEY("duration_date"))           return String(s.duration_date);
  if (KEY("duration_ip_address"))     return String(s.duration_ip_address);
  if (KEY("duration_custom_message")) return String(s.duration_custom_message);
  if (KEY("duration_countdown"))      return String(s.duration_countdown);
  if (KEY("duration_countup"))        return String(s.duration_countup);
  if (KEY("fade_time"))               return String(s.fade_time);
  if (KEY("max_brightness"))          return String(s.max_brightness);

  if (KEY("custom_message"))             return htmlEscape(s.custom_message);
  if (KEY("countdown_complete_message")) return htmlEscape(s.countdown_complete_message);
  if (KEY("countdown_target_dt")) {
    if (s.countdown_target < 100000) return String();   // not set
    char buf[24];
    struct tm t;
    localtime_r(&s.countdown_target, &t);
    strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M", &t);
    return String(buf);
  }
#undef KEY
#undef CHECKED
#undef SELECTED

  Serial.print(F("Unknown template key: ")); Serial.println(key);
  return String();
}

void handleSettings()
{
  sendPage(PAGE_SETTINGS, settingsValue);
}

// The country list. The version in its address lets browsers cache it safely.
void handleTzJs()
{
  apserver.sendHeader(F("Cache-Control"), F("max-age=604800"));
  apserver.send_P(200, PSTR("application/javascript; charset=utf-8"), TZ_JS);
}

uint16_t argMs(const char* name, uint16_t minimum) {
  return (uint16_t)constrain(apserver.arg(name).toInt(), (long)minimum, 65000L);
}

void handleSaveSettings()
{
  Serial.println(F("Saving settings"));
  DisplaySettings& s = g_displaySettings;

  // Time zone first: the countdown target below is entered in local time.
  String country = apserver.arg("tz_country");
  String rule = apserver.arg("tz_rule");
  if (isValidTimeZone(country, rule)) {
    strlcpy(g_tzSettings.country, country.c_str(), sizeof(g_tzSettings.country));
    strlcpy(g_tzSettings.rule, rule.c_str(), sizeof(g_tzSettings.rule));
    setTZ(g_tzSettings.rule);
    EEPROM.write(EP_TZ_IDENTIFIER_ADDR, EP_TZ_IDENTIFIER);
    EEPROM.put(EP_TZ_SETTINGS_ADDR, g_tzSettings);
    Serial.print(F("  time zone: ")); Serial.print(country); Serial.print(F(" ")); Serial.println(rule);
  }

  s.flags = 0;
  if (apserver.arg("time") == "1")              s.flags |= FLAG_TIME;
  if (apserver.arg("day") == "1")               s.flags |= FLAG_DAY;
  if (apserver.arg("date") == "1")              s.flags |= FLAG_DATE;
  if (apserver.arg("ip_address") == "1")        s.flags |= FLAG_IP_ADDRESS;
  if (apserver.arg("clock_format") == "24")     s.flags |= FLAG_24_HOUR;
  if (apserver.arg("custom_message_cb") == "1") s.flags |= FLAG_CUSTOM_MESSAGE;
  if (apserver.arg("show_seconds") == "1")      s.flags |= FLAG_SECONDS;
  if (apserver.arg("countdown") == "1")         s.flags |= FLAG_COUNTDOWN;
  if (apserver.arg("countup") == "1")           s.flags |= FLAG_COUNTUP;
  s.flags |= constrain(apserver.arg("date_format").toInt(), 0L, 2L) << DATE_FORMAT_SHIFT;

  s.duration_time           = argMs("duration_time", 5000);
  s.duration_day            = argMs("duration_day", 5000);
  s.duration_date           = argMs("duration_date", 5000);
  s.duration_ip_address     = argMs("duration_ip_address", 5000);
  s.duration_custom_message = argMs("duration_custom_message", 5000);
  s.duration_countdown      = argMs("duration_countdown", 5000);
  s.duration_countup        = argMs("duration_countup", 5000);
  s.fade_time               = argMs("fade_time", 200);
  s.scroll_speed   = constrain(apserver.arg("scroll_speed").toInt(), 0L, 2L);
  s.max_brightness = constrain(apserver.arg("max_brightness").toInt(), 0L, 15L);
  strlcpy(s.custom_message, apserver.arg("custom_message").c_str(), sizeof(s.custom_message));
  strlcpy(s.countdown_complete_message, apserver.arg("countdown_complete_message").c_str(), sizeof(s.countdown_complete_message));

  int year, month, day, hour, minute;
  s.countdown_target = 0;
  if (sscanf(apserver.arg("countdown_target_dt").c_str(), "%d-%d-%dT%d:%d", &year, &month, &day, &hour, &minute) == 5) {
    struct tm t = {};
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_isdst = -1;                 // let the time zone rule decide
    s.countdown_target = mktime(&t);
  }

  EEPROM.write(EP_SETTINGS_IDENTIFIER_ADDR, EP_SETTINGS_IDENTIFIER);
  EEPROM.put(EP_DISPLAY_SETTINGS_ADDR, s);
  if (!EEPROM.commit()) Serial.println(F("  EEPROM write failed"));

  updateDisplayStates();

  apserver.sendHeader("Location", "/settings", true);
  apserver.send(303, "text/plain", "");
}

// ============================================================
// Other pages
// ============================================================
void handleWebRoot()          { sendPage(PAGE_ROOT, noValues); }
void handleConfirmResetPage() { sendPage(PAGE_CONFIRM_RESET, noValues); }
void handleNotFound()         { apserver.send(404, "text/plain", "Page Not found"); }

void handleFactoryReset()
{
  Serial.println(F("Performing factory reset..."));
  for (int i = 0; i < EP_CAPACITY; i++) EEPROM.write(i, 0x00);   // includes the WiFi password
  EEPROM.commit();
  sendPage(PAGE_RESET_DONE, noValues);
  restartAfter(3000);
}

void handleStartTimer() {
  if (!g_countup_running) {
    g_countup_start_time = millis() - g_countup_elapsed_time;
    g_countup_running = true;
  }
  apserver.send(200, "text/plain", "Timer started");
}

void handleStopTimer() {
  if (g_countup_running) {
    g_countup_elapsed_time = millis() - g_countup_start_time;
    g_countup_running = false;
  }
  apserver.send(200, "text/plain", "Timer stopped");
}

void handleResetTimer() {
  g_countup_start_time = 0;
  g_countup_elapsed_time = 0;
  g_countup_running = false;
  apserver.send(200, "text/plain", "Timer reset");
}

void handleGetTimer() {
  unsigned long ms = g_countup_running ? millis() - g_countup_start_time : g_countup_elapsed_time;
  String json = "{\"time\": " + String(ms) + ", \"running\": " + (g_countup_running ? "true" : "false") + "}";
  apserver.send(200, "application/json", json);
}

String networksValue(const char*) {
  int found = WiFi.scanNetworks(/*async=*/false, /*hidden=*/false);
  Serial.printf_P(PSTR("%d networks found\r\n"), found);
  if (found <= 0) return String(F("<tr><td>No networks found. Press REFRESH to try again.</td></tr>"));

  if (found > 20) found = 20;   // plenty, and keeps memory use bounded
  String rows;
  rows.reserve(found * 160);
  for (int i = 0; i < found; i++) {
    int32_t rssi = WiFi.RSSI(i);
    const char* bars = rssi >= -60 ? "&#9602;&#9604;&#9606;&#9608;" : rssi >= -70 ? "&#9602;&#9604;&#9606;" : rssi >= -80 ? "&#9602;&#9604;" : "&#9602;";
    rows += "<tr onclick='getId(" + String(i) + ")'><td class='table-underline'>" + htmlEscape(WiFi.SSID(i));
    if (WiFi.encryptionType(i) == ENC_TYPE_NONE) rows += F(" (open)");
    rows += "</td><td class='signal'>" + String(bars) + "</td></tr>";
  }
  return rows;
}

void handleSelectNetwork()
{
  sendPage(PAGE_SELECT_NETWORK, networksValue);
}

String passwordValue(const char*) {
  return htmlEscape(WiFi.SSID(g_wifiSsidID));
}

void handleInputPassword()
{
  g_wifiSsidID = apserver.hasArg("id") ? apserver.arg("id").toInt() : -1;
  if (g_wifiSsidID < 0 || WiFi.SSID(g_wifiSsidID).length() == 0) {
    apserver.sendHeader("Location", "/select-network", true);
    apserver.send(303, "text/plain", "");
    return;
  }
  sendPage(PAGE_INPUT_PASSWORD, passwordValue);
}

void handleConnectWifi()
{
  String newSsid = g_wifiSsidID >= 0 ? WiFi.SSID(g_wifiSsidID) : String();
  String newPass = apserver.arg("password");
  bool passOk = newPass.length() == 0 || (newPass.length() >= 8 && newPass.length() <= 64);

  if (newSsid.length() == 0 || !passOk) {
    apserver.send(400, "text/plain", "Invalid SSID or password (passwords are 8 to 64 characters). Go back and try again.");
    return;
  }

  Serial.print(F("Saving WiFi network: ")); Serial.println(newSsid);
  for (size_t i = 0; i <= newSsid.length(); i++) EEPROM.write(EP_WIFI_SSID_ADDR + i, newSsid.c_str()[i]);
  for (size_t i = 0; i <= newPass.length(); i++) EEPROM.write(EP_WIFI_PASSWORD_ADDR + i, newPass.c_str()[i]);
  EEPROM.write(EP_START_MODE_ADDR, START_MODE_COUNTER_MAX);
  EEPROM.commit();

  sendPage(PAGE_WIFI_CONNECTED, noValues);
  restartAfter(3000);
}
