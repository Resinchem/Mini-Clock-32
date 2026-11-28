---
layout: default
title: Using the Buzzer
parent: General System Use
nav_order: 3
---

# Using the Buzzer
{: .no_toc }

---

<p align="center">
  <img src="images/top_buzzer.png" alt="Web App Header" width="450px">
</p>

Similar to pushbuttons, installing a buzzer is optional, but recommended.  Selection and wiring of a buzzer is covered in the [Hardware Build Guide]({{site.links.blog_guide}}).  If you do not include a buzzer, then all the information on this page will not be applicable to your version.

> **🔊 Important Note on Buzzer Length and Frequency**<br>Depending on your particular buzzer and whether you included a boost or voltage regulator, sounding the buzzer for long durations or rapidly repeating the buzzer can result in overtaxing the ESP32 GPIO pin, eventually causing damage to the board. For this reason, the maximum buzzer duration permitted in the application is 5 seconds.  In addition, if the buzzer is used for reminders, the overall duty cycle is limited to a max 50%.<br><br>See the written [Hardware Build Guide]({{site.links.blog_guide}}) for more information on buzzer selection and wiring.
{: .warning}

## Buzzer Uses
Before the buzzer can be used for any features, it must be enabled and properly configured under the [Hardware Configuration](initconfig#buzzer).

<img src="images/buzzer_hwconfig.jpg" alt="buzzer hardware" width="250px">

Note the default duration.  This is the "saved default" buzzer duration.  However, most features allow you to include an "active" duration.  If an active duration isn't specified, then this default duration is used.

---

### Countdown Timer
The buzzer can be enabled to sound at the end of a countdown period. The buzzer sounds automatically when the timer hits "00:00".  Like many settings, there is both a 'default' and an 'active' setting for this feature.

<u><b>Default Setting</b></u><br><br>
<img src="images/buzzer_countdefaults.jpg" alt="buzzer hardware" width="320px">

This is found under the [System Startup Settings](startsettings) and sets the 'default' actions for the countdown timer.  This is used unless overridden by an 'active' setting.

<u><b>Active Setting</b></u>

<img src="images/buzzer_countactive.jpg" alt="buzzer hardware" width="320px">

When the countdown timer is the active mode, then the main page of the web application will show the active settings.  This includes active settings for both whether the buzzer sounds at the end of the countdown, and if so, for how long.  This overrides the default settings.

---

### Reminders

The complete setup and use of [Reminders](remindermain) is covered in its own section, but for the purpose of the buzzer, just know for now that you can enable the buzzer to sound when the reminder triggers and is shown on the display.

<img src="images/buzzer_reminders.jpg" alt="buzzer hardware" width="280px">

Here you can specify if you want the buzzer to sound, and for how long, by entering a non-zero duration of 1-5 seconds.  Enter '0' to disable the buzzer notification.  But in addition to a duration, you can also set a repeat frequency.  The buzzer will then repeat for the duration at every repeat frequency.  For example, in the above screen capture, the buzzer will sound for 3 seconds immediately when the reminder triggers.  In addition, the buzzer will repeat the sound for 3 seconds every two and a half minutes until dismissed or muted.

<b><u>Muting the Active Reminder Buzzer</u></b><br>
When a reminder triggers, the main web page displays a reminder banner with a couple of options.

<img src="images/buzzer_webmute.jpg" alt="buzzer hardware" width="280px">

In addition to the button to dismiss the reminder, if the reminder has a buzzer duration defined (non-zero) <b><i>and</i></b> the buzzer is enabled in the hardware settings, a "Mute Audio" button will also be shown.  You can mute all future buzzer notifications while leaving the reminder showing on the display.  Of course dismissing the reminder will also stop the buzzer.

Or if you have installed and enabled [Pushbuttons](pushbuttons), then the pushbuttons on the display can also be used to mute or dismiss the reminder.

<img src="images/buzzer_buttons.jpg" alt="buzzer hardware" width="280px">

---

### Manually Sounding the Buzzer
In addition to sounding the buzzer automatically based on an event (timer ends, reminder activates, etc.), you can also manually sound the buzzer at any time.

<b><u>Via the Web Application</u></b><br>
In the web application, when the countdown mode is active, the settings include a 'Test' button.

<img src="images/buzzer_testweb.jpg" alt="buzzer hardware" width="320px">

Clicking the 'Test' button will sound the buzzer for whatever current duration is presently shown in the duration field - handy for checking your wiring, or letting someone know their answer wasn't on the board!

<b><u>Via External Applications</u></b><br>
If you have enabled MQTT or implemented Home Assistant Discovery, an external application can also sound the buzzer for a specified length.  This means that you can create automations that trigger the buzzer based on just about any event.  Someone leaves the garage door open... sound a buzzer.  Steve missed his curfew... sound a buzzer.  There are many possibilities. The buzzer can also be sounded via the HTTP API, which doesn't require an MQTT broker.

See the [Integration](integrationmain) section for more information, including the commands or topics used to sound the buzzer.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/pushbuttons' | relative_url }}" class="btn btn-outline"><- Previous: Using the Pushbuttons</a>
  <a href="{{ '/commands' | relative_url }}" class="btn btn-purple">Next: Controller Commands -></a>
</div>

