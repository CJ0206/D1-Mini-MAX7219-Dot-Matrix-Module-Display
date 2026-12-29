# D1 Mini - MAX7219 Dot Matrix Module Display <a href='https://ko-fi.com/christianjameswatkins' target='_blank'><img height='35' align='right' style='border:0px;height:46px;' src='https://storage.ko-fi.com/cdn/kofi1.png?v1' border='0' alt='Buy Me a Coffee at ko-fi.com' /></a>

This project creates a versatile WiFi-enabled clock and message display using a WEMOS D1 Mini and two 32x8 (cascaded 4x 8x8) MAX7219 dot matrix modules.

![D1 Mini - MAX7219 Dot Matrix Module Display](D1%20Mini%20-%20MAX7219%20Dot%20Matrix%20Module%20Display.png)

## Features

*   Displays Time (12/24h format, with optional seconds), Day of the week, and Date.
*   Searchable country list that sets the time zone, with automatic daylight saving.
*   Shows a custom user-defined message.
*   Features a countdown timer to a specific date and time.
*   Features a count-up timer with start/stop/reset.
*   Built-in Web Interface for configuration:
    *   Initial setup via WiFi Access Point mode.
    *   Connects to your local WiFi network.
    *   All display settings can be configured on-the-fly through the web UI.
*   Settings are saved to EEPROM, so they persist after power loss.
*   Factory reset option to clear all settings.

## Hardware Required

You will need the following components:

*   **1 x WEMOS D1 Mini (or compatible ESP8266 board):**
    *   Can be purchased here: [D1 Mini (USB-C/Micro)](https://www.aliexpress.com/item/1005007364969950.html)
*   **2 x MAX7219 Dot Matrix Module 32x8 (4-in-1):**
    *   Can be purchased here: [MAX7219 Dot Matrix Module](https://www.aliexpress.com/item/1005008005112441.html)
*   Connecting wires.
*   A 5V power supply (if you use the same board linked above a standard USB port should work).

## Wiring Instructions

The MAX7219 modules need to be connected to the D1 Mini. The modules are daisy-chained, meaning the output of the first module connects to the input of the second.

**1. Connect the D1 Mini to the first 32x8 module:**

| D1 Mini Pin | MAX7219 Pin |
| :---------- | :---------- |
| `D7` (MOSI) | `DIN`       |
| `D6` (CS)   | `CS`        |
| `D5` (SCK)  | `CLK`       |
| `5V`        | `VCC`       |
| `GND`       | `GND`       |

**2. Connect the first module to the second module:**

Connect the `DOUT`, `CS`, `CLK`, `VCC`, and `GND` pins on the output side of the first module to the corresponding input pins (`DIN`, `CS`, `CLK`, `VCC`, `GND`) of the second module.


## Display Hardware Configuration

The MAX7219 Dot Matrix modules come from various manufacturers and may have different internal wiring. To support this, the `MD_MAX72xx` library provides a `HARDWARE_TYPE` setting in the `MatrixDisplay.ino` file.

### Choosing a `HARDWARE_TYPE`

In `MatrixDisplay.ino`, you will find this line:
```c++
#define HARDWARE_TYPE MD_MAX72XX::DR1CR0RR1_HW
```

If your display appears scrambled or does not work correctly, you may need to change this value. The most common types for modules found on Amazon, AliExpress, etc., are:

*   `FC16_HW`: For modules with "FC-16" printed on the circuit board.
*   `GENERIC_HW`: For many other common modules.

**It is recommended to try `FC16_HW` first.** If that does not work, try `GENERIC_HW`.

Additional configurations can be found in the [library documentation](https://majicdesigns.github.io/MD_MAX72XX/page_hardware.html).

### Correcting Mirrored or Flipped Displays

After selecting the correct `HARDWARE_TYPE`, your display may still appear mirrored (backwards). This can be corrected in software.

In the `setup()` function of `MatrixDisplay.ino`, you will find this line:
```c++
myDisplay.setZoneEffect(0, true, PA_FLIP_LR);
```
This line flips the display horizontally (`LR` = Left-Right).

*   If your text is mirrored, **keep this line**.
*   If your text is not mirrored, you can **remove or comment out this line** to prevent it from being flipped.

## Software & Programming

You will use the Arduino IDE to program the D1 Mini.

**1. Install Arduino IDE:**
Download and install the latest version from the [Arduino website](https://www.arduino.cc/en/software).

**2. Add ESP8266 Board Manager:**
*   In the Arduino IDE, go to `File` > `Preferences`.
*   In the "Additional Boards Manager URLs" field, add the following URL:
    ```
    http://arduino.esp8266.com/stable/package_esp8266com_index.json
    ```
*   Go to `Tools` > `Board` > `Boards Manager...`.
*   Search for `esp8266` and install the package.

**3. Install Required Libraries:**
Go to `Tools` > `Manage Libraries...` (or `Sketch` > `Include Library` > `Manage Libraries...`) and install the following libraries:
*   `MD_Parola` by MajicDesigns
*   `MD_MAX72xx` by MajicDesigns (this is a dependency for MD_Parola and should be installed with it)

The clock, time zones and daylight saving are built in to the ESP8266 board package, so no other libraries are needed.

**4. Program the D1 Mini:**
*   Download the [MatrixDisplay](MatrixDisplay) folder. Keep these three files together in it:
    *   `MatrixDisplay.ino`: the sketch
    *   `web_pages.h`: the web interface
    *   `tz_data.h`: the country list and time zone rules
*   Open `MatrixDisplay.ino` in the Arduino IDE.
*   Connect the D1 Mini to your computer via USB.
*   Go to `Tools` > `Board` and select "LOLIN(WEMOS) D1 R2 & mini".
*   Select the correct COM port under `Tools` > `Port`.
*   Click the "Upload" button (the arrow icon).

## Initial Setup & Usage

On its first boot (or after a factory reset), the display will start in Access Point (AP) mode.

1.  On your phone or computer, connect to the WiFi network named **"MatrixDisplay"**.
2.  Once connected, open a web browser and navigate to `http://192.168.4.1`.
3.  Click on "Setup WiFi", select your home WiFi network (SSID), and enter its password. Leave the password blank for an open network.
4.  The display will reboot and connect to your network. To find its new IP address, look in your router's list of connected devices, or open the Serial Monitor at 115200 baud. You can turn on the IP address display in the settings to see it on the matrix.
5.  You can now access the settings page by navigating to that IP address in your browser from any device on the same network.
6.  On the settings page, choose your country, and your region if it asks for one. The clock shows UTC until you do.

There is no password on the web pages, so anyone on your network can change the settings. Don't make the display available from the internet.

### Changing WiFi network

If the display can't reach your network, turn it off and on three times, leaving it on for less than 5 seconds each time. It goes back to Access Point mode with your other settings kept, and you can set up the WiFi again. It stays in Access Point mode until you do.

<img src="Home%20Page.png" alt="Home Page" width="400">

## Customization

### Changing Default Behavior (Firmware)

If you perform a factory reset, the display reverts to its hardcoded default settings. You can change these defaults by editing the `MatrixDisplay.ino` file before uploading. The `initializeDefaultDisplaySettings` function sets the default `flags`. The `flags` variable uses one flag for each display item. For example, to enable Time and Date by default, you would set:
```c++
// In initializeDefaultDisplaySettings():
g_displaySettings.flags = FLAG_TIME | FLAG_DATE;
```

### Runtime Configuration (Web UI)

For most changes, you do not need to reprogram the device. Simply navigate to the device's IP address in a browser to access the settings page. Here you can:
*   Choose your country and region for the time zone.
*   Enable or disable display items (Time, Date, etc.).
*   Change display durations and animation speeds.
*   Set a custom message.
*   Configure the countdown timer.
*   Control the count-up timer.
*   Adjust the display brightness.
*   Adjust the fade time between functions (does not work on lower brightness settings).

<img src="Settings%20Page.png" alt="Settings Page" width="400">

### Time zone rules

The rules in `tz_data.h` come from the [IANA time zone database](https://www.iana.org/time-zones), version 2026f. If a country changes its clocks, update its line in that file and upload the sketch again. The display keeps its own copy of the old rule, so open the settings page, change Region from "Previously saved rule" to the new one, and save.

In Greenland, the clocks go forward an hour late in spring, because the ESP8266 can't use the official rule.
