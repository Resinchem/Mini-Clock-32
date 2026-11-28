---
layout: default
title: Responding to Reminders
parent: Reminders
nav_order: 3
---

# Responding to Reminders
{: .no_toc }

---

<p align="center">
  <img src="images/top_reminderaction.png" alt="Web App Header" width="450px">
</p>

When a reminder triggers and shows on the display, odds are that at some point you'll want to acknowledge the reminder and dismiss it so it is no longer showing.  This section covers the various methods for dismissing (or muting) an active reminder.

> **👂 Muting Reminders**<br>Recall that a reminder can be configured to also sound the buzzer once or on a repeating frequency.  For those types of reminders, you can simply "mute" the reminder without dismissing it.  In this case, the reminder will continue to display but the related buzzer will not sound.  If a reminder does not use the buzzer (or it is not enabled), then the mute option will not be applicable to that reminder.
{: .note}

### Dismissing/Muting via the Web Application
Any time a reminder triggers, the main page will automatically update to show an active alert banner between the power and mode buttons.

<img src="images/reminderaction_webbannermute.jpg" alt="web banner mute" width="340px">

<i>If the reminder does not have audio alerts enabled or if the buzzer is not enabled in the hardware settings, the 'Mute Audio' button will not be shown.</i>

The banner includes the descriptive name you assigned in parentheses so you know which reminder is showing in the event the MiniClock is not visible where you are at the time.

**Mute Audio**<br>
Click to silence any future buzzers from this reminder, while leaving the reminder showing on the display.

**Dismiss**<br>
This dismisses the reminder and stops it from displaying.  The reminder will remain dismissed until its next active window (if any, based on the repeat time) or until the reminder is edited.  The banner on the main web page will automatically vanish.

> **✏️ Editing a Reminder 'Rearms' It**<br>
If you edit an alarm that was previously dismissed, it is 're-armed' when saved.  This means if the current date/time falls within the edited reminder's active window, it will immediately display again (and sound the buzzer if configured).
{: .note}

<i>Note that the Web Page banner will always stay "In-Sync" regardless of the method used to mute or dismiss the reminder.  When a reminder is dismissed (by any method) the web page banner will always automatically disappear.</i>


### Dismissing/Muting via the Local Pushbuttons
If you have installed and enabled the pushbuttons for your build, you may also use these buttons to mute or dismiss an active reminder.

<img src="images/buzzer_buttons.jpg" alt="buttons" width="300px">

**Button B:** Dismiss the reminder<br>
**Button C:** Mute the reminder

### Dismissing/Muting via MQTT/API
As will be covered in the upcoming sections on the [Optional Integrations](integrationmain), an active reminder may also be dismissed via MQTT or the HTTP API.

<u>Example MQTT Topic and Payload:</u>
- <i>Mute Topic</i>: .../rem_mute 
- <i>Dismiss Topic:</i> .../rem_dismiss
    - <i>Payload:</i> ON, 1 or TRUE

<u>Example API Call</u>
- <i>Mute:</i>  /api?rem_mute=1
- <i>Dismiss:</i>  /api?rem_dismiss=1

> **🏠 Home Assistant Discovery**<br>If you enable Home Assistant Discovery, Mute and Dismiss controls will automatically appear as ready-to-use button entities that you can add to a dashboard as a one-click way to mute or dismiss reminders right from Home Assistant!
{: .note}

### Reminder Active Window Expires
If you take no action, the reminder will automatically dismiss when its active window elapses.  For reminders that have an active time window, the reminder will auto-dismiss at the end time.  Otherwise, the reminder will auto-dismiss at midnight on the following day.


<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/reminderdisplay' | relative_url }}" class="btn btn-outline"><- Previous: How Reminders are Shown</a>
  <a href="{{ '/integrationmain' | relative_url }}" class="btn btn-purple">Next: Optional Integrations  -></a>
</div>