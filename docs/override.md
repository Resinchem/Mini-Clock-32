---
layout: default
title: System Override
parent: Optional Integrations
nav_order: 5
---

# The System Override Feature and Use Cases
{: .no_toc }

---

<p align="center">
  <img src="images/top_override.png" alt="API Topics" width="300px">
</p>

If you integrate your system with third party applications (e.g. Home Assistant, NodeRED, etc.), you can greatly extend the functionality and use of the MiniClock by overriding the standard features and taking direct control of the matrix display and some of the other hardware (such as the buzzer if installed/enabled).

The system can be placed into system override mode via a simple `sys_override` or `override` command using either MQTT or the API (see the previous command sections for the exact format and payload).  Similarly, you can restore the system to normal operation by turning the override back off again.

Before we get into use of the system when in override mode, it is important to understand what system override halts and what features continue to execute.

## Override Mode System Operations

### Halted Processes in Override Mode
When the system is placed into override mode, the matrix display is immediately blanked.  In addition, these additional processes are halted, skipped or ignored:
- **Standard Display Rendering**: The system will not automatically send anything to the display.  The only thing that the display will show is what is sent over from the override commands/third-party system.

- **Pushbuttons**: All physical pushbutton presses are ignored.  The pushbuttons are entirely non-functional when in override mode <i>including registering button presses via MQTT</i>.

- **Scheduled Reminders**: All scheduled local reminders are ignored and will not display if triggered.  This includes any buzzer sounds if configured.  If the reminder is still 'active' when override mode is disabled, the reminder will begin showing as normal.

- **Temperature Polling**: Background processes that automatically update the temperature (AHT20 sensor, Open Weather Map) are halted.  The temperatures will be updated as soon as override mode is disabled.

- **Auto On/Off Routines**: If you have scheduled the Auto On/Off feature for the system, this is ignored when in override mode and the system will neither auto-sleep or auto-wake when in override mode.

### What continues to run and function

- **Network & Command Processing**: The MQTT client and HTTP API remain fully active and responsive, listening for incoming commands.

- **Buzzer**: The buzzer can still manually be sounded with the `beep` command.  However, any commands for the buzzer are automatically ignored if the buzzer is not enabled in the hardware settings.

- **Web Interface**: The web server continues to run. The main page displays a yellow "System Override Active" banner, hides the normal controls, and provides a button to manually disable the override if the external system fails to release it.
<p align="center">
  <img src="images/override_webbanner.jpg" alt="Override banner" width="400px">
</p>

- **Internal Timekeeping**: The internal RTC continues to keep exact time in the background. If NTP auto-sync is enabled, or if MQTT/API live time payloads are received, they continue to sync the clock silently.

- **Background Variable Updating**: Incoming commands that target standard variables (like brightness, clock_mode, or text_one) are processed and saved in memory. They will take effect the moment the system override is cleared but won't show any immediate effect while the system is still in override mode.

- **Arduino OTA**: The device continues to listen for over-the-air firmware updates.  But running an actual update will result in a system reboot and the system returning to normal operating mode (override disabled by the reboot).

### Actions that <b>automatically</b> enable/disable the system override
While you can always explicitly enable or disable the system override by using the `override` or `sys_override` commands, certain commands or actions will set the system override state automatically.

<i>Actions/Commands that automatically <b><font color="red">DISABLE</font></b> override mode:</i>

- **System Reboot**: Rebooting the system will always place the system in normal operating mode, regardless of the override status prior to the boot.

- **Power Command**: Issuing a `power` command (either ON or OFF) disables override mode.  If 'ON' is used, the clock immediately returns to normal operation with the clock displaying the last active mode.

- **Mode Commands**: Issuing a `mode` or `clock_mode` command will automatically disable the override and immediately show the specified mode with the last active settings.

- **Timer Commands**: Issuing any command that starts, stops, resets or clears the timer will override the system, show the system in countdown timer mode and if a start command was issued, immediately start the timer.  Does **_not_** apply to commands that simply set the starting time (e.g. `timer_set`\\`timer_sec`).

<i>Actions/Commands that automatically <b><font color="lime">ENABLE</font></b> override mode:</i>
 - **Override Commands**: Any command that begins with `over_` are intended for use only when the system is in override mode, so issuing any of them will automatically put the system into override mode without requiring the `override` command to be sent first.  These are basically the commands covered below.

> **⛔Be sure to disable override when finished!**<br>Unless one of the actions or commands listed above are used that automatically disable the override, the system will _**remain in override mode until explicitly disabled**_! If you find that the display is suddenly blank or the system isn't responding to normal commands, check the web page to see if the system is in override mode.  If all else fails, reboot the system to restore normal operation.
{: .warning}

## Override Commands

You can find the exact syntax and use for these commands in either the [MQTT Command](mqttcmd) or [API Command](api) sections depending on which version you are using. This section just provides additional information on how these commands work and how they render information on the display.  Parameters surrounded by brackets (`[value]`) are optional.  For the examples, I'll be showing the API version of the command.

> **🎨 Using HEX Color Strings**<br>For both MQTT and the API, colors are passed using Hex Color strings.  When using MQTT, the color payload may include or omit the leading `#` (both `#000000` and `000000` are valid).  However, when using the API, <i>you must omit the leading `#`</i>!  If you include the hash mark when using the API, the command will be rejected.
{: .note}


### <font color="salmon">Clear the Display (or fill with a single color)</font>
<b><i>Command:</i></b>&emsp;<font color="cyan">over_clear</font> (or `over_wipe`, `over_fill`)<br>
<b><i>Parameter:</i></b>&emsp;<font color="lime">[HEX Color String]</font>
<br><br>
This command clears the display (color parameter omitted) or fills the entire display with a single color specified by <font color="lime">[HEX Color String]</font>.  If your system requires that a parameter (payload) value be included and you just want to clear the display, use BLACK (`000000`) as the HEX Color string.

<i>Example</i>: `.../api?over_fill=00ff00` (fill display with green)

<img src="images/override_fill.jpg" alt="fill example" width="200px">

### <font color="salmon">Draw Text on the Display</font>

<b><i>Command:</i></b>&emsp;<font color="cyan">over_text</font><br>
<b><i>Parameter:</i></b>&emsp;<font color="lime">TEXT, [HEX Color String]</font>

This command simply blanks the display and then shows up to a four character ASCII string on the display. If less than 4 characters are passed, the text is left-justified.  But you can force the text to the right by including one or more special "space" characters (`$`) in the text.  See the section on [Text Characters and Entry](textchar) for more information on valid characters and other restrictions.

<i>Example</i>: `.../api?over_text=help`

<img src="images/override_overtext.jpg" alt="fill example" width="200px">

### <font color="salmon">Draw Single Character in a segment</font>

<b><i>Command:</i></b>&emsp;<font color="cyan">over_char</font><br>
<b><i>Parameter:</i></b>&emsp;<font color="lime">TEXT, SEGMENT, HEX Color String</font>

This command allows you to place a single valid ASCII character in any one of the four "segments".  Looking at the image above, each letter is in a segment, which are numbered from 0-3, starting on the right.  So, the letter "E" above is located in Segment 2.  Only the target segment is cleared before rendering the character.  The other three segments remain unchanged.  All three parameters are required for this command.

<i>Example</i>: `.../api?over_char=3,2,00ff00`

<img src="images/override_overchar.jpg" alt="fill example" width="200px">

Note in this example, only segment 2 was overwritten from the previous step.  If I just wanted "3" on the display with nothing else, I'd either have to clear the display first, or fill the other segments with a blank character (e.g. `$`).

### <font color="salmon">Draw Custom Symbol (map) in a segment</font>

<b><i>Command:</i></b>&emsp;<font color="cyan">over_map</font><br>
<b><i>Parameter:</i></b>&emsp;<font color="lime">MAP, SEGMENT, HEX Color String</font>

This is similar to `over_char` but instead of passing an ASCII character, you pass a 15-digit string of 1's and 0's that acts as a map to toggle individual LEDs within the segment off or on.  This allows you to draw symbols or other non-ASCII characters.  See the section on [Text Characters and Entry](textchar) for more information on creating the map.  All three parameters are required.

<i>Example</i>: `.../api?over_map=101010101010101,2,ffff00`

<img src="images/override_overmap.jpg" alt="fill example" width="200px">

The top image shows the custom map drawn on a blank display.  But like `over_char` the map will only overwrite the target segment, leaving any other segments intact.

### <font color="salmon">Turn on a single LED</font>

<b><i>Command:</i></b>&emsp;<font color="cyan">over_led_on</font><br>
<b><i>Parameter:</i></b>&emsp;<font color="lime">LEDNUM, HEX Color String</font>

As expected, this simply turns a single LED on in the HEX Color specified.  If the LED is already on, then just the color is updated. No other LEDs are changed.

<i>Example</i>: `.../api?over_led_on=48,ffff00`

<img src="images/override_ledon.jpg" alt="fill example" width="200px">

### <font color="salmon">Turn off a single LED</font>

<b><i>Command:</i></b>&emsp;<font color="cyan">over_led_off</font><br>
<b><i>Parameter:</i></b>&emsp;<font color="lime">LEDNUM</font>

This is just the opposite and  turns a single LED off. No other LEDs are changed.

<i>Example</i>: `.../api?over_led_off=48`

<img src="images/override_ledoff.jpg" alt="fill example" width="200px">

## Additional Commands when in Override Mode
Besides the override commands, there are a handful of other MQTT/API commands that can be used when the system is in override mode. Some, as covered above (but listed again here), will automaticallly change the override state.  See the [MQTT Commands](mqttcmd) or the [API Commands](api) for full details on syntax and use.

Base Command | Use | Disables Override
-----|-------|:----:
`power` | Toggles the system power off/on | YES
`mode` | Sets the display to one of the standard modes | YES
`timer_run` | Starts/Stops the timer.  Switches display to countdown mode | YES
`timer_reset` | Resets the timer. Switches to countdown mode | YES
`timer_clear` | Clears any time from the timer. Switches to countdown mode | YES
`brightness` | Sets the brightness of the LEDs | NO
`beep` | Sounds the buzzer (if enabled in hardware) | NO

## Combining Override Commands to Create Unique Uses
Using different combinations of the above override commands, you can use the display for all sort of other purposes not included in the standard firmware.

<img src="images/override_progressbar.jpg" alt="fill example" width="200px">

This is an example "progress bar" that tracks and shows the progress of my print on my 3D printer.  Home Assistant automations read the current job progress and then sends commands to update the progress bar on the display.  This is just one example of things you can do with the display in override mode!

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/api' | relative_url }}" class="btn btn-outline"><- Previous: HTTP API Commands &amp; Config</a>
  <a href="{{ '/discoverymain' | relative_url }}" class="btn btn-purple">Next: Home Assistant Discovery -></a>
</div>