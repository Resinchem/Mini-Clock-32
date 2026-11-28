---
layout: default
title: HTTP API Commands
parent: Optional Integrations
nav_order: 4
---

# The HTTP API
{: .no_toc }

---

<p align="center">
  <img src="images/integratemain_api.jpg" alt="API Topics" width="250px">
</p>

The integrated HTTP API offers many of the same commands and control options as MQTT, but doesn't require a broker or any third-party intermediaries.  The flip side is that the API only has a few options to retrieve or get data from the system.  So it can't access the current state of entities, like the current display mode or whether a button is pressed or not. 

Commands can be sent by simply sending a URL to the system's IP address.  This can be done in various ways, including using RESTful commands, but you can even enter commands directly into the address bar of a browser:

<p align="center">
  <img src="images/api_browser_url.jpg" alt="API Browser" width="450px"><br>
  <i>Example of entering a command in the browser to power the system on.</i>
</p>

## API Rules
There are a few things common to every API command:
- Every command starts with the IP address of your system, followed by /api
    - Example: <font color="Lime">http:&#8203;//192.168.1.206/api</font>
- Each command has two parts, the <font color="cyan">command</font> and the <font color="lime">value</font> (or payload)
    - <span><font color="cyan">power</font>=<font color="lime">on</font><br><br></span>
- Unless otherwise indicated, <font color="cyan">commands</font> are always entered in lower case.
- Most <font color="lime">values</font> are case-insensitive and can be entered in either upper, lower or mixed case.
- <span><font color="cyan">Commands</font> that accept a boolean value (`ON | OFF`) can also accept `0 | 1` or `true | false`.</span>
- Some commands offer multiple versions (e.g. `?mode` and `?clock_mode`).  If multiple options are shown, all variants function identically.
- For commands with a value that contains more than one comma-separated fields, you can omit optional parameters, but must include the separating commas for those omitted fields<br>(e.g. `...api?alert=TEXT1, ,00ff00, ,1)` - Text2 params omitted)
- Unless otherwise noted, a valid command that is accepted simply returns `OK` to the browser or calling application.  If a command is rejected, the following is returned:
<p align="center">
  <img src="images/api_invalid_msg.jpg" alt="Invalid message" width="250px"><br>
</p>

> **👀 Same Commands as MQTT!**<br>Sharp-eyed readers may notice that the API command list is almost identical to the MQTT command list.  This is because "under the hood" both are processed by the same handler system in the code.  With a few minor exceptions, if you can send a command via MQTT, you can send that same command (with the same value/payload) via the HTTP API and vice versa.
{: .note}

### Combining Commands
Unlike MQTT that requires each command to be sent individually, <i>most</i> API commands can be combined and sent to the system as a single statement.

<p align="center">
http:&#8203;//ip_address/api?<font color="cyan">mode</font>=<font color="lime">3</font>&<font color="cyan">score_left</font>=<font color="lime">0</font>&<font color="cyan">score_right</font>=<font color="lime">0</font>
</p>

- The first command (the one following /api) is always preceded by the question mark (?)
- Additional commands are separated by preceding the command with the ampersand (&)
- In most cases, the command order does not matter.
- For text values that need a leading space, use the dollar sign ($):
    - Example passing string "  UP" with a leading space: `text1=$UP`

## API Command List
As covered above, most commands can be combined, but there are a few that must be issued as a single command (cannot be combined in a single statement) or will actually return data to the browser or calling application.  

All commands begin with `http://[IP_ADDRESS]/api`

### Commands that Must Be Issued Alone or Return Data

Command | Value/Payload | Returns | Notes 
-------|:------:|:------:|-----
`?ping`| `1` | `OK` | Just pings the system to assure it is online.
`?ipaddress`| `1` | IP Address | Returns the IP address of the system.
`?macaddress`| `1` | MAC Address | Returns the MAC address of the ESP32.
`?refresh`| `1` | `OK` | Forces an immediate refresh of all MQTT States. Ignored if MQTT is not enabled.
`?restart`| `1` | `OK` | Immediately reboots the system.
`?saveconfig`| `1` | `OK` | Saves all active settings as the new boot defaults. Use with caution.  Also reboots the system and loads the new defaults.
`?otaupdate` | `1` | `System now in OTA mode...` | Put system in OTA Mode for uploading code.

### Commands that can be combined

First command following the /api is preceded with `?` Additional commands delimited with `&`:<br>
<span>&emsp;&emsp;http:&#8203;//[IP_address]/api<font color="lime">?</font>firstcmd=1<font color="cyan">&</font>secondcmd=2<font color="cyan">&</font>thirdcmd=3</span>

Command | Value/Payload |Notes 
-------|:------:|-----
`?override`<br>`?sys_override` | `ON` or `OFF` | Enables/Disables direct manual control of the LED display.  See [System Override](override) for more information on this special mode.
`?power` | `ON` or `OFF` | Turn the power off/on to the system.  Note, that as mentioned above (and for all topics with an ON/OFF payload), you can also use 1/0 or TRUE/FALSE for the payload. <font color="PaleGreen"><i>Automatically disables the system override if enabled.</i></font> 
`?mode`<br>`?clock_mode`| 0 - 7 | Sets the display mode.  See the [Numeric Value Mappings](numvar) for what mode each numeric value represents. <font color="PaleGreen"><i>Automatically disables the system override if enabled.</i></font> 
`?brightness` | 0 - 255 | Sets the active brightness for the display.  Note that the LEDs may not illuminate at very low values and could appear as "Off". Can also be used in override mode.
`?time`<br>`?set_time`|YYYY-MM-DD hh:mm(:ss) | Only applicable if the time source is set to API.  Sets the current date/time for the clock. Seconds are optional in the payload. Ignored if time source is anything other than API.
`?date_format` | `MMDD` or `DDMM` OR<br>`0` or `1` | Sets the format for the displayed date.  Can use the text strings or `0` for MMDD and `1` for DDMM.
`?hour_format`<br>`?time_format`| `12` or `24` | Sets the time display to 12-hour or 24-hour format.
`?ampm`<br>`?ampm_led` | `ON` or `OFF` | Enables/disables the PM dot indicator.  Ignored if hour format is set to 24-hour time.
`?rem_dismiss`| `1`, `ON` or `TRUE` | Immediately dismisses the current active reminder.  Ignored if no reminder is active.
`?rem_mute`| `1`, `ON` or `TRUE` | Silences the buzzer on a reminder if enabled.  Leaves the reminder as active so it continues to display but the buzzer will no longer sound for that reminder.
`?rem_manual`<br>`?alert` | `TEXT1, TEXT2, COLOR1, COLOR2, BUZZ_DUR, BUZZ_FREQ` | Creates and activates an 'ad-hoc' reminder that triggers immediately.  See the discussion below on creating reminders with the API.
`?temp_units`| `F` or `C` | Set the temperature displays to either Fahrenheit or Celsius.  See [Notes on Temperature Conversions](timetemp#notes-on-temperature-conversions) for more info on how conversions are handled (and when they aren't).
`?temp_display` | `IN`, `OUT` or `Dual` OR<br>`0`, `1` or `2`| Set the temperature mode display to show either the indoor temperature (`IN`/`0`), the outdoor temperature (`OUT`/`1`) or both (`DUAL`, `2`).
`?temp_in`<br>`?temp_int` | -99 to 199 | Sets the indoor temperature value.  Will be ignored for temperature sources other than MQTT or API.  Does not perform any unit conversions... just accepts the raw value as the current temperature.
`?temp_out`<br>`?temp_ext` | -99 to 199 | Sets the outdoor temperature value.  Will be ignored for temperature sources other than MQTT or API.  Does not perform any unit conversions... just accepts the raw value as the current temperature.
`?timer_set`<br>`?timer_sec`| Integer (0 - 5,999) or<br>String in mm:ss format|Sets the starting time for the countdown timer.  Can pass payload as total seconds or as a colon delimited string in mm:ss format.  Max time in this format is `99:59`.
`?timer_run`<br>`?timer_on` | `ON` or `OFF` | Starts (`ON`) or stops (`OFF`) the countdown timer. <font color="PaleGreen"><i>Automatically switches the display to countdown mode and disables the system override if enabled.</i></font> 
`?timer_reset`| `1`, `ON` or `TRUE` | Stops timer if running and resets the time to the last starting time. <font color="PaleGreen"><i>Automatically switches the display to countdown mode and disables the system override if enabled.</i></font>
`?timer_clear`|`1`, `ON` or `TRUE` | Stops timer if running and sets the time to 00:00. <font color="PaleGreen"><i>Automatically switches the display to countdown mode and disables the system override if enabled.</i></font>
`?beep` | 1 - 5 | Manually sound the buzzer for the payload length, in seconds.  Ignored if the buzzer is not enabled in the hardware settings.  Also works in override mode.
`?buzzer`<br>`?buzzer_enabled`|  `ON` or `OFF` | Enables/disables the buzzer sound at the end of a countdown period.  This does <b>not</b> enable/disable the <i>hardware</i> setting for the buzzer.
`?buzzer_len`<br>`?buzzer_dur`<br>`?buzzer_duration` | 0 - 10 | Sets the standard length of the buzzer, in seconds, when it sounds. Setting to `0` will effectively disable the buzzer.
`?score_left`| 0 - 99 | Sets the left hand score on the display.
`?score_right`| 0 - 99 | Sets the right hand score.
`?score_reset`<br>`?score_clear` | `1`, `ON`, `TRUE` OR<br>`left_score:right_score` | If the payload is the singular `1`, `ON` or `TRUE`, then resets both scores to 0 (or the default starting scores if decreasing scores are enabled).  If you pass two integer values separated with a colon, it will set the left:right scores to those values (e.g. `20:20`). 
`?text_one`<br>`?text1`<br>`?line1` | Up to 4 ASCII Chars | Sets the text for Text 1 when in Text Mode.  See [Text Characters and Entry](textchar) for more information on permitted characters and more.
`?text_two`<br>`?text2`<br>`?line2` | Up to 4 ASCII Chars | Sets the text for Text 2 when in Text Mode.  See [Text Characters and Entry](textchar) for more information on permitted characters and more.
`?text_row_int` | 1 -10 | Sets the interval, in seconds, for alternating between Text 1 and Text 2 when in Text Mode and two lines are present.
`?effect`<br>`?text_effect` | Integer (0-7) OR<br>Effect Name | Sets an effect for the Text Display.  May use the effect's integer value (see [Numeric Value Mappings](numvar)) OR you may specify the effect name.  When using the name, it can be either lower or upper case, but otherwise it must exactly match an existing effect's name.
`?effect_speed`<br>`?text_speed`| 1 - 10 | Sets the active text effect speed. Ignored if the current effect does not use a speed setting.
`?clock_color`| HEX Color String<br>(without leading `#`) | Sets the clock (time) color.  Accepts a color as a hex value. But for the API, the hex color must be entered <b><i>without the leading `#`</i></b>.  For example, to set the color to green, the payload should simply be `00ff00`.  This is true for all the colors listed below as well.
`?color_pmdot`| HEX Color String | Sets color of the PM dot indicator.
`?color_datemo`| HEX Color String | Sets color of the month portion of the date.
`?color_dateday`| HEX Color String | Sets color of the day portion of the date.
`?color_tempint`| HEX Color String | Sets color for the indoor temperature.
`?color_tempext`| HEX Color String | Sets color for the outdoor temperature.
`?color_count`| HEX Color String | Sets color of the running countdown, if time remaining is one minute or more.
`?color_countpaused`| HEX Color String | Sets color of the countdown display when stopped or paused.
`?color_countfinalmin`| HEX Color String | Sets color of the running countdown when the remaining time is less than one minute.
`?color_scoreleft` | HEX Color String | Sets the color for the left score for the scoreboard mode.
`?color_scoreright` | HEX Color String | Sets the color for the right score.
`?color_textone` | HEX Color String | Sets the color for Text Line 1 when using Text Mode.
`?color_texttwo` | HEX Color String | Sets the color for Text Line 2.

> **🎨 Use Caution when Setting Colors**<br>Attempting to use very dark colors (black, dark gray, dark blue, etc.) may result in the LEDs appearing as blank or off, especially at lower brightness levels.  Unless that is your intent, you should generally shy away from selecting dark colors for any of the color settings.  Also remember to <b>omit</b> the leading `#` from your hex color string or the command will fail.
{: .important}

### Special Override Command Topics
It was mentioned above that the system can be placed in manual override mode.  This is done to bypass normal processing and to interact directly with the LED matrix display.  Use of this mode is covered in more detail in the following [System Override](override) section, but this lists the API commands specifically designed for use when in override mode.

> **⚡ Automatic System Override Mode**<br>
When any of the following commands are issued, the system is <b><i>automatically</i></b> placed in override mode.  This is the equivalent of setting `?override` topic to TRUE, but saves you from having to issue the override command before using one of the other override commands.  However, <b><font color="DeepPink">once the system is placed in override mode, it remains in override mode until explicitly returned to normal operation by setting `?override` to FALSE!</font></b>
{: .warning} 

Before attemping to take manual control of the display, it is important to understand how characters are mapped, what characters are acceptable and how they are rendered on the display.  These sections of the guide may prove useful:

- [Text Characters and Entry](textchar) - Lists valid characters and covers additional tips like text alignment.
- [Character Mapping](charmap) - Covers segments and how characters are mapped to the LEDs.  Critical to know if you want to start drawing your own characters or images to the display. 

> **⚠️Special Note on Text value payloads**<br>If you need to include a leading space for a text value, you cannot use the same ampersand symbol (`&`) that was indicated for MQTT since the ampersand is used in the API to indicate a new parameter.  If you need to include a leading space in the API, use a dollar symbol (`$`) instead.  This is not needed for spaces <i>within</i> a string, only if needed at the start as a leading space.
{: .important}

Command `[ip_address]/api...`|Value/Payload|Notes / Example
:----|:---:|---
`?over_text` | TEXT,[COLOR] | Clears the display and displays the static TEXT on the display.  Like the text mode, the TEXT can be up to four ASCII characters.  [COLOR] is optional but if included, it should be a Hex Color string and should be separated from the TEXT with a comma.  If color is omitted, the text will be shown in the default text color.
`?over_char` | CHAR, SEGMENT, COLOR | Places a single character into one of the four pre-defined segments (0-3).  See the info on [Character Mapping](charmap) for more info. A single character, segment position and a Hex Color string are all required, separated by commas.
`?over_clear`<br>`?over_wipe`<br>`?over_fill`| [HEX COLOR] | Fills the display with the specified color.  If you wish to simply blank the display, pass the color as BLACK (`#000000`)
`?over_led_on` | LEDNUM, COLOR | Turns on a single LED in the specified (Hex string) color.  See [Character Mapping](charmap) for info on how LEDs are numbered.  Both the LEDNUM and a Hex string color are required, separated with a comma.
`?over_led_off` | LEDNUM | Turns off a single LED.
`?over_map` | 15-bit MASK STRING, SEGMENT, COLOR | Allows drawing of custom symbol or characters by using a 0/1 map as an overlay to turn individual LEDs in a segment off or on.  See [Character Mapping](charmap) for more info.  The map string, segment number and Hex Color string are required.  A simple example is shown below.

<i>Example of using the override mapping:</i>

API Command: `http://[IP_ADDRESS]/api?over_map=101010101010101, 2, #ffdd00`

Shows on display as:<br>
<img src="images/mqttcmd_overmap.jpg" alt="Overmapping" width="200px">

### Creating Reminders with the API

You can also create "reminders" that show just like normal scheduled reminders.  However, these are considered "ad-hoc" reminders or 'alerts' since they do not have a display window... they are shown immediately and remain until dismissed (or the system reboots).  In addition, once dismissed, the reminder is "gone" as it is not saved or written to the reminder configuration file.  

> **✔️ Override Mode is Not Necessary**<br>Since ad-hoc reminders (or alerts) are handled like normal reminders, it is not necessary to place the system in override mode to use them.  In fact, an alert will not be shown if the system is in override mode.
{: .important}

However, these ad-hoc reminders opens up many possibilities for using the system as an "alert" display and triggering on pretty much anything your third-party system can use.  Here is a simple Home Assistant automation example:

TRIGGER:  Overhead Garage Door Opens<br>
ACTION:   Send API command to the clock as an ad-hoc reminder/alert<br>
> Command: `http://[IP_ADDRESS]/api?alert=DOOR, OPEN, 00ff00, ff0000, 1, 30`


As soon as the message is received, the system shows an "active reminder" just as it would with a normally scheduled reminder.

<img src="images/mqttcmd_alert.jpg" alt="alert" width="150px">

Since the buzzer parameters were included, the system will also sound the buzzer for 1 second and then sound it again every 30 seconds.  Of course this alert can be dismissed just like other reminders, using any of the methods covered under [Responding to Reminders](reminderaction). 

But what if the overhead door is closed, but the alert is still showing?  No problem!  Just create another Home Assistant automation to dismiss the reminder.

TRIGGER: Overhead Garage Door Closes<br>
ACTION:  Send API command to dismiss the active reminder (alert).

> Command: `http://[IP_ADDRESS]/api?rem_dismiss=1`

As soon as this command is received, the reminder is immediately dismissed and the display returns to normal operation.  Now you will see a "DOOR OPEN" alert whenever the overhead garage door is opened and the message simply vanishes once the door is closed.  And this is just a simple example of what you can do with the API.

## Special "Direct" Commands
There are a handful of "controller" commands that can be used without the leading `/api?`. In general, these function similar to the controller command buttons in the app.  Some functions have two versions... one that returns the result page from the web app, and the other that simply dumps the raw data to the browser (or calling app).

For these <i>direct commands</i>, you simply use the IP address and the command, with no values or payloads:

e.g: `http://[IP_ADDRESS]/configjson`

### Commands that return a page from the web app
These commands will simply open and display an existing web page from the web application.  In some cases, it is the "post result" page but in others, like `/firmwareupdate` it just opens up the page where you select a file and perform the update.

Command `[ip_address]...` | Notes
------|----------
`/restart` | Immediately reboots the controller. Returns the post reboot page from the web app.  Use the `/api?restart` command to restart the controller without showing the web page and to just return `200 / OK` to the browser or calling app.
`/firmwareupdate` | This will launch the firmware upgrade page in the browser.  Does not perform the actual update.
`/otaupdate` | Places the system into Arduino OTA Update mode.  Returns the OTA Update page from the web app.  Use the `/api?otaupdate=1` command to start OTA mode and just return `200 / OK` to the browser or calling app.
`/configdump` | Displays the configuration dump page from the web app.  To return just the raw JSON to the browser or calling app, use the `/configjson` command shown below.
`/info`  | Displays the System Information page from the web app.  To return just the raw JSON, use `/infojson` command below

### Commands that return raw JSON data
The commands simply return raw data, in a JSON format, directly to the browser or calling application.  Normally used when you want to do further handling of the data in a third-party application or to copy the raw data off elsewhere.

Command `[ip_address]...` | Notes
------|----------
`/configjson` | Sends the raw prettified JSON contents of the saved configuration file directly to the browser or calling app.
`/infojson` | Similar to `/configjson` but includes addition system information and the current active variable values.  Returns a prettified JSON payload.
`/reminderjson` | Prettified JSON dump of the saved reminders file.
`/discoveryjson` | Prettified JSON dump of the saved Home Assistant discovery file.  Will return `'discovery.json' file does not exist.` if Discovery is not enabled.

> **✂️ JSON and the Calling App**<br>If you are using the API with a third-party system, it will be up to that system to deserialize or extract the information when a JSON payload is returned. Otherwise, you'll just have to get used to reading the raw data stream like Cypher!
{: .important} 

Next up, we'll do a little deeper dive on using the system in override mode.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/mqttcmd' | relative_url }}" class="btn btn-outline"><- Previous: MQTT Commands &amp; Config</a>
  <a href="{{ '/override' | relative_url }}" class="btn btn-purple">Next: System Override Mode -></a>
</div>