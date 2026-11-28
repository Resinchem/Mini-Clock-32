---
layout: default
title: Using the Pushbuttons
parent: General System Use
nav_order: 2
---

# Using the Local Pushbuttons
{: .no_toc }

---

<p align="center">
  <img src="images/top_pushbuttons.png" alt="Web App Header" width="400px">
</p>

As covered in the [Hardware Build Guide]({{site.links.blog_guide}}), installation of the pushbuttons is technically optional.  However, it is recommended that you include them if possible as it gives you basic controls for power, mode, reminder dismissal and more without the need to open up the app or a dashboard to perform a simple operation.

Up to three buttons can be added.  The buttons can be any color, but for the purposes of this guide, the buttons will be referred to as "Button A", "Button B" and "Button C" as shown here:

<p align="center">
  <img src="images/buttons_buttonpic.jpg" alt="button pic" width="300px">
</p>

These buttons may have different functions based on the current display mode.  If a function is left blank or contains "N/A" then the button has no function for that particular state or mode and will do nothing if pressed.

> **⚠️ Buttons Must Be Enabled!**<br>Before the buttons can be used, they <i>must</i> be enabled and configured in the [Hardware Configuration](initconfig#push-buttons).  Any buttons not enabled and configured will be ignored and no action will occur.
{: .important}

## Button A
<br>
Button A is the "Mode and Power" button.  It has the same functions regardless of the display's current mode.  However, it does function slightly differently depending upon whether the power is "ON" or "OFF".

Power State | Short Press/Tap | Long Press (press and hold)
:-------:|-------|-----
ON | Advances the display to the next mode|Powers the system "OFF"
OFF | Wakes the system | N/A

The "A" button can be tapped to wake the system when it is powered off, or pressed and held (~ 1 sec.) until the display turns off to power down the system. Otherwise, when the system is on, the "A" button will advance the display to the next mode in the following order:

Clock &rarr; Date &rarr; Temperature &rarr; Timer &rarr; Scoreboard &rarr; Text &rarr; Dual Time/Date &rarr; Dual Time/Temp

When the state is in the last mode, tapping again will wrap the mode back around to Clock mode.

>**⚠️ Special Note When a Countdown is Running**<br>If the current mode is 'Countdown' and the timer is actively running, changing to a different mode will <i>automatically pause the timer</i>.  Return to the timer and restart to resume from the paused time.
{: .important}

## Button B and Button C
<br>
These buttons have different functions based on the current display mode.  All functions are "taps" (short presses).  Unlike Button A, these buttons do not have any 'long press' functionality.

<table>
  <colgroup>
    <col style="width: 10%;">
    <col style="width: 45%;">
    <col style="width: 45%;">
  </colgroup>
  <thead>
    <tr>
      <th style="text-align: left;">Mode</th>
      <th style="color: yellow; text-align: left;">Button B</th>
      <th style="color: red; text-align: left;">Button C</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Clock</td>
      <td>Increase Display brightness by 10</td>
      <td>Decrease Display brightness by 10</td>
    </tr><tr>
      <td>Date</td>
      <td>Toggle the date display between MM-DD and DD-MM</td>
      <td>N/A</td>
    </tr><tr>
      <td>Temperature</td>
      <td>Switches between: Outdoor Temp &rarr; Indoor Temp &rarr; Dual-Temp</td>
      <td>Switches between &deg;F and &deg;C</td>
    </tr><tr>
      <td>Timer</td>
      <td>Starts/Stops timer</td>
      <td>Resets timer to starting value</td>
    </tr><tr>
      <td>Scoreboard</td>
      <td>Increases the left score by 1</td>
      <td>Increases the right score by 1</td>
    </tr><tr>
      <td>Text</td>
      <td>N/A</td>
      <td>N/A</td>
    </tr><tr>
      <td>Dual-Modes</td>
      <td>N/A</td>
      <td>N/A</td>
    </tr><tr>
      <td>Active Reminder</td>
      <td>Dismisses the reminder</td>
      <td>Silences the buzzer if reminder uses the buzzer. Ignored otherwise.</td>
    </tr>
  </tbody>
</table>

<b><u>Additional Notes</u></b><br>
- Clock Mode: Brightness will not go below "3" or above "255".  When the brightness is within 9 of the maximum (255) or minimum (3), additional button presses in that direction have no effect.

- Scoreboard: If the default system setting is to <i>decrease</i> the scores, then each button press will decrease the scores by 1 instead of increasing.  Scores can never be increased or decreased beyond the score range of 0 - 99.  A button press that attempts to do so will simply be ignored.

- Active Reminder: While techinically not a standard display mode, when a scheduled reminder triggers, the display alternates the reminder text with the standard mode.  When in this state, buttons B & C will apply to the reminder and not the standard mode.  See the [Reminders](remindermain) section for more details on setting and dismissing reminders.

## Button B + Button C

For a couple of modes, there is an additional third function that can be used by pressing Button B + Button C at the same time.  For modes other than those specifically listed below, pressing B + C has no effect.

<table>
  <colgroup>
    <col style="width: 10%;">
    <col style="width: 90%;">
  </colgroup>
  <thead>
    <tr>
      <th style="text-align: left;">Mode</th>
      <th style="color: orange; text-align: left;">Button B + Button C</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td>Timer</td>
      <td>Clears time and sets to 00:00.  Does not change any active settings, so using just the reset button (Button C) will still reset the time back to the original starting value.</td>
    </tr><tr>
      <td>Scoreboard</td>
      <td>Clears both scores by setting to  0. If the option to <i>decrease</i> scores is enabled under the <a href="startsettings#scoreboard-defaults">System Startup Settings</a>, then resetting will set the scores to the default starting values.</td>
    </tr>
  </tbody>
</table>

> **🤬 Simultaneous Presses Can be Tricky!**<br>Think of this like turning two launch keys in a missile silo—timing is everything. Because the ESP32 monitors the buttons thousands of times a second, if one finger lands slightly earler than the other, only that single button will be processed. It takes a little practice (and a steady hand) to nail the combo. If all else fails, you can always fall back to the web app, MQTT, or the API — no launch codes required!
{: .note}

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/modes' | relative_url }}" class="btn btn-outline"><- Previous: Modes &amp; Active Settings</a>
  <a href="{{ '/buzzer' | relative_url }}" class="btn btn-purple">Next: Using the Buzzer -></a>
</div>