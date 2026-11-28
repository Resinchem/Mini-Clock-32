---
layout: default
title: Setup Reminders
parent: Reminders
nav_order: 1
---

# Creating and Managing Reminders
{: .no_toc }

---

<p align="center">
  <img src="images/top_remindercreate.png" alt="Web App Header" width="450px">
</p>

The reminder system allows you to specify up to 10 separate reminders that will flash on the display at the scheduled date and time.

<p align="center">
  <img src="images/reminder_examples.jpg" alt="Web App Header" width="400px">
</p>

Each reminder can be a single occurrence or can be configured to repeat on a regular schedule.  Each reminder has its own text message and colors.  In addition, if you installed and enabled a buzzer, you can also have the reminder emit an audible beep that can also occur once or repeat at a set interval.  As we cover the creation, management and handling of reminders, keep these key points in mind:

- Reminders, when triggered, will show on the display, alternating with the active mode.  How reminders are rendered on the display is covered in the next section [How Reminders are Displayed](reminderdisplay).

- If the system is powered off, the reminder can be configured to automatically wake the clock.  Otherwise, when the clock is powered back on, the reminder will immediately show if it is still in its active display window.

- Similarly, if an operation is occurring that 'blocks' normal processing (e.g. firmware update, system override is in effect, etc.), the reminder will be shown as soon as normal operation is restored if it is still in its active window.

## Accessing the Reminder System
<img src="images/reminder_mainpage.jpg" alt="main page" width="320px">

Reminders have their own dedicated page in the web app.  This is accessed via the 'Reminder Setup' button found under the System Configuration section on the main page.

<i>Note: It is also possible to create reminders, or ad-hoc alerts, from external systems like Home Assistant via MQTT or the API.  See the [Optional Integrations](integrationmain) for more info.</i>

## Reminder Summary List and Setting the Priority
<br>
<img src="images/reminder_toplist.jpg" alt="main page" width="350px">

At the top, like all pages, you will find the current version number and a navigational button to return to the main page.  Directly under that, you will find a summary list of all your defined reminders.  The system will allow up to ten total reminders to be defined.  In addition to the name of the reminder, the repeat schedule and the reminder text that will be displayed, there are also a few controls.

Control | Purpose
------|------
Enabled | Use to temporarily disable a reminder.  See discussion below.
Edit | Opens up the editor for the reminder.  Editing is covered below.
Priority Order | If two or more reminders overlap, the one with the highest priority (closer to the top of the list) will be shown.  Use the arrows to move a reminder up or down in the list.  When clicked, the reminder will "swap places" with the reminder above or below it.

<b><u>Enabling / Disabling Reminders</u></b><br>
If you have a situation where you wish to temporarily halt a reminder (like the Submit Wrksheet reminder above), there is no need to delete and later recreate the reminder.  Instead you can just disable the reminder by toggling the Enabled switch to OFF.  Disabled reminders stay in the system but won't trigger or show on the display.

<b><u>Reminder Priority Order</u></b><br>
It is possible to schedule reminders that overlap.  If this occurs, then the 'higher' priority reminder in the list will be shown.  If this reminder is dismissed and the lower priority reminder is still 'active', then the second reminder will immediately begin to show.

## Editing a Reminder
When you click the edit button next to an existing reminder or an empty slot, the edit form opens immediately below the list.

<img src="images/reminder_editform.jpg" alt="edit form" width="320px">

<b><u>General Settings</u></b>

Setting | Purpose/Use
-----|-----
Enable Reminder | Temporarily disable the reminder.  Works identically to the enable switch shown in the summary list and as described above.
Override Power Off | By default, if the system is in a Power OFF state, the reminder will not show.  Toggling this on will force the system to power on and show the reminder.
Reference Name | Just a name you give to the reminder for the summary list. Does not affect what is shown on the display.

<i>Note: If the "Override Power Off" is enabled and the reminder wakes the system, the system remains on after the reminder is dismissed or expires.</i>

<b><u>Message and Color</u></b>

Setting | Purpose/Use
-------|--------
Line 1/2 | Enter up to two lines of four characters each.  Follows the same rules as the standard Text Mode.  See the [Text Characters and Entry](charmap) section under additional information for more details on permitted characters and restrictions.
Colors | Select a color for each line of text.  These can be the same or different colors.

<i>If only using one line of text, enter it in Line 1 and leave Line 2 empty.  If you enter text in Line 2, but leave Line 1 empty, the display will remain blank for half of the reminder's cycle time (Line 1 will still be shown, but as a blank display).</i>

<b><u>Schedule &amp; Repeat Options</u></b>

You can schedule your reminder as a single event or as a repeating reminder with a variety of different options.  The entry fields will change based on the Repeat Rule selected.  All the various repeat options and data entry fields are in their own section that follows below.

> **➰What Happens if the System Reboots?**<br>If the system is restarted, any previously dismissed reminders for the current display remain 'dismissed' until they trigger again.  However, if a reminder is actively displaying when the reboot occurs, that reminder will begin displaying again after the reboot completes.
{: .note}

<b><u>Active Time Window</u></b>

While Schedule &amp; Repeat specifies the day or date for the reminder, the Active Time Window specifies the time that the reminder will be shown and for how long it remains "active" if not dismissed.

Setting | Purpose/Use
------|----------
Start Time | Enter the time (hh:mm) that the reminder should trigger and begin displaying.  Time <b>must</b> be entered in 24-hour format (e.g. 15:00 for 3:00 pm).
End Time | Enter the time (hh:mm) when the reminder should expire and automatically be dismissed if it isn't dismissed prior.  For no end time and to have the reminder continue to display until manually dismissed, enter 00:00 for the end time.  Time must be entered in 24-hour format.

<i>Note: If entering an End Time, it must be later than the Start Time.  Active windows cannot span midnight.  However, if you wish for a reminder to immediately begin showing at midnight on the scheduled date and remain on until dismissed, use 00:00 for <b>both</b> the start and end time.</i>

> **🕛 Reminders Auto-Dismissed at Midnight**<br>Reminders based on date, with an optional time window that restricts the time within that day for displaying the reminder.  But if a reminder is actively showing and not dismissed before midnight, the system will automatically clear it when the new day begins.
{: .important}

<b><u>Audio Alerts</u></b>

If a buzzer is installed and enabled, you can also have the reminder sound an audio alert when it triggers.

Setting | Purpose/Use
------|------
Buzzer Duration | How long the buzzer sounds when the reminder triggers.  Enter 0 to disable and not sound an alert.  Maximum time is 5 seconds.
Repeat Buzzer | You can optionally have the buzzer repeat on a set cycle.  Enter the time (min:sec) for how often the buzzer will sound again for the buzzer duration.  Enter 00:00 to disable the repeat.  In this case, the buzzer will only sound once (as long as duration > 0) when the reminder first triggers.

In the above screenshot example, this reminder would sound the buzzer for 1 second when the reminder triggers, and then repeat the buzzer for 1 second every 6 minutes and 30 seconds until the reminder is muted or dismissed.

<i>Note: To protect the ESP32 due to potential high current draw from the speaker, the repeat time must be equal to or greater than the duration.  This limits the duty-cycle time to a 50% maximum.</i>

### Schedule and Repeat Options

The Reminder System provides a full range of repeat options for a reminder.  As mentioned above, the data fields change based on the repeat option selected.  This section will cover the different options and data fields.  Remember, if a time window is specified, the reminder will not show until the start of that window.  If no window is specified (or the Start Time is 00:00), the reminder will trigger and be shown starting at midnight.

<b><u>One-Time Event</u></b><br>
<img src="images/reminder_repeat_once.jpg" alt="repeat once" width="300px">

This reminder only fires once on the specified date.  After it is dismissed, it never occurs again.<br><font color="plum"><i>Example: As shown, this reminder will fire on November 20, 2026 and never repeat.</i></font>

Setting | Use/Purpose
-------|-------
Target Date | Full date for the reminder.

<b><u>Weekly by Day of Week</u></b><br>
<img src="images/reminder_repeat_weekly.jpg" alt="repeat weekly" width="300px">

This type of reminder will fire every week on the days that are checked.<br><font color="plum"><i>Example: The reminder will repeat every week on Tuesdays and Thursdays.</i></font>

Setting | Use/Purpose
-------|-------
Day(s) of Week | Repeat the reminder each week for the selected days.

<b><u>Monthly by Specific Day</u></b><br>
<img src="images/reminder_repeat_monthly.jpg" alt="repeat monthly" width="300px">

For this reminder, it will repeat every month on the specified day.  To select the last day of the month, leave blank.  The system will then automatically trigger the reminder on the last day, whether this is the 28th, 29th (leap year), 30th or 31st.<br><font color="plum"><i>Example: The reminder will repeat on the 20th of each month.</i></font>

Setting | Use/Purpose
-------|-------
Day of Month | Enter the day of the month for the reminder. Leave blank to select the last day of the month.

<b><u>Monthly by Nth Weekday</u></b><br>
<img src="images/reminder_repeat_monthweekday.jpg" alt="repeat monthweek" width="300px">

These reminders will repeat on the selected occurrence of that weekday in the month.  A single or multiple days can be selected and the reminder will repeat for each day's occurrence in that month.  Select 'Last' for the last occurrence, whether that weekday appears 4 or 5 times in the month.<br><font color="plum"><i>Example: This reminder will repeat on the 2nd Friday of every month.</i></font>

Setting | Use/Purpose
-------|-------
Weekdays | Select one or more weekdays. The reminder will be shown for all selected days.
Occurrence | Select the occurrence in the month for the weekday(s).  You can select the 1st - 5th occurrence, or select 'Last' for the last occurrence of that weekday in the month.

<b><u>Annually</u></b><br>
<img src="images/reminder_repeat_annual.jpg" alt="repeat annual" width="300px">

This reminder repeats annually on the entered date.  Great for birthday or anniversary reminders!<br><font color="plum"><i>Example: This reminder will trigger every year on November 20.</i></font>

Setting | Use/Purpose
-------|---------
Annual Date | Enter the month and day for the annual event.

<b><u>Set Day Interval</u></b><br>
<img src="images/reminder_repeat_dayint.jpg" alt="repeat day int" width="300px">

These types of reminders will repeat every X number of days, based on an initial starting (anchor) date.  If the anchor date is in the past, then the reminder will fire for the first time 22 days (or any multiple of 22) after the anchor date.<br><font color="plum"><i>The reminder triggers for the first time on November 11, 2026 and then repeats every 22 days.</i></font>

## Saving and Deleting Reminders
At the bottom of the reminder edit form, you will find three command buttons. All three buttons will close the edit form:

<img src="images/reminder_edit_buttons.jpg" alt="edit buttons" width="300px">

Button | Purpose
-----|-----
<font color="pink">Save Reminder</font> | This saves your reminder to the reminder config file.  If the current date/time falls within the reminder's date/time window, the reminder will immediately trigger and be shown on the display.
Cancel | Discards any changes and simply closes the edit form.  No changes are made to the existing reminder (or empty slot).
<font color="red">Clear Slot</font> | This effectively deletes the reminder and empties the slot for reuse later.

## The Saved Reminder Configuration
When you edit or save a reminder, it is immediately written to a special reminder configuration file so that the settings are maintained should the MiniClock lose power or be rebooted.  If you are having issues with your reminders, the standard [Configuration Dump](commands#config-dump) feature under the Controller commands includes a section showing the raw JSON of the saved reminders.

<img src="images/commands_configremind.jpg" alt="reminder config" width="350px">

You can always check this file to see the saved, raw reminder settings in use by the system.

In the next section, we'll cover how reminders are shown on the display when triggered.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/remindermain' | relative_url }}" class="btn btn-outline"><- Previous: The Reminder System</a>
  <a href="{{ '/reminderdisplay' | relative_url }}" class="btn btn-purple">Next: Reminder Displays  -></a>
</div>