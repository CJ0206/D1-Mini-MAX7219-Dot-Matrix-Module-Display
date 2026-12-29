// Web pages. All of this lives in flash and is streamed out in small pieces,
// with each {{placeholder}} filled in on the way (see sendTemplate in the sketch).
#pragma once
#include <pgmspace.h>

static const char PAGE_HEAD[] PROGMEM = R"HTML(<!DOCTYPE html>
<html>
<head>
<meta name='viewport' content='width=device-width, initial-scale=1.0'/>
<meta charset='utf-8'>
<title>CJs Matrix</title>
<style>
body { background-color: #121212; color: #e0e0e0; font-family: Arial, sans-serif; font-size: 110%; margin: 0; padding: 20px; }
#main { max-width: 500px; margin: auto; padding: 20px; background-color: #1e1e1e; border-radius: 8px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); }
h2 { text-align: center; color: #ffffff; }
.button { padding: 12px 20px; width: 100%; font-size: 120%; cursor: pointer; border-radius: 5px; border: none; color: white; margin-top: 10px; box-sizing: border-box; }
.active-btn { background-color: #007bff; }
.active-btn:hover { background-color: #0056b3; }
.reset-btn { background-color: #dc3545; }
.reset-btn:hover { background-color: #c82333; }
.continue-btn { background-color: #6c757d; }
.continue-btn:hover { background-color: #5a6268; }
.center { width: 100%; display: flex; flex-direction: column; align-items: center; text-align: center; }
.center > div { margin: 5px; }
.center > a { width: 100%; }
.center-container { width: 100%; display: flex; flex-direction: column; align-items: center; }
.center-children { width: 100%; }
form input[type='text'], form input[type='password'], form input[type='number'], form input[type='datetime-local'], form textarea, form select { padding: 10px; width: 100%; border-radius: 5px; border: 1px solid #444; background-color: #333; color: #e0e0e0; box-sizing: border-box; margin-top: 5px; font-size: 16px; }
form input[type='range'] { width: 100%; }
.input-label { margin-top: 15px; margin-bottom: 5px; color: #aaa; display: block; }
.hint { color: #aaa; font-size: 85%; margin-top: 10px; }
.btn-submit { width: 100%; display: flex; justify-content: center; margin-top: 20px; }
.timer-box { display: flex; flex-wrap: wrap; justify-content: space-around; align-items: center; padding: 10px; border: 1px solid #444; border-radius: 5px; margin-top: 10px; }
.timer-box .button { width: auto; margin: 5px; }
#countup_timer_display { font-size: 1.2em; font-family: monospace; }
.header { margin: 20px 0; }
.table-container { width: 100%; border-collapse: collapse; }
.table-container tr { border-bottom: 1px solid #444; cursor: pointer; }
.table-container tr:last-child { border-bottom: none; }
.table-container td { padding: 10px; }
.table-underline { color: #007bff; }
.signal { white-space: nowrap; color: #aaa; text-align: right; }
a { color: #007bff; text-decoration: none; }
.switch { position: relative; display: inline-block; width: 50px; height: 28px; flex: none; }
.switch input { opacity: 0; width: 0; height: 0; }
.slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #dc3545; transition: .4s; border-radius: 28px; }
.slider:before { position: absolute; content: ''; height: 20px; width: 20px; left: 4px; bottom: 4px; background-color: white; transition: .4s; border-radius: 50%; }
input:checked + .slider { background-color: #28a745; }
input:checked + .slider:before { transform: translateX(22px); }
.setting-row { display: flex; justify-content: space-between; align-items: center; margin-bottom: 10px; }
.module-section { border: 1px solid #444; border-radius: 8px; padding: 15px; margin: 15px 0; }
.module-title { font-size: 1.1em; color: #ffffff; margin-bottom: 10px; }
.combo { position: relative; }
.combo-list { display: none; position: absolute; z-index: 10; left: 0; right: 0; top: 100%; max-height: 260px; overflow-y: auto; background-color: #333; border: 1px solid #007bff; border-radius: 5px; }
.combo-list div { padding: 10px; cursor: pointer; }
.combo-list div.on, .combo-list div:hover { background-color: #0056b3; color: #ffffff; }
.combo-list div.none { color: #aaa; cursor: default; background: none; }
</style>
</head>
<body><div id='main'>
)HTML";

static const char PAGE_FOOT[] PROGMEM = "</div></body></html>";

static const char PAGE_ROOT[] PROGMEM = R"HTML(<h2 class='header'>CJs Matrix</h2>
<div class='center'><div>Welcome to the Matrix Display setup.</div></div>
<div class='center'><a href='/select-network'><input class='button active-btn' type='button' value='Setup WiFi'></a></div>
<div class='center'><a href='/settings'><input class='button active-btn' type='button' value='Settings'></a></div>
<div class='center'><a href='/confirm-reset'><input class='button reset-btn' type='button' value='Factory Reset'></a></div>
)HTML";

static const char PAGE_SELECT_NETWORK[] PROGMEM = R"HTML(<h2 class='header'>CJs Matrix</h2>
<div class='center'>
<a href='/select-network'><input class='button active-btn' type='button' value='REFRESH'></a>
<div style='color: gray;'>Select your network...</div>
<table class='table-container'>{{networks}}</table>
</div>
<script>function getId(id) { window.location.href = '/input-password?id=' + id; }</script>
)HTML";

static const char PAGE_INPUT_PASSWORD[] PROGMEM = R"HTML(<h2 class='header'>CJs Matrix</h2>
<form action='/connect-wifi' method='post'>
<div class='input-label'>PASSWORD FOR {{ssid}}</div>
<input type='password' placeholder='Leave blank for an open network' id='password' name='password' maxlength='64'>
<div class='btn-submit'><input class='button active-btn' type='submit' value='CONNECT' id='btnConnect'></div>
</form>
)HTML";

static const char PAGE_WIFI_CONNECTED[] PROGMEM = R"HTML(<h2 class='header'>CJs Matrix</h2>
<div class='center'>
<div>Your Matrix Display will now reboot and connect to the selected WiFi network.</div>
<div>You can adjust settings by navigating to the device's IP address in a browser.</div>
</div>
)HTML";

static const char PAGE_CONFIRM_RESET[] PROGMEM = R"HTML(<h2 class='header'>Confirm Reset</h2>
<div class='center'>
<div>Are you sure you want to proceed?</div>
<div>This will clear all saved WiFi credentials and settings. This action cannot be undone.</div>
</div>
<form action='/factory-reset' method='post'><input class='button reset-btn' type='submit' value='Confirm Factory Reset'></form>
<div class='center'><a href='/'><input class='button continue-btn' type='button' value='Cancel'></a></div>
)HTML";

static const char PAGE_RESET_DONE[] PROGMEM = R"HTML(<h2 class='header'>Reset Complete</h2>
<div class='center'>
<div>Device has been reset to factory defaults and will now reboot.</div>
<div>To set it up again, connect to the MatrixDisplay WiFi network and open 192.168.4.1</div>
</div>
)HTML";

static const char PAGE_SETTINGS[] PROGMEM = R"HTML(<h2 class='header'>Display Settings</h2>
<form action='/save-settings' method='post' id='settings_form'>

<div class='module-section'>
<div class='module-title'>Country &amp; Time Zone</div>
<label for='tz_search'>Country</label>
<div class='combo'>
<input type='text' id='tz_search' placeholder='Type to search...' autocomplete='off' autocorrect='off' spellcheck='false' role='combobox' aria-expanded='false' aria-controls='tz_list' aria-autocomplete='list'>
<div class='combo-list' id='tz_list' role='listbox'></div>
</div>
<input type='hidden' name='tz_country' id='tz_country' value='{{tz_country}}'>
<div id='tz_region_row' style='display:none'>
<label class='input-label' for='tz_region'>Region</label>
<select name='tz_rule' id='tz_region'></select>
</div>
<div class='hint'>Daylight saving is applied automatically.<br>Display clock now: {{device_time}}</div>
</div>

<div class='module-section'>
<div class='module-title'>Time</div>
<div class='setting-row'><span>Display Time</span><label class='switch'><input type='checkbox' id='time' name='time' value='1' {{time_checked}}><span class='slider'></span></label></div>
<label for='duration_time'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_time' name='duration_time' value='{{duration_time}}'><br>
<input type='checkbox' id='show_seconds' name='show_seconds' value='1' {{show_seconds_checked}}><label for='show_seconds'>Show Seconds</label><br>
<select name='clock_format' id='clock_format'><option value='12' {{12hr_selected}}>12 Hour</option><option value='24' {{24hr_selected}}>24 Hour</option></select>
</div>

<div class='module-section'>
<div class='module-title'>Day of Week</div>
<div class='setting-row'><span>Display Day of Week</span><label class='switch'><input type='checkbox' id='day' name='day' value='1' {{day_checked}}><span class='slider'></span></label></div>
<label for='duration_day'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_day' name='duration_day' value='{{duration_day}}'>
</div>

<div class='module-section'>
<div class='module-title'>Date</div>
<div class='setting-row'><span>Display Date</span><label class='switch'><input type='checkbox' id='date' name='date' value='1' {{date_checked}}><span class='slider'></span></label></div>
<label for='duration_date'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_date' name='duration_date' value='{{duration_date}}'><br>
<label for='date_format'>Date Format</label><select name='date_format' id='date_format'><option value='0' {{date_format_0_selected}}>Mon D(D), YYYY</option><option value='1' {{date_format_1_selected}}>DD/MM/YYYY</option><option value='2' {{date_format_2_selected}}>DD/MM/YY</option></select>
</div>

<div class='module-section'>
<div class='module-title'>IP Address</div>
<div class='setting-row'><span>Display IP Address</span><label class='switch'><input type='checkbox' id='ip_address' name='ip_address' value='1' {{ip_address_checked}}><span class='slider'></span></label></div>
<label for='duration_ip_address'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_ip_address' name='duration_ip_address' value='{{duration_ip_address}}'>
</div>

<div class='module-section'>
<div class='module-title'>Custom Message</div>
<div class='setting-row'><span>Display Custom Message</span><label class='switch'><input type='checkbox' id='custom_message_cb' name='custom_message_cb' value='1' {{custom_message_checked}}><span class='slider'></span></label></div>
<label for='duration_custom_message'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_custom_message' name='duration_custom_message' value='{{duration_custom_message}}'><br>
<div class='input-label'>Predefined Messages</div>
<select id='predefined_messages' onchange='updateCustomMessage()'><option value=''>-- Select a message --</option><option value='BUSY'>⛔ BUSY</option><option value='ON A CALL'>📞 ON A CALL</option><option value='ON AIR'>🔴 ON AIR</option><option value='FREE'>☕ FREE</option><option value='AWAY'>🚪 AWAY</option><option value='WAIT'>✋🏻 WAIT</option></select><br>
<div class='input-label'>Custom Message</div>
<textarea id='custom_message_text' name='custom_message' rows='3' maxlength='127'>{{custom_message}}</textarea>
</div>

<div class='module-section'>
<div class='module-title'>Countdown</div>
<div class='setting-row'><span>Display Countdown</span><label class='switch'><input type='checkbox' id='countdown' name='countdown' value='1' {{countdown_checked}}><span class='slider'></span></label></div>
<label for='duration_countdown'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_countdown' name='duration_countdown' value='{{duration_countdown}}'><br>
<div class='input-label'>Countdown Target (local time)</div><input type='datetime-local' name='countdown_target_dt' value='{{countdown_target_dt}}'><br>
<div class='input-label'>Countdown Complete Message</div>
<input type='text' id='countdown_complete_message' name='countdown_complete_message' value='{{countdown_complete_message}}' maxlength='63'>
</div>

<div class='module-section'>
<div class='module-title'>Count-Up Timer</div>
<div class='setting-row'><span>Display Count-Up Timer</span><label class='switch'><input type='checkbox' id='countup' name='countup' value='1' {{countup_checked}}><span class='slider'></span></label></div>
<label for='duration_countup'>Duration (ms): (5000 - 65000)</label><input type='number' min='5000' max='65000' id='duration_countup' name='duration_countup' value='{{duration_countup}}'>
<div class='timer-box'>
<span id='countup_timer_display'>00:00:00.0</span>
<button type='button' class='button active-btn' onclick="timerCommand('/start-timer')">Start</button>
<button type='button' class='button continue-btn' onclick="timerCommand('/stop-timer')">Stop</button>
<button type='button' class='button reset-btn' onclick="timerCommand('/reset-timer')">Reset</button>
</div>
</div>

<div class='module-section'>
<div class='module-title'>Display Settings</div>
<label for='scroll_speed'>Scroll Speed</label>
<select name='scroll_speed' id='scroll_speed'><option value='0' {{scroll_slow_selected}}>Slow</option><option value='1' {{scroll_medium_selected}}>Medium</option><option value='2' {{scroll_fast_selected}}>Fast</option></select><br>
<label for='max_brightness'>Max Brightness</label>
<input type='range' min='0' max='15' value='{{max_brightness}}' id='max_brightness' name='max_brightness'><br>
<label for='fade_time'>Fade Time (ms): (200 - 65000)</label><input type='number' min='200' max='65000' id='fade_time' name='fade_time' value='{{fade_time}}'>
</div>

<div class='btn-submit'><input class='button active-btn' type='submit' value='SAVE SETTINGS'></div>
</form>

<script src='/tz.js?v={{tz_version}}'></script>
<script>
// ---- Country picker ----
(function () {
  var box = document.getElementById('tz_search'), list = document.getElementById('tz_list');
  var code = document.getElementById('tz_country'), region = document.getElementById('tz_region');
  var regionRow = document.getElementById('tz_region_row');
  var savedRule = "{{tz_rule_js}}";
  if (typeof TZ_DATA === 'undefined') { box.placeholder = 'List did not load - refresh the page'; box.disabled = true; return; }

  function plain(s) { return s.normalize('NFD').replace(/[\u0300-\u036f]/g, '').replace(/\u2019/g, "'").toLowerCase(); }
  var countries = TZ_DATA.split('\n').map(function (line) {
    var f = line.split('|');
    return { code: f[0], name: f[1], find: plain(f[1] + ' ' + f[2]), regions: f.slice(3).map(function (r) {
      var i = r.indexOf('='); return { name: r.slice(0, i), rule: r.slice(i + 1) }; }) };
  });
  var chosen = null, shown = [], active = 0;

  function fillRegions(rule) {
    region.innerHTML = '';
    chosen.regions.forEach(function (r) { region.add(new Option(r.name || chosen.name, r.rule)); });
    if (rule) {
      region.value = rule;
      // Saved rule is no longer in the list (rules changed in a firmware update): keep it, visibly.
      if (region.selectedIndex < 0) region.add(new Option('Previously saved rule', rule, true, true));
    }
    regionRow.style.display = region.options.length > 1 ? '' : 'none';
  }
  function choose(c) { if (c !== chosen) { chosen = c; code.value = c.code; fillRegions(); } box.value = c.name; close(); }
  function close() { list.style.display = 'none'; box.setAttribute('aria-expanded', 'false'); }

  // Best matches first: country code, whole word, start of name, start of any word, anywhere.
  function rank(c, q) {
    var words = c.find.split(/[^a-z0-9']+/);
    if (c.code.toLowerCase() === q) return 0;
    if (words.indexOf(q) >= 0) return 1;
    if (c.find.indexOf(q) === 0) return 2;
    if ((' ' + c.find).indexOf(' ' + q) >= 0) return 3;
    return c.find.indexOf(q) >= 0 ? 4 : -1;
  }
  function highlight(i) {
    if (!shown.length) return;
    active = (i + shown.length) % shown.length;
    for (var n = 0; n < list.children.length; n++) list.children[n].className = n === active ? 'on' : '';
    list.children[active].scrollIntoView({ block: 'nearest' });
  }
  function open(text) {
    var q = plain(text.trim());
    shown = countries.map(function (c, i) { return { c: c, r: q ? rank(c, q) : 0, i: i }; })
      .filter(function (m) { return m.r >= 0; })
      .sort(function (a, b) { return a.r - b.r || a.i - b.i; })
      .map(function (m) { return m.c; });
    list.innerHTML = '';
    shown.forEach(function (c) {
      var d = document.createElement('div');
      d.textContent = c.name; d.setAttribute('role', 'option');
      d.onclick = function () { choose(c); box.blur(); };
      list.appendChild(d);
    });
    if (!shown.length) list.innerHTML = "<div class='none'>No match</div>";
    list.style.display = 'block'; box.setAttribute('aria-expanded', 'true');
    highlight(q || !chosen ? 0 : shown.indexOf(chosen));
  }

  list.onmousedown = function (e) { e.preventDefault(); };   // keep focus in the box while clicking
  box.onfocus = function () { box.select(); open(''); };
  box.onclick = function () { if (list.style.display !== 'block') open(''); };
  box.oninput = function () { open(box.value); };
  box.onblur = function () { box.value = chosen ? chosen.name : ''; close(); };   // half-typed text never sticks
  box.onkeydown = function (e) {
    var isOpen = list.style.display === 'block';
    if (e.key === 'ArrowDown') { e.preventDefault(); isOpen ? highlight(active + 1) : open(''); }
    else if (e.key === 'ArrowUp') { e.preventDefault(); if (isOpen) highlight(active - 1); }
    else if (e.key === 'Enter') { e.preventDefault(); if (isOpen && shown.length) choose(shown[active]); }
    else if (e.key === 'Escape') { box.value = chosen ? chosen.name : ''; close(); }
  };

  chosen = countries.filter(function (c) { return c.code === code.value; })[0] || null;
  if (chosen) { box.value = chosen.name; fillRegions(savedRule); }
})();

// ---- Custom message ----
function updateCustomMessage() {
  var v = document.getElementById('predefined_messages').value;
  if (v) document.getElementById('custom_message_text').value = v;
}

// ---- Count-up timer: ask the display every 2 s, tick locally in between ----
var timerMs = 0, timerRunning = false, timerAt = Date.now(), timerBusy = false;
function pad(n) { return String(n).padStart(2, '0'); }
function drawTimer() {
  var ms = timerMs + (timerRunning ? Date.now() - timerAt : 0), s = Math.floor(ms / 1000);
  document.getElementById('countup_timer_display').textContent =
    pad(Math.floor(s / 3600)) + ':' + pad(Math.floor(s / 60) % 60) + ':' + pad(s % 60) + '.' + Math.floor(ms % 1000 / 100);
}
function getTimer() {
  if (timerBusy || document.hidden) return;
  timerBusy = true;
  fetch('/get-timer').then(function (r) { return r.json(); }).then(function (d) {
    timerMs = d.time; timerRunning = !!d.running; timerAt = Date.now(); drawTimer();
  }).catch(function () {}).then(function () { timerBusy = false; });
}
function timerCommand(url) { fetch(url).then(getTimer).catch(function () {}); }
getTimer(); setInterval(getTimer, 2000); setInterval(drawTimer, 100);
</script>
)HTML";
