---
layout: default
title: MQTT State Topics
parent: Optional Integrations
nav_order: 2
---

# MQTT State Topics and Payloads
{: .no_toc }

---

<p align="center">
  <img src="images/top_mqtttopic.png" alt="MQTT Topics" width="400px">n
</p>

Because of the large number of state and command topics available (over 100 in total between states and commands), this page lists the MQTT <i><u>state topics published by the MiniClock system.</u></i>  Command topics will be detailed on the following page.

Be sure you've properly completed the [MQTT Setup & Config](mqtt) section and enabled MQTT before attempting to use these topics.

<b><u>Substitutions</u></b>
<br>
For this document, `[subscribe_topic]` and `[command_topic]` represent the topics entered in the [MQTT Setup &amp; Configuration](mqtt).

<img src="images/mqtttopic_topicsetup.jpg" alt="Substitutions" width="300px">

---

## State Topic List
These topics are published FROM the MiniClock TO the MQTT broker.

- All State topics are preceded with <b>`stat/[publish_topic]`</b> 
  - Example Full Topic: `stat/miniclock/power`
- Unless otherwise specified, all state topics are published with a retain flag of `TRUE`.

### Only Published at Boot
These initial special topics are only published when the system boots and are not updated until the system restarts again.

Topic `stat/[publish_topic]...`|Payload|Notes / Example
:----|:---:|---
`/ssid` | WiFi SSID | Contains the WiFi SSID that the system is using.
`/ipaddr` | IP Address | The IP address of the system (e.g. '192.168.1.206')
`/macaddr`| MAC Address | The MAC address of the ESP32 (e.g. '00:AA:22:BB:44:CC')
`/version`| Firmware Version | The current firmware version (e.g. 'v0.40')
`/last_boot`* | Date & time of the last boot | Published in YYYY-MM-DD hh:mm:ss format. See special note below.

<b><u>Firmware Version</u></b><br>
When implementing [Home Assistant Discovery](discoverymain), the firmware version is published as part of the device information and not as a usable entity.

<b><u>Last Boot Time</u></b>*<br>
The last boot time is <b>only</b> published when the system's time source is set to use an NTP server.  Otherwise, the system does not know the current date and time at boot and defaults to a starting date/time of midnight on January 1, 2026.  Since this is meaningless as an MQTT topic, the last boot simply isn't published if it can't be retrieved during the boot process.

### Published Upon Each State Change
For these remaining state topics, the payload is refreshed every time the state of that entity changes.

> **🚫 Topics and Payloads for Disabled Hardware**<br>If some hardware has not been enabled via the [Hardware Configuration](initconfig), the topics for those items will still be published at boot time with initial default starting state, but will not be updated.  In general, if the topic has an ON/OFF payload, it will be published as `OFF`.  If it is a numeric payload, it will normally show `0` (or the internal default system value).
{: .important}

Topic `stat/[publish_topic]...`|Payload|Notes / Example
:----|:---:|---
`/power`| `ON` or `OFF`|The current power state of the system
`/mode` | 0 - 7 | Indicates the current standard mode of the clock (e.g. 0=clock, 1=date,etc.) <i>See the [Numeric Value Mappings](numvar) for how these number match up to the mode.</i>
`/brightness`|0 - 255|Current master brightness level of the display.
`/sys_override`| `ON` or `OFF` | Indicates whether the system override is enabled.  See the section on [System Override](override) for more info on this feature.
`/buzzer_enabled`| `ON` or `OFF` | Indicates whether the buzzer has been enabled or not.
`/buzzer_duration` | 0 - 10 | Default length, in seconds, for the buzzer when it sounds.  Will show 0 if the buzzer is disabled.
`/rem_active` | `ON` or `OFF` | Indicates whether an active reminder is in effect and showing on the display.
`/rem_name`| String | Will show the reminder's descriptive name if a reminder is active.  Otherwise, shows `Idle`.
`/date_format`| `MMDD` or `DDMM` | Indicates the display's date format as either Month-Day or Day-Month.
`/hour_format`| `12` or `24` | Indicates whether the time is shown in 12-hour or 24-hour (military) format.
`/ampm_led`| `ON` or `OFF` | When the hour format is 12-hour, indicates whether the display will display a dot for PM.  Always 'OFF' for 24-hour format.
`/temp_units` | `F` or `C` | Indicates whether temperatures are displayed in Fahrenheit or Celcius.
`/temp_display` | `IN`, `OUT` or `DUAL` | When temperature is the mode, indicates whether temperature is shown as only the 'Indoor' temperature, 'Outdoor' temperature on in split dual-mode, showing both.
`/timer_sec` | 0 - 5,999 | Default starting time for the countdown timer.
`/timer_running` | `ON` or `OFF` | Indicates if the timer is actively counting down.  Will be `OFF` when stopped, paused or if the clock's mode is switch to one other than 'Countdown'.
`/score_left` | 0 - 99 | The current 'left' side score for scoreboard mode.
`/score_right` | 0 - 99 | The current 'right' side score for scoreboard mode.
`/text_one`| String | The current text, if any, for Text Line 1.  If empty, a single blank space ' ' is published.  This keeps the topic available in the broker.  Otherwise, publishing a zero-length string would remove the topic.
`/text_two` | String | The current text, if any, for Text Line 2.  If empty, a single blank space ' ' is published.
`/text_row_interval`| 1 - 10 |If both lines of text are used, this indicates how long (in seconds) each row is shown before alternating to the other.
`/text_effect` | 0 - 7 | Text effect to be applied when in Text Mode.  <i>See the [Numeric Value Mappings](numvar) for how these number match up to the effect name.</i>
`/text_speed` | 0 - 10 | The speed of the selected effect.
`/button_a` | `ON` or `OFF` | State of Button A. Will be `ON` when pressed. <i>Note: Because button presses can happen rapidly, an artificial 500 millisecond delay is introduced for all button presses to assure the state truly updates in the broker and will trigger any automations.</i>
`/button_b` | `ON` or `OFF` | State of Button B. Will be `ON` when pressed.  See additional note for Button A.
`/button_c` | `ON` or `OFF` | State of Button C. Will be `ON` when pressed.  See additional note for Button A.
`/temp_int` | Integer | Will show the current value of the indoor temperature.  If no source has been set for the indoor temperature, the value will always be `0`.
`/temp_ext` | Integer | Will show the current value of the outdoor temperature.  If no source has been set for the outdoor temperature, the value will always be `0`.
`/clock_color` | Hex Color String | The current color for the clock/time mode. For this and all color fields listed below, the color is published as a HEX Color String, with the leading '#' sign.  For example, the color green would be shown as `#00ff00`.
`/color_pmdot` | Hex color String | Color for the AM/PM dot indicator.
`/color_datemo` | Hex color String | Color for the month portion of the date display.
`/color_dateday` | Hex color String | Color for the day portion of the date display.
`/color_tempint` | Hex color String | Color for the indoor temperature display.
`/color_tempext` | Hex color String | Color for the outdoor temperature display.
`/color_count` | Hex color String | Color for the countdown timer <i> when actively running and the remaining time is greater than or equal to one minute.</i>
`/color_countpaused` | Hex color String | Color for the countdown when the timer is stopped or paused.
`/color_countfinal` | Hex color String | Color for the countdown timer <i> when actively running and the remaining time is less than one minute.</i>
`/color_scoreleft` | Hex color String | Color for left side score when in scoreboard mode.
`/color_scoreright` | Hex color String | Color for right side score when in scoreboard mode.
`/color_textone` | Hex color String | Color for Text Line 1 when in text mode.
`/color_texttwo` | Hex color String | Color for Text Line 2 when in text mode.
`/light` | JSON | Special topic for Home Assistant Discovery.  See discussion below.

<b><u>Special `light` Topic</u></b><br>
This topic gets created as part of the Discovery process when enabled and is used to keep the Home Assistant light entity card in sync with the LED state.  It is not a topic you would normally use for reporting state or controlling the system.

> **<img src="images/ha_icon.png">&nbsp; Home Assistant Discovery!**<br>
Speaking of Discovery, note that not all of the above topics are included in a discovered device. See the [Home Assistant Discovery](discoverymain) section for a list of which entities and entity states are included.  Topics not included can always be added manually via YAML in Home Assistant if needed.
{: .note } 

Next, we'll take a look at the MQTT Command Topics that can be sent <b><i>to</i></b> the system to control it.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/mqtt' | relative_url }}" class="btn btn-outline"><- Previous: MQTT Setup &amp; Config</a>
  <a href="{{ '/mqttcmd' | relative_url }}" class="btn btn-purple">Next: MQTT Command Topics -></a>
</div>