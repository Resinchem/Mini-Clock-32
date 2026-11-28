---
layout: default
title: General Operational Issues
parent: Troubleshooting
nav_order: 3
---

# General Operational Issues
{: .no_toc }

---

<p align="center">
  <img src="images/top_troubleoperation.jpg" alt="operation banner" width="350px">
</p>

If you've verified your wiring, assigned GPIO pins and the other steps covered under the preceding [Getting Started](startingmain) and [Initial System Setup](setupmain) sections of this guide, or if a previously working system suddenly stops, check the following for additional steps.

>**❓ Have you tried unplugging it and plugging it in again?**<br>A simple reboot or restart is often a good first place to start.  If the ESP32 has become unresponsive or if the system has been left in an override state, a simple reboot may solve the issue.  Try a reboot first, and if the problem persists, then follow the other steps under this section.
{: .important}

## Cannot Access Web Application
If you've completed the [Getting Started](startingmain) steps (installing and onboarding) but cannot reach the web application, check the following:

<b><u>Blue LED on the ESP32 is illuminated</u></b>

<img src="images/onboard_blue_led.jpg" alt="esp32 blue led" width="175px">

Most ESP32 boards have two LEDs... one for power and one that is controllable via a GPIO pin. By default (and unless previously disabled), the Blue LED will be illuminated when the system connects to your WiFi.  If this LED does not light up, then the system is not on your WiFi and you will be unable to reach the web app.

<b><u>Are the LEDs on the ESP32 Flickering?</u></b>

Watch the LEDs on the ESP32 for a few moments.  If they are flickering or briefly going out and then turning on again, it is an indication that the board is stuck in a boot loop.  This is generally caused by either a bad flash or an invalid entry for the WiFi credentials.  The best bet is to try flashing the original firmware via USB cable again, as covered in the [Initial Firmware Installation](installation) section.

<b><u>Is the Onboarding HotSpot Still Broadcasting?</u></b>

Use a phone, tablet or laptop and see if the original onboarding HotSpot is still being broadcast:

<img src="images/troubleoperation_ap.jpg" alt="AP Hotspot" width="250px">

The hotspot is only shown if the system is unable to join WiFi.  If this hotspot is still broadcasting, join it and try the onboarding process again, verifying your WiFi SSID and password are correct (remember that these are <i>case-sensitive</i>).

<b><u>Check Local Network Settings</u></b>

If operating using normal WiFi mode, check your router/firewall settings to assure communications between the controller and device attempting to display the web application are not being blocked or otherwise prevented.  The system does not require any special configuration other than standard HTTP traffic.  But the system needs to both initiate and respond to HTTP requests.  Note this if using VLANs and update your rules accordingly.

>🌐 **Arduino OTA Updates**<br>The only network exception to the above is that if you are using the Arduino IDE to modify the firmware and want to flash your modified code over-the-air (without connecting via USB cable), the OTA functionality requires mDNS.  This is an Arduino IDE requirement to map virtual ports.  If you aren't planning to modify the firmware or will flash via USB, then mDNS is not required for any other function.
{: .important}

## System Appears Frozen or Non-Responsive
If the display is blank or frozen and the system does not respond to local control (e.g. the pushbuttons), the first thing to check is whether the system is in "override" mode.

As covered under the [System Override](override) section, the system can be placed in override, or manual control, mode when using MQTT or the HTTP API.  When in this special override state, normal operations (including the pushbuttons) are disabled.  If you can reach the web application via a browser, the main page will display a banner if the system is currently in override mode.

<img src="images/troubleoperation_overridebanner.jpg" alt="override banner" width="400px">

If this banner is shown, simply click the 'Disable Override' button to return the system to normal operation.  If you cannot access the web application, you can try sending an MQTT or API command to assure override mode is off.

MQTT Command Topic: `cmnd/[publish_topic]/override`<br>
Payload: `0` (or `OFF` or `FALSE`)

HTTP API Command: `http://[IP_ADDRESS]/api?override=0`

If none of the above are options, then try a simple reboot, or power-cycle, of the system.  Since the system always boots into normal operating mode, this will assure the system is not in override mode.

## Display is blank, or partially blank
If the display is blank, or part of the display shows as blank, and you've assured the system is not in override mode as covered above, then the next thing to check is your brightness level and color selections.

### <font color="tomato">Low Brightness Levels</font>

At very low brightness levels (generally less than 3), it is possible that the LEDs will not illuminate.  This somewhat varies on the LED strip and other factors, but if you attempt to set a brightness level of less than 3, the web page will show a warning to this effect:

<img src="images/troubleoperation_brightlow.jpg" alt="bright warning" width="350px">

Try increasing the brightness just a bit to see if this resolves the issue.

### <font color="tomato">Black or Dark Color Setting</font>

Check your current color settings for the various display modes.  A color of black or other very dark color (dark gray, dark blue, etc.) may simply be too dark to display, especially when combined with low brightness levels.

<img src="images/troubleoperation_blackcolor.jpg" alt="black color" width="200px">

If I have the above settings, then the display will always appear as "blank" whenever the clock or time mode is selected.  Check all your other colors as well and try lighter colors to see if the situation is resolved.

### <font color="tomato">Power is Off</font>

The display is always blank when the system is set to a 'Power OFF' state.  This is possible via the web app, MQTT, the API or via the [Auto Off/On Settings](initconfig#display-auto-offon), if enabled.  If you can access the web application, you can see whether the power is on, and toggle it on if off.

<img src="images/troubleoperation_powerbutton.jpg" alt="black color" width="200px">

If you have installed and enabled the pushbuttons, recall that Button A (power/mode)
can be tapped to awaken the system or pressed and held to turn off the power.  So you can also try tapping Button A to see if that wakes the system.

> **🧰 Auto-Off/On With Low Brightness Settings**<br>Note that if your auto-off setting sets the LEDs to a very low brightness level (but not `0`), it's possible that the system power will show "ON", but the display will still be blank.  This is the same issue as 'Low Brightness Levels' described above.  Try changing the active brightness to see if the issue is resolved.
{: .note}

## Reminder Issues
If your reminders are not triggering and showing on the display as expected, verify the reminder settings.

<img src="images/troubleoperation_remindsettings.jpg" alt="reminder settings" width="300px">

<b><u>Check Enabled Toggle</u></b><br>
Disabled reminders are saved in your reminders, but will not trigger and show on the display.  Be sure the desired reminder is enabled or you will never see it!

<b><u>Override Power Off</u></b><br>
Unless enabled, the reminder will not be shown when the system power is off.  This could cause a reminder to not show.  If you always want the reminder to show, even if the power is off, toggle this switch on.

<b><u>Repeat Rule and Active Time Window</u></b><br>
Reminders will only be shown according to their repeat rule and only within the active time window (if used).  Verify these settings (and assure you understand the repeat rules).  See the [Setup Reminders](remindercreate) section for a description of these rules and how the active time window works.

<b><u>System Override is Active</u></b><br>
Reminders will <b><u>never</u></b> be shown when the system is in override mode, regardless of any reminder settings.

## Other Operational Issues
There are various other reasons why the system may not be responding as expected.  The following are some of the most common reasons... and how to resolve them.

### <font color="tomato">Date or Time is Wrong</font>
<br>
Check your current time source under the [Time and Temperature Setup](timetemp) section.  Assure that the chosen source is what you expect.

<b><u>NTP Time Source</u></b><br>
Verify both your NTP server and time zone settings:

<img src="images/troubleoperation_ntpsettings.jpg" alt="ntp settings" width="340px">

Verify the NTP server.  If using an Internet NTP server, verify the server by using the 'Lookup...' link, which will open the official [ntpppool.org](https://www.ntppool.org/) site.  While remote, it is a possibility your particular server has been decommissioned or is experiencing issues.

Also verify you have precisely entered the correct time zone POSIX string.  An incorrect string will likely result in an incorrect time.

<b><u>MQTT Time Source</u></b><br>
If using MQTT as a time source, verify the time source topic:

<img src="images/troubleoperation_mqttsettings.jpg" alt="ntp settings" width="340px">

Assure that the time source is properly publishing the date and time (and in the correct format).  Note that if this topic is not published with a 'retained' flag, the system will boot into the default starting time (midnight on January 1, 2026) until a new time value is published.

<b><u>API or Manual Time Source</u></b><br>
For these time sources, the current time is not available at boot.  Therefore, the clock will boot with the default starting time of `2026-1-1 00:00:00`, or <b>Midnight on January 1, 2026</b>.  This will be the case anytime the system restarts and the time will require an API message with the time, or manually entering the date/time via the web app, before it will be accurate.

## Ghosting Issues (MQTT)
If the clock appears to have a mind of its own, randomly changing or booting with values other than the defaults and you have MQTT enabled (or you suspect '<i>They're heeeere...</i>), there is a good possibility that the random actions or settings are being caused by improperly retained MQTT topics.  

Remember that command topics (those that are "sent" to the MiniClock) should always be published without the retained flag (`retain = false`).  Otherwise, when the system completes the boot, it will execute any and all retained command topics.  This could cause the mode, display or other settings to be incorrect.

>**Exception for the MQTT Time Topic**<br>The one exception to the retained command rule would be for the MQTT time setting.  As long as this topic is updated every minute, then this particular topic **should** be retained (`retain=true`).  This way, the clock will have the current date and time immediately after booting.  Otherwise, the time will start with the default date/time and only update when the next time topic is published by the source.
{: .important}

Check your MQTT broker ([MQTT Explorer](https://mqtt-explorer.com/) is a good tool if you don't have one) and see if there are any retained messages under the system's publish topic.  If so, delete them and update the source system to publish these messages without the retained flag.

## Web App Slow to Respond
Recall that the entire web application, and all other functions for the MiniClock, are all running on a tiny, little ESP32.  It has to handle web requests among all the other operational processing.  Because of this, clicking a button on a web page or opening a different page may respond almost immediately at times, but may take a few seconds at other times.  

Avoid the temptation to repeatedly press the elevator button!  Just like with an elevator, repeatedly smashing a button won't make the elevator arrive any sooner!  In fact, with the ESP32, rapidly pressing a button could just send multiple web requests, or in extremely rare situations, overwhelm the ESP32 and cause a crash/reboot.  Just have a bit of patience if the web app is a bit sluggish at times.  The ESP32's little hamster is running as fast as it can (<i>but simply can't reach ludicrous speed</i>) and it will get to your request as soon as it is able.

## Still Having Issues?
If none of the above, or other troubleshooting steps do not resolve your issue, then see the [FAQ &amp; Getting Help](troublefaq) topic for additional options.


<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/troubleconfig' | relative_url }}" class="btn btn-outline"><- Previous: Configuration & Hardware Issues</a>
  <a href="{{ '/troublediscovery' | relative_url }}" class="btn btn-purple">Next: Home Assistant & MQTT Issues -></a>
</div>
