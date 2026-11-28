---
layout: default
title: System Startup Settings
parent: Initial System Setup
nav_order: 4
---

# System Startup Settings
{: .no_toc }

---

<p align="center">
  <img src="images/top_startsettings.png" alt="Web App Header" width="420px">
</p>

Once you have your hardware and time and temperature sources configured, there is one more section to review before your system is ready to rock and roll!  These are the default system settings that are loaded each time the system boots.  To access these settings, click the 'Startup Settings' button found under the Configuration block on the main page.

<p align="center">
  <img src="images/mainpage_config_startup.jpg" alt="Web App Header" width="250px">
</p>

Recall from the discussion in the [Web App Overview](webapp) that the system uses <i>two</i> sets of configuration variables... a default set that is loaded at boot time and an 'active' set that represents the current state.  This page deals exclusively with the saved default values.  Therefore, when the page loads, it shows the "saved" default values and not necessarily the current active setting or value.

<img src="images/startsettings_pagetop.jpg" alt="pagetop" width="350px">

Like other pages, this one also shows the current version at the top, a navigation button back to the main page and a few reminders.  The settings all appear below and I'll once again break them down by section, starting from the top of the page.

### Default Starting Mode and Overall System Brightness 
<img src="images/startsettings_modebright.jpg" alt="mode" width="340px">


Setting | Purpose
------|------
Starting Mode | Indicates the display mode immediately after boot.  Options include Time, Date, Temperature, Countdown, Scoreboard, Time+Date or Time+Temp.  Note that the last two alternate the display between the two sources per the alternate cycle times (covered below)
Default Brightness|The overall brightness of the LEDs after booting. The slider ranges from 0 - 255, with the actual value shown to the right. Note if you set this value to '2' or lower, you will get a warning that the LEDs may not illuminate at very low brightness levels.

### Default System Colors
<img src="images/startsettings_colors.jpg" alt="colors" width="340px">

Here's where you set your desired colors for all the different display elements.  All are set in an identical manner by clicking in the color box, which will display a 'color picker'.

<b><u>Using the Color Picker</u></b><br>

<img src="images/color_picker.jpg" alt="color picker" width="150px">

The color picker offers multiple ways to set your desired colors. You can set the general color on the horizontal bar and then click the specific color in the large upper box.  Or you can use the eye-dropper to select any color on your current desktop.

Alternatively, you can enter the RGB values directly in the box.  But you can also change the units:

<img src="images/color_picker_units.jpg" alt="color picker" width="150px">

So you can also enter a color by entering HSL values or even a hex color code.  Once your desired color is set, simply click anywhere outside of the color picker to apply the color to your choice.

<i>Note: The color picker looks a bit different on a mobile device and the appearance is somewhat dependent upon the device and operating system, but the overall functionality is still the same.</i>

<< image of phone color picker>>

### Countdown Timer Defaults
<img src="images/startsettings_count.jpg" alt="count" width="340px">

Setting | Purpose
-------|---------
Starting Time | This is the default starting countdown time and is the time that the timer will reset to (unless the <i>active</i> starting time has been changed).  The maximum value is 99 minutes and 59 seconds.
Sound Buzzer | Indicates whether the buzzer should sound at the end of the countdown.  The buzzer must be enabled in the Hardware settings and the buzzer will sound for the default time also specified in the hardware settings.

Remember that these are the <b>boot defaults</b> and most of these settings have corresponding <b>active</b> settings.  So if you haven't changed the starting time after the last boot, resetting the timer will set it to the values listed here.  But if you changed the <i>active</i> starting time, the reset function will set the starting time to this active value instead.

### Scoreboard Defaults
<img src="images/startsettings_score.jpg" alt="score" width="350px">

Setting | Purpose
------|-------
Left/Right Score | Sets the starting score values when the system boots or the scores are reset.  A reset command can be issued via the pushbuttons, MQTT or the API.  You can also directly enter scores on the main web page when scoreboard mode is selected.
Use Decreasing Scores | Instead of scores counting up, your starting scores can be a non-zero positive value and the push buttons on the display will <i>decrease</i> the score with each press instead of increasing.

> **🎲 Why Have Decreasing Scores?**<br>Think games like Magic: The Gathering or maybe Star Realms, where each player starts with "life points" (say 20 or 40) that decrease to zero as the game proceeds.  You can use the 'reverse' option and still use the scoreboard for games such as these.
{: .note}

### Text Display Defaults
<img src="images/startsettings_text.jpg" alt="text" width="350px">

Setting | Purpose
------|------
Text Line One|Up to four alpha-numeric characters (and most symbols) to show on the display.  See additional character notes below.
Text Line Two|Second line of text.  If entered, then text will alternate between the Line One and Line Two
Row Interval|How often, in seconds, to swap the text lines when two lines are entered.
Default Effect|Default text effect to apply to the text.  See below.
Effect Speed|Controls the effect speed

<b><u>Text Lines and Characters</u></b><br>
The text display allows you to show up to four characters in each of two different rows.  However, each character has to be mapped onto a small 3 x 5 grid of pixels.

<p align="center">
<img src="images/startsettings_charmap.jpg" alt="text" width="75px"><br>
<i>Example of mapping the letter "A" to the display</i>
</p>

The system can map all letters and numbers plus most characters (ASCII 32-122), with a couple of exceptions (&#36; and &amp;).  See the section on [Text Characters and Entry](textchars) for more information on how to specify text, align your text and how the row interval is used.  


<b><u>Text Effects and Effect Speed</u></b><br>
In addition to just having your text displayed (or simply alternating with two lines), you can apply a text effect.  Note that how the effect is applied depends upon the effect, whether there are one or two lines of text and a combination of the row interval and/or the effect speed.  See the [Text Effects](texteffect) section for details on how each effect works and the impact of the Row Interval and Effect Speed.

### Alternate Mode Cycle Times
<img src="images/startsettings_cycletime.jpg" alt="text" width="380px">

When a reminder triggers or if you set your display to one of the dual-mode options (Time & Date or Time & Temp), this controls how often and for how long the "primary" mode is displayed before switching and displaying the "alternate" mode.

Mode | Setting | Purpose
----|----|----
Time/Date<br>Time/Temp|Primary: Time<br>Alternate: Date/Time|Primary shows how long the time is shown before switching and displaying the alternate text for the alternate time duration.  Then repeats.
Reminder | Primary: Current mode<br>Alternate: Reminder Text|Primary determines how long the current mode is shown before switching and showing the reminder text for the alternate time.  Then repeats.

<u>Examples:</u> (assume 10 second primary and 2 second secondary times, as shown in the screenshot above)

<i>Dual Time/Date or Time/Temp Mode</i>:  Time will display for 10 seconds, then the date or time is shown for 2 seconds.  After 2 seconds, the pattern continues to repeat.

<i>Reminder Triggers</i>:  Let's say the clock is in standard time mode when a reminder triggers.  The time is shown for 10 seconds, then the reminder text for 2 seconds.  The pattern then repeats.

See the sections on [Reminders](remindermain) and [Text Characters and Entry](textchars) for more information about showing reminders and entering text.

## Saving and Updating the Default Startup Settings
After making the necessary changes for your system, you **must** click the "Save & Reboot" button at the bottom of the page.

![Save_Button](images/initconfig_savebtn.jpg)

The 'Save' button will write the current settings to the saved configuration file.  The system will then reboot and configure the system with these new saved settings.  Once the reboot is complete, all your changes will be active.

>⚠️ **Navigating Away Will Lose Changes**<br>If you make changes on the page and then navigate to a different page (or close the browser) _before_ clicking the 'Save & Reboot' button, all changes will be lost!
{: .important}

If you have made changes but not yet saved them, you can use the 'Reset' button to restore all starting settings back to their last saved default values.

## Next Steps
Once you've completed this section, your system is now ready for use!  But there's still a lot that can be done with the MiniClock that we haven't covered yet.  We'll cover these features in the next sections, starting with General System Use.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/timetemp' | relative_url }}" class="btn btn-outline"><- Previous: Time &amp; Temperature Setup</a>
  <a href="{{ '/usingmain' | relative_url }}" class="btn btn-purple">Next: General System Use -></a>
</div>
