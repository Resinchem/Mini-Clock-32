---
layout: default
title: MQTT Command Topics
parent: Optional Integrations
nav_order: 3
---

# MQTT Command Topics and Payloads
{: .no_toc }

---

<p align="center">
  <img src="images/top_mqttcmd.png" alt="MQTT Topics" width="400px">
</p>

This page lists all the MQTT commands that can be <i><u>sent TO the MiniClock</u></i> for controlling or setting certain features.  The MQTT states <i>published by the clock</i> are covered in the previous page.

Be sure you've properly completed the [MQTT Setup & Config](mqtt) section and enabled MQTT before attempting to use these topics.

<b><u>Substitutions</u></b>
<br>
For this document, `[subscribe_topic]` and `[command_topic]` represent the topics entered in the [MQTT Setup &amp; Configuration](mqtt).

<img src="images/mqtttopic_topicsetup.jpg" alt="Substitutions" width="300px">

---
## Command Topic 'Rules'

Unless otherwise specified, all command topics are published with a retain flag of `FALSE`.

> **🔰 MQTT Topic Retained Flag**<br>The MQTT system intentionally uses different starting topics for states (`stat/`) and commands (`cmnd/`).  This allows state commands to be retained so that when a system connects to the broker (whether Home Assistant or another third-party system), the current states of the system are immediately available (and prevents the "unknown" state that would otherwise occur).  And issuing a command on a different topic that is NOT retained prevents "ghost triggers" where the device appears to act on its own if it drops and reconnects to the broker.
{: .important}

There are a few other command 'rules' of which to be aware:
- If an invalid payload is sent, the command is ignored and discarded.

- Some topics allow variants of the topic name to provide flexibility for third-party integrations.  Where this occurs, all valid topics will be listed.  They all use the same payload and will all work identically.  Example:
    - `/mode` or `/clock_mode` can be used to set the active display mode
    - `/hour_format` or `/time_format` can be used to set the 12 or 24 hour time format

- Unless otherwise noted, a command that accepts a boolean payload of `ON` or `OFF` will also accept 1/0 or TRUE/FALSE (case ignored: True , TRUE and TrUe are all the same).

- For commands that accept a numeric value within a range, if the value passed is outside of that range, it will automatically be 'constrained' to either the minimum or maximum value for the setting.

## Command Topic List
These topics are published <b>from</b> MQTT <b>to</b> the MiniClock.

- All Command topics are preceded with <b>`cmnd/[subscribe_topic]`</b> 
  - Example Full Topic: `cmnd/miniclock/power`

Topic `cmnd/[command_topic]...`|Payload|Notes / Example
:----|:---:|---
`/sys_override`<br>`/override`| `ON` or `OFF` | Enables/Disables direct manual control of the LED display.  See [System Override](override) for more information on this special mode.
`/power` | `ON` or `OFF` | Turn the power off/on to the system.  Note, that as mentioned above (and for all topics with an ON/OFF payload), you can also use 1/0 or TRUE/FALSE for the payload. <font color="PaleGreen"><i>Automatically disables the system override if enabled.</i></font> 
`/mode`<br>`/clock_mode`| 0 - 7 | Sets the display mode.  See the [Numeric Value Mappings](numvar) for what mode each numeric value represents. <font color="PaleGreen"><i>Automatically disables the system override if enabled.</i></font> 
`/brightness` | 0 - 255 | Sets the active brightness for the display.  Note that the LEDs may not illuminate at very low values and could appear as "Off". Can also be used in override mode.
`/date_format` | `MMDD` or `DDMM` OR<br>`0` or `1` | Sets the format for the displayed date.  Can use the text strings or `0` for MMDD and `1` for DDMM.
`/hour_format`<br>`/time_format`| `12` or `24` | Sets the time display to 12-hour or 24-hour format.
`/ampm`<br>`/ampm_led` | `ON` or `OFF` | Enables/disables the PM dot indicator.  Ignored if hour format is set to 24-hour time.
`/rem_dismiss`| `1`, `ON` or `TRUE` | Immediately dismisses the current active reminder.  Ignored if no reminder is active.
`/rem_mute`| `1`, `ON` or `TRUE` | Silences the buzzer on a reminder if enabled.  Leaves the reminder as active so it continues to display but the buzzer will no longer sound for that reminder.
`/rem_manual`<br>`/alert` | `TEXT1, TEXT2, COLOR1, COLOR2, BUZZ_DUR, BUZZ_FREQ` | Creates and activates an 'ad-hoc' reminder that triggers immediately.  See the discussion below on creating reminders with MQTT.
`/temp_units`| `F` or `C` | Set the temperature displays to either Fahrenheit or Celsius.  See [Notes on Temperature Conversions](timetemp#notes-on-temperature-conversions) for more info on how conversions are handled (and when they aren't).
`/temp_display` | `IN`, `OUT` or `Dual` OR<br>`0`, `1` or `2`| Set the temperature mode display to show either the indoor temperature (`IN`/`0`), the outdoor temperature (`OUT`/`1`) or both (`DUAL`, `2`).
`/temp_in`<br>`/temp_int` | -99 to 199 | Sets the indoor temperature value.  Will be ignored for temperature sources other than MQTT or API.  Does not perform any unit conversions... just accepts the raw value as the current temperature.
`/temp_out`<br>`/temp_ext` | -99 to 199 | Sets the outdoor temperature value.  Will be ignored for temperature sources other than MQTT or API.  Does not perform any unit conversions... just accepts the raw value as the current temperature.
`/timer_set`<br>`/timer_sec`| Integer (0 - 5,999) or<br>String in mm:hh format|Sets the starting time for the countdown timer.  Can pass payload as total seconds or as a colon delimited string in mm:ss format.  Max time in this format is `99:59`.
`/timer_run`<br>`/timer_on` | `ON` or `OFF` | Starts (`ON`) or stops (`OFF`) the countdown timer. <font color="PaleGreen"><i>Automatically switches the display to countdown mode and disables the system override if enabled.</i></font> 
`/timer_reset`| `1`, `ON` or `TRUE` | Stops timer if running and resets the time to the last starting time. <font color="PaleGreen"><i>Automatically switches the display to countdown mode and disables the system override if enabled.</i></font>
`/timer_clear`|`1`, `ON` or `TRUE` | Stops timer if running and sets the time to 00:00. <font color="PaleGreen"><i>Automatically switches the display to countdown mode and disables the system override if enabled.</i></font>
`/buzzer`<br>`/buzzer_enabled`|  `ON` or `OFF` | Enables/disables the buzzer sound at the end of a countdown period.  This does <b>not</b> enable/disable the <i>hardware</i> setting for the buzzer.
`/buzzer_len`<br>`/buzzer_dur`<br>`/buzzer_duration` | 0 - 10 | Sets the standard length of the buzzer, in seconds, when it sounds. Setting to `0` will effectively disable the buzzer.
`/beep` | 1 - 5 | Manually sound the buzzer for the payload length, in seconds.  Ignored if the buzzer is not enabled or the power is off.  Also works in override mode.
`/score_left`| 0 - 99 | Sets the left hand score on the display.
`/score_right`| 0 - 99 | Sets the right hand score.
`/score_reset`<br>`/score_clear` | `1`, `ON`, `TRUE` OR<br>`left_score:right_score` | If the payload is the singular `1`, `ON` or `TRUE`, then resets both scores to 0 (or the default starting scores if decreasing scores are enabled).  If you pass two integer values separated with a colon, it will set the left:right scores to those values (e.g. `20:20`). 
`/text_one`<br>`/text1`<br>`/line1` | Up to 4 ASCII Chars | Sets the text for Text 1 when in Text Mode.  See [Text Characters and Entry](textchar) for more information on permitted characters and more.
`/text_two`<br>`/text2`<br>`/line2` | Up to 4 ASCII Chars | Sets the text for Text 2 when in Text Mode.  See [Text Characters and Entry](textchar) for more information on permitted characters and more.
`/text_row_int` | 1 -10 | Sets the interval, in seconds, for alternating between Text 1 and Text 2 when in Text Mode and two lines are present.
`/effect`<br>`/text_effect` | Integer (0-7) OR<br>Effect Name | Sets an effect for the Text Display.  May use the effect's integer value (see [Numeric Value Mappings](numvar)) OR you may specify the effect name.  When using the name, it can be either lower or upper case, but otherwise it must exactly match an existing effect's name.
`/effect_speed`<br>`/text_speed`| 1 - 10 | Sets the active text effect speed. Ignored if the current effect does not use a speed setting.
`/clock_color`| HEX Color String | Sets the clock (time) color.  Accepts a color as a hex value, with or without the leading `#`.  For example, to set the color to green, the payload can be `#00ff00` or simply `00ff00`.  This is true for all the colors listed below as well.
`/color_pmdot`| HEX Color String | Sets color of the PM dot indicator.
`/color_datemo`| HEX Color String | Sets color of the month portion of the date.
`/color_dateday`| HEX Color String | Sets color of the day portion of the date.
`/color_tempint`| HEX Color String | Sets color for the indoor temperature.
`/color_tempext`| HEX Color String | Sets color for the outdoor temperature.
`/color_count`| HEX Color String | Sets color of the running countdown, if time remaining is one minute or more.
`/color_countpaused`| HEX Color String | Sets color of the countdown display when stopped or paused.
`/color_countfinalmin`| HEX Color String | Sets color of the running countdown when the remaining time is less than one minute.
`/color_scoreleft` | HEX Color String | Sets the color for the left score for the scoreboard mode.
`/color_scoreright` | HEX Color String | Sets the color for the right score.
`/color_textone` | HEX Color String | Sets the color for Text Line 1 when using Text Mode.
`/color_texttwo` | HEX Color String | Sets the color for Text Line 2.

> **🎨 Use Caution when Setting Colors**<br>Attempting to use very dark colors (black, dark gray, dark blue, etc.) may result in the LEDs appearing as blank or off, especially at lower brightness levels.  Unless that is your intent, you should generally shy away from selecting dark colors for any of the color settings.
{: .important}

### Setting or Synchronizing the Time via MQTT
If you've configured your time source to be MQTT, then the current date/time payload is sent to a special <b>time topic</b> specified under the time source setup:

<img src="images/timetemp_sourcemqtt.jpg" alt="time source" width="350px">

The time source application should send a standard date/time string to this topic in this format: <b>YYYY-MM-DD hh:mm:dd:ss</b>. See the [Time and Temperature Setup](timetemp) for more information on using MQTT as a time source.

### Special Override Command Topics
It was mentioned above that the system can be placed in manual override mode.  This is done to bypass normal processing and to interact directly with the LED matrix display.  Use of this mode is covered in more detail in the following [System Override](override) section, but this lists the MQTT commands specifically designed for use when in override mode.

> **⚡ Automatic System Override Mode**<br>
When any of the following commands are issued, the system is <b><i>automatically</i></b> placed in override mode.  This is the equivalent of setting `/override` topic to TRUE, but saves you from having to issue the override command before using one of the other override commands.  However, <b><font color="DeepPink">once the system is placed in override mode, it remains in override mode until explicitly returned to normal operation by setting `/override` to FALSE!</font></b>
{: .warning} 

Before attemping to take manual control of the display, it is important to understand how characters are mapped, what characters are acceptable and how they are rendered on the display.  These sections of the guide may prove useful:

- [Text Characters and Entry](textchar) - Lists valid characters and covers additional tips like text alignment.
- [Character Mapping](charmap) - Covers segments and how characters are mapped to the LEDs.  Critical to know if you want to start drawing your own characters or images to the display. 

Topic `cmnd/[command_topic]...`|Payload|Notes / Example
:----|:---:|---
`/over_text` | TEXT,[COLOR] | Clears the display and displays the static TEXT on the display.  Like the text mode, the TEXT can be up to four ASCII characters.  [COLOR] is optional but if included, it should be a Hex Color string and should be separated from the TEXT with a comma.  If color is omitted, the text will be shown in the default text color.
`/over_char` | CHAR, SEGMENT, COLOR | Places a single character into one of the four pre-defined segments (0-3).  See the info on [Character Mapping](charmap) for more info. A single character, segment position and a Hex Color string are all required, separated by commas.
`/over_clear`<br>`/over_wipe`<br>`/over_fill`| [HEX COLOR] | Fills the display with the specified color, if any.  If the payload is empty, then the display is simply cleared.  If your system requires a payload and you still wish to simply blank the display, pass the color as BLACK (`#000000`)
`/over_led_on` | LEDNUM, COLOR | Turns on a single LED in the specified (Hex string) color.  See [Character Mapping](charmap) for info on how LEDs are numbered.  Both the LEDNUM and a Hex string color are required, separated with a comma.
`/over_led_off` | LEDNUM | Turns off a single LED.
`/over_map` | 15-bit MASK STRING, SEGMENT, COLOR | Allows drawing of custom symbol or characters by using a 0/1 map as an overlay to turn individual LEDs in a segment off or on.  See [Character Mapping](charmap) for more info.  The map string, segment number and Hex Color string are required.  A simple example is shown below.

<i>Example of using the override mapping:</i>

MQTT Topic: `cmnd/miniclock/over_map`<br>
Payload: `101010101010101, 2, #ffdd00`

Shows on display as:<br>
<img src="images/mqttcmd_overmap.jpg" alt="Overmapping" width="200px">



### Creating Reminders with MQTT

You can also create "reminders" that show just like normal scheduled reminders.  However, these are considered "ad-hoc" reminders or 'alerts' since they do not have a display window... they are shown immediately and remain until dismissed (or the system reboots).  In addition, once dismissed, the reminder is "gone" as it is not saved or written to the reminder configuration file.  

> **✔️ Override Mode is Not Necessary**<br>Since ad-hoc reminders (or alerts) are handled like normal reminders, it is not necessary to place the system in override mode to use them.  In fact, an alert will not be shown if the system is in override mode.
{: .important}

However, these ad-hoc reminders opens up many possibilities for using the system as an "alert" display and triggering on pretty much anything your third-party system can use.  Here is a simple Home Assistant automation example:

TRIGGER:  Overhead Garage Door Opens<br>
ACTION:   MQTT Message is published to the clock as an ad-hoc reminder/alert<br>
> Topic: `cmnd/miniclock/alert`<br>
> Payload: `DOOR, OPEN, #00ff00, #ff0000, 1, 30`

As soon as the message is received, the system shows an "active reminder" just as it would with a normally scheduled reminder.

<img src="images/mqttcmd_alert.jpg" alt="alert" width="150px">

Since the buzzer parameters were included, the system will also sound the buzzer for 1 second and then sound it again every 30 seconds.  Of course this alert can be dismissed just like other reminders, using any of the methods covered under [Responding to Reminders](reminderaction). 

But what if the overhead door is closed, but the alert is still showing?  No problem!  Just create another Home Assistant automation to dismiss the reminder.

TRIGGER: Overhead Garage Door Closes<br>
ACTION:  MQTT Message is published to the clock to dismiss the active reminder (alert).

> Topic: `cmnd/miniclock/rem_dismiss`<br>
> Payload: `1`

As soon as this command is received, the reminder is immediately dismissed and the display returns to normal operation.  Now you will see a "DOOR OPEN" alert whenever the overhead garage door is opened and the message simply vanishes once the door is closed.  And this is just a simple example of what you can do with MQTT and an external system.

That was a LOT!  But let's take a look at the closely associated HTTP API before we dive into using the System Override feature in a little more detail.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/mqtttopic' | relative_url }}" class="btn btn-outline"><- Previous: MQTT State Topics &amp; Config</a>
  <a href="{{ '/api' | relative_url }}" class="btn btn-purple">Next: HTTP API Commands -></a>
</div>