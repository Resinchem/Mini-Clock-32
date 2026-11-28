---
layout: default
title: Reminder Displays
parent: Reminders
nav_order: 2
---

# How Reminders are Shown
{: .no_toc }

---

<p align="center">
  <img src="images/top_reminderdisplay.png" alt="Web App Header" width="450px">
</p>

This section covers how reminders are shown on the display when triggered, and how they impact the active display mode.

The most important concept here is to understand the Display Cycle Times and how they impact the display of a reminder.  The cycle times are covered under the [System Startup Settings](startsettings#alternate-mode-cycle-times), but here is a quick recap.

## Alternating Display Cycle Times

<img src="images/startsettings_cycletime.jpg" alt="cycle times" width="400px">

The cycle times are used for situations where the display is being used for showing two different items.  For the purpose of reminders:

- Primary Mode Cycle Time: Refers to the active standard mode of the display.  This could be the time (clock), date, temperature, scoreboard, etc.
- Alternate Mode Cycle Time: In this case, this refers to the reminder text.

So, using the above screen shot above, if the clock was showing as the primary mode and a reminder triggers, the reminder will be shown for two seconds, the time for 10 seconds, the reminder for 2 seconds, etc.

<img src="images/reminderdisplay_cycles.jpg" alt="Web App Header" width="350px">

<i>Note: If the reminder uses two lines of text, each line is shown for 1/2 of the alternate cycle time.  In the above example "FEED" would show for one second, followed by "CAT" for one second.</i>

But what if the primary mode is already a mode that alternates what is shown?  This could be the standard text display with two lines of text or one of the standard dual-mode options, like Time &amp; Date or Time &amp; Temps.  The display actually works exactly the same when a reminder is triggered.

<img src="images/reminderdisplay_cycles_dual.jpg" alt="Web App Header" width="350px">

In this case, the standard primary mode functions just like it was the only display <i>during its display cycle window</i>.  For example, if there are two lines of text and a text effect is in effect, the two text lines will alternate according to the effect, row interval and effect speed during the 10 seconds it is displayed.  The reminder is then shown for 2 seconds.  Then when the primary mode repeats, the effect begins again.

You may need to experiment with the cycle times to determine how often (and for how long) a reminder "interrupts" the primary display to show its message.  If you want the time equally split, then just set both the primary and alternate mode cycle times to the same value.  For example, setting both to 5 seconds means that the primary display and reminder text will alternate equally at five second intervals.

### Alerts (Ad-hoc Reminders)
This is covered under the [Optional Integrations](integrationmain) section, but you can send an alert to the display via MQTT or the HTTP API.  Alerts are treated like 'ad-hoc' reminders as they display just like reminders and are dismissed in the same manner.  The only difference is that alerts are not stored in the configuration, and once dismissed (or if the clock reboots), the alert or reminder is simply gone... gone like a fright train or a '59 Cadillac!

But since they are handled just like regular reminders, they are shown on the display as an alternate mode and for the alternate mode cycle time.

## When Reminders Aren't Shown
During normal operation, a reminder will be shown on the display as soon as it triggers and meets its date and optional time window criteria.  However, there are a few important times when a reminder won't immediately be shown.

<b><u>Power is OFF</u></b><br>
If the system's power is set to OFF, the reminder will not be displayed <i>unless the Override Power Off option is enabled for the reminder</i>.  In the case of a reminder that does have the power off override enabled, the system wakes and returns to normal operation, showing the reminder alternating with the last primary mode before the clock was powered off... exactly as covered above.

> **💡 Power Remains ON After Dismissing the Reminder**<br>In the event a reminder uses the power off override to wake the system, the system will remain in the "ON" state after the reminder is dismissed.  If you wish to power the system back down after dismissing the reminder, you must use Button A, the web app, or MQTT/API to power the system back to OFF.
{: .important}

For reminders that do not use an override to power ON the system, the reminder is not shown while the power remains off.  However, if the reminder is still in its "active" window and the power is turned back ON, the reminder will immediately begin displaying until dismissed or the display window expires.

<b><u>A Firmware or OTA Update is Occurring</u></b><br>
When flashing firmware to the system, either through the normal [Firmware Upgrade](firmwareupdate) process or via the [Arduino OTA Update](commands#arduino-ota) process, a reminder that triggers will not immediately show.  However, once the update is complete and the system boots back into normal operating mode, the reminder will immediately be displayed, as long as it is still within its active date/time window.

<b><u>System is in Override Mode</u></b><br>
This will be covered in the upcoming [Optional Integrations](integrationmain) section, but when integrated with external systems (like Home Assistant), the system can be placed in 'Override Mode', which allows the external system full direct control of the LED matrix and display.  When in this mode, triggered reminders will not be shown.  However, like the other situations, if the clock is returned to normal operation while the reminder is still within its active window, it will immediately start to display.

In the next section, we'll cover how to dismiss or mute reminders when they trigger.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/remindercreate' | relative_url }}" class="btn btn-outline"><- Previous: Creating Reminders</a>
  <a href="{{ '/reminderaction' | relative_url }}" class="btn btn-purple">Next: Responding to Reminders  -></a>
</div>