---
layout: default
title: Modes & Active Settings
parent: General System Use
nav_order: 1
---

# Display Modes and Active Settings
{: .no_toc }

---

<p align="center">
  <img src="images/top_modes.png" alt="Web App Header" width="400px">
</p>

The most common controls and active settings are provided right at the top of the main page of the web application.  Different active settings will appear under the mode buttons depending on the current active mode. These will be covered below.  

## Power, Brightness and Display Mode


<p align="center">
  <img src="images/mode_maintop.jpg" alt="Web App Header" width="300px">
</p>

Control | Purpose
------|--------
Power Button | Toggles the power off/on.  See the discussion below for what features and services remain available when the power is "OFF".
Brightness | This is the master brightness level for the LED display.  It can range from 0 - 255, with the current active value shown to the right of the slider.  Note that a warning may appear at very low brightness levels stating that the LEDs <i>may</i> not illuminate at very low values (< 3).
Mode Buttons | Immediately switches the display to the selected mode. In addition, the active settings that appear immediately under the mode buttons will change to show the particular active settings for the selected mode. 

For the controls listed above, there is no "submit" button.  As soon as you click a button or change the brightness slider, the change is immediately sent to the device.  Also note that these controls always stay in sync with the actual state, even if the state is changed outside of the web app (e.g. button press, MQTT/API command, etc.).

<b><u>Understanding the Power State</u></b><br>
It's important to understand that when you switch the master power setting to 'OFF', via the web interface, push button or automation, the system does not completely power off.  Instead, it enters a 'low power' state. 

In this state, the display blanks and active sensor polling (including any OWM API calls) is paused to save power. 

However, the controller's Wi-Fi, Web Server, and MQTT connection remain fully active in the background. Commands sent via MQTT or the API are processed immediately and stored in memory, making them ready to display the moment power is restored. Additionally, Button A remains active to wake the device at any time, and any reminder configured with Override Power Off will automatically wake the display and sound the alert.

## Display Modes

The system has eight "standard" display modes. This does not include reminders or the manual control of the display available via MQTT/API. The web interface (or MQTT/API) allows you to directly jump to any mode.  However, when using the mode push button, the display modes will cycle in the following order:

Clock (time) &rarr; Date &rarr; Temperature &rarr; Timer &rarr; Scoreboard &rarr; Text &rarr; Dual Time/Date &rarr; Dual Time/Temp

See the section on [Using the Local Pushbuttons](pushbuttons) for more details on what the push buttons do in the various display modes.

When a mode is selected, then the active fields below the mode buttons change to show the applicable active settings for that mode.  Each of the modes and the related active controls are listed next.

> **🔍 Default and Active Settings**<br>While covered in a couple sections already, default and active settings are nearly identical.  We covered setting the 'defaults' in the Time &amp; Temperature setup and the System Startup Settings.  In this section, we are covering many of the same settings, but as the 'active' version.  If you have additional questions about a particular setting, be sure to also check out that setting in the [Time and Temperature Setup](timetemp) or [System Startup Settings](startsettings), as it may include additional information not repeated here.
{: .important}

Also be sure you've reviewed the information in the prior section [General System Use](usingmain) so you understand what the "Load Defaults", "Apply" and "Set as Defaults" buttons do for each active setting form.

<i>Note:</i> In the settings shown below, if a setting is shown in <font color="lime">color </font> (most often this is a button), then changing or clicking immedately sends the change to the display.  For these, you do not need to 'Apply' the change or click any of the bottom buttons.

### Clock (Time) Mode
<img src="images/mode_clock.jpg" alt="clock mode" width="100px"><br><br>
<img src="images/mode_activeclock.jpg" alt="clock settings" width="320px">

Setting | Purpose
-----|-----
Time Format | Shows the current time in 12-hour or 24-hour (military) format.
Time Color | Select the active color for the time display
AM/PM Indicator | Only available in 12-hour format.  Shows a small dot in the upper left corner to indicate PM times.  Automatically disabled when 24-hour time is selected.
PM Indicator Color | If the AM/PM indicator is enabled, set the color for the dot.
<font color="#a0ec81">Load Defaults Button</font> | Loads, <i>but does not activate</i>, the last saved default values into the form.  You must also 'Apply' these after loading if you want them to become active.
<font color="#a0ec81">Apply Button</font> | Immediately applies the entered settings as the new 'active' settings.  The changes are shown on the display (if applicable) and these settings will remain in effect until changed again or until the system reboots.
<font color="#f43333">Set as Defaults Button</font> | If you want to make the active settings the new boot defaults, you can apply them directly from this form.  The system will write the settings to the configuration file as the new boot defaults and the system will then restart.

> **🤼‍♂️ The Resync Link**<br>You may notice that each mode's active settings form has a small 'Resync...' link listed at the top right of the form.  While the master power, brightness and mode controls always stay in sync with the actual state of the MiniClock, changes to the active values for the individual modes do not auto-sync.  This means that if a setting was changed elsewhere (another user, MQTT, API, automation, etc.), the clock may have a different active setting than what is shown.  You can click the 'Resync' link on any mode's active setting form to sync up what is shown on the page with the current active settings of the system.
{: .note}

### Date
<img src="images/mode_date.jpg" alt="date mode" width="100px"><br><br>
<img src="images/mode_activedate.jpg" alt="date settings" width="320px">

Setting | Purpose
-----|-----
Date Format | Show the date as month-day (MM-DD) or as day-month (DD-MM)
Date Month Color | Select the active color for the month
Date Day Color | Select the active color for the day.  Can be the same or different as the month color.

<i>The Resync link and buttons below the settings function the same as Clock Mode.</i>

### Temperature(s)
<img src="images/mode_temperature.jpg" alt="temp mode" width="170px"><br><br>
<img src="images/mode_activetemp.jpg" alt="temp settings" width="320px">

Setting | Purpose
-----|-----
Units| Select whether to display temperatures in &deg;F or &deg;C.  See the notes on [Temperature Conversion](timetemp#notes-on-temperature-conversions) in the Time &amp; Temperature Setup section for more info on when and how temperatures are converted.
Display | You may show a single temperature (indoor or outdoor) with the units, or as dual-temperature which shows both temperatures side by side.  See the section on [Time and Temperature Setup](timetemp) for limitations on displaying temperatures, especially when using dual-mode.
Indoor Temp Color | Select the active color for the indoor temperature display.
Outdoor Temp Color | Select the active color for the outdoor temperature.  If you plan on using dual-mode, it is recommended that the indoor and outdoor temperatures use different colors.

<i>The Resync link and buttons below the settings function the same as Clock Mode.</i>

### Countdown Timer
<img src="images/mode_timer.jpg" alt="timer mode" width="100px"><br><br>
<img src="images/mode_activecount.jpg" alt="timer settings" width="320px">

Setting | Purpose
-----|-----
Starting Time | Set the active starting/reset time for the countdown timer.  Apply to the display with the 'Apply' or 'Reset Timer' buttons.  Maximum time is 99:59 and the minimum time is 00:01.
<font color="lime">Start Timer Button</font> | This immediately starts the timer (if any time is remaining).  Once clicked, the button switches to a red Stop button. When "Stop" is shown, clicking the button will pause/stop the timer. Clicking again will restart the timer from the paused time.
<font color="yellow">Reset Timer</font> | Resets the countdown time to the values shown in the starting time box.
Sound Buzzer | Toggle to enable or disable the buzzer at the end of the countdown.  Will be disabled if the buzzer is not enabled under [Hardware Settings](initconfig#buzzer).
Buzzer Duration | How long the buzzer should sound, if enabled.  Valid range is 0-5 seconds.
<font color="cyan">Test Button</font> | Just tests the buzzer and sounds it for the listed buzzer duration. Will not function if the button is not enabled in the hardware.
Paused Color | The color for the countdown display when the timer is paused/not running.
Running Color | The color for the countdown display when more than one minute or more remains on the timer.
Final Min Color | The color for the countdown display when you hit the "final countdown" (the remaining time falls below one minute - epic synth riff not included!).  You can set all three colors the same if desired.  But note if the Final Min Color is different than the Running Color and the starting time is one minute or less, the Running Color will never be shown.

<i>The Resync link and buttons below the settings function the same as Clock Mode.</i>

>**⚠️ Special Note When a Countdown is Running**<br>When the current mode is 'Countdown' and the timer is actively running, changing to a different mode will a<i>utomatically pause the timer</i>.  Return to Countdown mode and restart the timer to resume the countdown from the paused time.
{: .important}

### Scoreboard
<img src="images/mode_score.jpg" alt="score mode" width="100px"><br><br>
<img src="images/mode_activescore.jpg" alt="score settings" width="320px">

Setting | Purpose
-----|-----
Score Entry (Left &amp; Right) | Enter a value for either score directly into the input field.  Valid values are 0-99 for both scores. <b><i>You must click the 'Apply' button after entering scores to send them to the display.</i></b>
<font color="Gold">Score Buttons</font> | You can use these buttons to reset a score to zero (0) or to increase (+) or decrease (-) the score.  When clicking one of these score buttons, the score on the display is immediately updated.  You <i>do not</i> need to click the Apply button for these options.
Score Colors | Set the active color for the left and right scores.

<i>The Resync link and buttons below the settings function the same as Clock Mode, <b> with one exception in this case:</b></i> 

For the score settings, applying the defaults only loads the score colors.  In this case (and in the event "live" score tracking is occurring), the active scores are not set to the saved starting defaults.  Again, you can always enter any scores desired directly into the score boxes and 'Apply' them.

### Text Mode
<img src="images/startsettings_text_display.jpg" alt="text mode" width="100px"><br><br>
<img src="images/mode_activetext.jpg" alt="text settings" width="320px">

Setting | Purpose
-----|-----
Text 1 &amp; Text 2 | Enter up to two lines of text. Each line can hold up to four characters each.  If only Text 1 is entered, it will be statically shown on the display.  If Text 2 is present, then the two text lines will alternate on the display, based on the Row Interval Time.
Colors | Select the active text color for Text 1 and Text 2.  These may be the same or different colors.
Row Interval | When two lines of text are entered, each row will be shown for the interval time (in seconds).  The two text lines will alternate continuously until changed. Ignored by certain text effects. Valid range is 1 - 10 seconds.
Text Effect | Apply one of seven different effects to the text, such as having one letter appear at a time, having the text fade-in or fade-out, etc.  See the dedicated [Text Effects](texteffects) section for more information on the available effects and how the Row Interval and Effect Speed impact these effects.
Effect Speed|Impacts the speed of the applied effect. Not used by every effect.  See the [Text Effects](texteffects) section.

<i>The Resync link and buttons below the settings function the same as Clock Mode.</i>

### Dual Time / Date
<img src="images/mode_dualdate.jpg" alt="dual date mode" width="230px"><br><br>
<img src="images/mode_activedualdate.jpg" alt="dual date info" width="320px">

In dual Time-Date mode, the time and date alternate on the display.  The time is shown for the Primary Cycle time, while the date is shown for the Alternate Cycle time.  See [Alternate Mode Cycle Time](startsettings#alternate-mode-cycle-times) under the System Startup Settings for more information on cycle times and use.

There are no active settings for dual-mode.  Instead, you set the active settings under the Clock or Date modes.

### Dual Time / Temperature
<img src="images/mode_dualtemp.png" alt="dual temp mode" width="220px"><br><br>
<img src="images/mode_activedualtemp.jpg" alt="dual temp info" width="320px">

In dual Time-Temperature mode, the time and temperature(s) alternate on the display.  The time is shown for the Primary Cycle time, while the temperature is shown for the Alternate Cycle time.  See [Alternate Mode Cycle Time](startsettings#alternate-mode-cycle-times) under the System Startup Settings for more information on cycle times and use.

There are no active setting for dual-mode.  Instead, you set the active settings under the Clock or Temperature modes.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/usingmain' | relative_url }}" class="btn btn-outline"><- Previous: General System Use</a>
  <a href="{{ '/pushbuttons' | relative_url }}" class="btn btn-purple">Next: Using the Local Pushbuttons -></a>
</div>