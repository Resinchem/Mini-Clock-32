---
layout: default
title: Time and Temperature Setup
parent: Initial System Setup
nav_order: 3
---

# Time and Temperature Setup
{: .no_toc }

---

<p align="center">
  <img src="images/top_timetemp.png" alt="Web App Header" width="420px">
</p>

Before the system can show the current time and temperatures, you must configure sources for these items.  You can also set some default display option for the time and temperature. To access the Time and Temperature settings from the main page of the web application, under the configuration block.

<p align="center">
  <img src="images/mainpage_config_time.jpg" alt="mainpage" width="250px">
</p>

While the ESP32 has a real-time clock (RTC), it doesn't natively have a way to obtain the current date or time when it first boots.  By default, the system defaults to midnight on January 1, 1970 and then tracks the elapsed time since this start date.  The internal clock is actually pretty accurate, but can experience "drift" over time if not occasionally resynced to the actual time on occasion.  I've found an average drift of 2-5 seconds per 24-hours for non-synched options, but this can vary based on system usage and whether you are traveling in a TARDIS.

<p align="center">
  <img src="images/timetemp_elapsed.jpg" alt="Web App Header" width="200px">
</p>

The firmware slightly alters the default RTC to start with a "cold date" of midnight on January 1, 2026.  This means that every time the clock reboots, the initial time will be midnight and the date will be January 1.  You have to manually set the date and time.  But not to fear!  The system offers multiple "time sources" that can be used to sync your clock to the current local date and time.

But in addition to specifying a time source, you can also select different sources for the indoor and outdoor temperature.  This page also sets how the time and temperatures are shown on the display.

<p align="center">
  <img src="images/timetemp_pagetop.jpg" alt="Web App Header" width="400px">
</p>

The top of the page, like most pages, show the current version and provide a navigation button back to the main page.  A few reminders are also shown here and a couple are worth repeating here.

- Unlike the Hardware Settings page, many of these settings have corresponding "Active" values (see the discussion of Active vs. Default values on the [Web App Overview](webapp) page).  The values on this page are the SAVED configuration values that are applied at system boot and <i>not</i> the current active settings of the system.

- The time and temperature sections each have their own "Save &amp; Reboot" buttons.  This means that the time settings may be changed and saved separately or you can use the 'Save All' button at the bottom of the page to save both Time and Temperature changes in one process.

- Other settings, such as specifying colors for the various display components, are configured under the [System Settings](startsettings).

- MQTT will be unavailable as a source for time or temperature until MQTT has been enabled and configured under [Integrations](integrationmain).

As before, I'll break down each section of the page.

## Time Setup &amp; Default Options
<p align="center">
<img src="images/timetemp_clockphoto.jpg" alt="clock image" width="200px">
</p>

These settings are used to configure the date and time for the system.

### Time &amp; Date Display Options
<img src="images/timetemp_timedisplay.jpg" alt="Time Display" width="320">

Setting | Purpose or Meaning
-----| -----
Time Format|Opt to show the time in 12-hour or 24-hour (military) time.  When using 24-hour time, 3:30 pm would be shown as 15:30.
AM/PM Indicator|When in 12-hour mode, you can opt to show a small indictor for PM times.  This is shown as a blue dot in the above image, but you can change it to whatever color you desire under the [System Settings](startsettings).  This option will be disabled when 24-hour time is selected.
Date Format| The date may be shown in MM-DD or DD-MM format.  For example, January 15 can be displayed as 01-15 or as 15-01.

### Time Source and Syncing Options
<img src="images/timetemp_timesources.jpg" alt="Time Display" width="320">

Four different options are available to serve as the time source for the clock.  The various settings shown will vary based on the selected option and I'll cover those shortly.  But first, let's cover the different sources, how they work and the pros or cons of each.  More details about each type are included under each option's settings details.

Time Source | Summary
------|-------
Manual | Date and time is always set to midnight, January 1, 2026 upon startup or boot.  Date/Time must be manually set after each boot.
NTP | Date and time are received from an external Network-Time-Protocol (NTP) service.  The date/time are set automatically at boot and you can opt to resync the time at regular intervals.  Server can be on local network or an Internet-based service.
MQTT | Date and Time are set at boot time as long as there is a current retained topic resident on the broker.  Can be used just at boot or to also occasionally resynced the time.  Requires an MQTT broker and that MQTT be enabled under [Integrations](integrationmain).
API | Similar to MQTT, the API can be used to provide the current date/time.  However, this waits for a "push" from the source, so the starting time at boot will fall back to the initial manual time until an external API command is received.

NTP is the recommended source for the most accurate time without manual intervention.  Not only will the time always stay in sync, the time will automatically adjust for things like Daylight Savings Time if it is observed in your time zone.  It also cleanly handles things like leap years.

If you don't have a local NTP server and do not want your system to occasionally connect to the Internet, then MQTT is the next best source.  However, this requires that you have a local MQTT broker and a source (like Home Assistant) that can publish the current time as a retained topic once per minute when the time changes.

But more details for each source will be provide as we look at the different options and settings.

<b><u>Manual Time Source</u></b> (local) <br><br>
<img src="images/timetemp_sourcemanual.jpg" alt="Manual Source" width="320">

Setting | Purpose / Notes
-------|-------
Set Date &amp; Time |To use Manual Time, you simply enter the current date/time for the system in an 'mm/dd/yyyy hh:mm am/pm' format.  Alternative, use the small calendar icon to display a calendar and time picker where you can just click the date and time values.
Apply Now Button|Click this to immediately send the entered date/time to the clock without requiring a reboot.  The clock is updated as soon as the button is clicked.

<i>Note: The 'Apply Now' button is actually the only way to send the current date/time to the clock from the web application.  In this case, the Save &amp; Reboot button will not "save" the current time, since it is lost upon reboot anyway.</i>

> **🕑 Manual Time is the Default!**<br>For new installs, manual time is the default source.  This means that the first time you boot your new system (and each time thereafter until the source is changed), the clock will boot with the default starting date and time of 12:00 am on January 1, 2026.
{: .important}

<b><u>NTP Time Source</u></b> (Internet may be needed) <br><br>
<img src="images/timetemp_sourcentp.jpg" alt="NTP Source" width="320">

Setting | Purpose / Notes
-------|-------
NTP Server URL|The path to the NTP server.  This should omit any leading 'http://' or 'https://', but can point at a local server on your network if you have one.  If you need an external free NTP server, the "Lookup..." link will open up the official ntppool.org web site where you can locate an NTP server for your geographic region.
Time Zone|When you call the NTP server, it needs to know your time zone to properly return the current time.  This time zone is passed in a "POSIX" format.  The "Lookup..." link for this field will open a Github repo that lists the POSIX time zone strings, including any Daylight Savings time info, for most countries, areas, and major cities around the world.  Just find yours and copy/paste it into this field.
Auto-Resync|The time will be retrieved and set at boot time, but if Auto-Sync is enabled, the clock's time will occasionally be 'resynced' to the NTP server, eliminating any local drift.  If disabled, NTP will only be used to set the clock at boot time.
Resync Interval|If auto-sync is enabled, this indicates how often (in minutes) the time will be resynced to the NTP server.  Note that most servers limit these requests to once every 15 minutes.  See the discussion below.

When NTP is used as the time source, the system will connect to this server to get the current date and time whenever the system boots.  This means the clock always starts with the correct time.  But as mentioned above, despite the ESP32's RTC internal accuracy, a small drift is likely over longer time periods.  Therefore, you can ask the system to occasionally resync the current time.  You would only need to do this once or twice a day to keep perfect time on your system.  Personally, I sync my clocks twice a day (every 1220 minutes).  While you can go as low as every 15 minutes, this really isn't necessary and would only create unnecessary network traffic.  Note that to use an external NTP server, the system will need Internet Access.

<b><u>MQTT Time Source</u></b> (local)<br><br>
<img src="images/timetemp_sourcemqtt.jpg" alt="NTP Source" width="320">

Setting | Purpose / Notes
-------|-------
MQTT Time Topic|The full topic where the current time is published (and updated)
MQTT Time Use|Indicates whether MQTT is only used for setting the initial time at boot or whether the time is updated each time a new topic is published.  See the discussion below.

>**🔔 Prerequisites for MQTT Time Source**<br>Before you can select MQTT as a time source, you must meet a few requirements, otherwise the option will be disabled:
- You must have an MQTT broker installed and running.
- You must have a time source that can reliably publish a retained message of the current date/time each minute.
- You must have previously enabled the MQTT integration for the MiniClock, under the [Integrations](integrationmain) section of the app.
- Be sure your MQTT source is publishing the date and time to the correct time topic and that the payload is in the proper format.
{: .important}

To use MQTT as a time source, you obviously need a local MQTT broker (cloud-based brokers won't work well due to lag time).  If you are using Home Assistant, then you can use the [MQTT add-on/app](https://www.home-assistant.io/integrations/mqtt/#setting-up-a-broker) as your broker.  Then you will need a 'time-keeping' system that can publish a retained message of the current date/time to MQTT. Again, if you are a Home Assistant user, a simply automation based on the time sensor can be used.  See the <i>examples</i> folder in the Github repository for an example automation.

The time payload format must be 'YYYY-MM-DD hh:mm:ss' or it will be rejected and the time will default to midnight on January 1, 2026.

Similar to NTP, you can set the time sync to occur only at at boot time or to update each time a new MQTT message is received.  However, under the hood, the 'Live Update option is different from the NTP resync:

- When Boot Only is selected, the time is synced from the last retained MQTT time topic message.  Once synced, then the internal RTC is used for all time updates and additional MQTT topic updates are ignored.  Note the discussion on the small drift of the RTC noted above.  Also note that since the MQTT topic is only updated once per minute, depending on the exact second that your system boots and grabs the time, it could theoretically be "off" from the real time by up to 59 seconds.

- When 'Live Updates' is selected, the time is set via MQTT during the boot as described above.  However, the internal RTC <b><i>is resynced </i></b> whenever a new MQTT time message is received.  This is similar to how NTP updates are handled.  

<b><u>API Time Source</u></b> (local)<br><br>
<img src="images/timetemp_sourceapi.jpg" alt="NTP Source" width="350">

There are no additional options when selecting this source.  The API works in a similar manner to MQTT, but there is no broker or retained message to initially set the time so the clock will always boot with the default starting time of midnight, January 1, 2026 and the internal RTC clock is used.  The RTC clock will be synced to the received date/time when an API time set command is received.

If using a third-party system (like Home Assistant), you can create an automation trigger to determine when the clock reboots (if you also have MQTT, you could look at the availability state or a change to the last boot time) and to send an API set time command.  This way the clock will be set to the correct time shortly after the boot completes.

<b><u>Saving Time Changes</u></b>

You must use a 'Save' button to commit any changes to your time settings.  Saving the settings will write your values to the configuration file and reboot the system, loading your new values as the system defaults.

<img src="images/timetemp_savetime.jpg" alt="NTP Source" width="325">

Button | Purpose
------|-----
Reset Time Options | Resets all the time fields to the last saved configuration values.  Does not impact any temperature fields (covered in the following section).
Save Time Options | Only saves the time settings fields.  Any changes to the fields under the temperature setting will be discarded upon reboot.
Reset ALL/Save ALL| If you are making changes to both the time and temperature settings, instead of saving each section individually (and losing any changes to the other), the bottom of the page has 'All' buttons.  When used, these will apply to BOTH the Time and Temperature settings.

## Time Setup &amp; Default Options
These settings control both the source and display of temperatures on the display.

### Temperature Display Options
<img src="images/timetemp_tempdisplay.jpg" alt="NTP Source" width="350">

Setting | Purpose
-------|------
Units|Controls whether temperature is shown in Fahrenheit or Celcius (see conversion notes below)
Display|When the system is in temperature mode, controls whether a single temperature or dual-temperatures are shown.  See below.

<b><u>Display Options and Limitations</u></b>

<img src="images/timetemp_tempdisplay_pic.jpg" alt="NTP Source" width="200">

When setting the display to show temperature, you can opt to only show the outdoor temperature, only the indoor temperature or both in Dual mode.  However, there are some limitations to the temperature ranges that that can be show, depending up on the display mode chosen.

<u>Single Mode Temperatures</u><br>
When displaying a single temperature (indoor or outdoor), the valid temperatures that can be shown range from -99° to 999°.  If the temperature is below -99, then the display simply shows -99.  Similary, temperatures above 999 are shown as 999, which usually only happens if you cross the streams!  Single temperature mode also includes the current units (F or C).

<u>Dual Temperatures</u><br>
When in dual temperature mode, each temperature is limited to two digits (one if the temperature is also negative).  Therefore this limits the temperature range when in dual-mode to -9 to 99. Like single mode, if a temperature is out of range, it will be listed as either -9 or 99.  You can always use the pushbuttons, web app, MQTT/API etc. to quickly switch from dual back to a single mode temperature to see the actual value when this occurs, and then switch back to dual mode.

>**🎏 Note on Colors**<br>
This is covered under the General Use section of this guide, but recall that you have complete control over the colors used for the different display modes and this includes indoor and outdoor temperatures.  If you plan on using the dual-temp mode, it is recommended that you set the indoor temperature and outdoor temperature to different colors so they are easier to distinguish from each other, as shown in the above image.
{: .note}

<b><u>Displaying Other Temperatures</u></b><br>
While the intent is that the temperatures are meant for showing indoor and/or outdoor temperatures, if you use MQTT or the API for the temperature source, you aren't limited to just those options!  Want to monitor the temperature of an outdoor smoker?  Or maybe a deep freeze in the garage?  As long as you have an external system (or a system it is integrated with, like Home Assistant), you can send that temperature as either the indoor or outdoor temperature and show it on the display.

<img src="images/timetemp_alttempsource.jpg" alt="NTP Source" width="150"><br>
<i>Example of showing temperature of an outdoor smoker</i>

### Temperature Sources
Much like time, you can selected different sources for your indoor and outdoor temperature.

<img src="images/timetemp_tempsource.jpg" alt="NTP Source" width="350"><br>

The first three selections for both the indoor and outdoor sources are indentical and function in the same manner.

Source | Meaning
----|-----
None/Disable | Don't use the temperature.  The temperature will always be shown at 0&deg;
MQTT | Get the temperature via MQTT.  It will be updated any time a new MQTT message is received.  Does not perform any unit conversion and just displays the raw value received from MQTT.
API | Get the temperature via the HTTP API.  The temperature will start at 0&deg; upon boot and will update each time a valid API temperature value is sent. Does not perform any unit conversion and just displays the raw value received from MQTT.

<b><u>Open Weather Map</u></b><i> (outdoor temperature only</i>)

If you lack any other source, you can use the a free* OWM online service and your location's latitude and longitude to get the current conditions in your precise area.  Note that use of this service does require that your system has Internet access.  

<b>Registration is required to use OWM and to obtain an API key.</b>  You can create an account on the official [Open Weather Map](https://openweathermap.org/) site

> **⚠️ Important: API Limits and Billing**<br>The system uses the **One Call 3.0 API**. While this is free for up to **1,000 calls per day**, Open Weather Map requires a credit card on file for this tier. If you exceed 1,000 calls in a single day, charges will be incurred. 
{: .important }

To ensure you stay well within the free limit, the system enforces a **minimum refresh interval of 10 minutes** (maximum 144 calls/day - well below the 1,000 call limit, even if you have three for four clocks sharing the same key).

#### OWM API Key

> 🔍 Generating an API key is a bit of a "quest" that involves signing up for an account and waiting for the key to activate (which can take a few hours). Don't blame the clock if the key doesn't work instantly—OpenWeatherMap's servers need a little time to realize you’ve joined the party.
{: .note}

Once you have an API key, you can select OWM as a source. When selected, number of other fields are shown.

<img src="images/timetemp_tempsourceowm.jpg" alt="NTP Source" width="350"><br>

Setting | Purpose
-----|------
OWM API Key | Simply paste your API key from the OWM web site into this field.
OWM Latitude | Enter the Latitude for your location.  If you don't know it, just click on your location in a mapping service, like Google Maps, and it will show you both latitude and longitude for that location.
OWM Longitude | Enter the Longitude for your location.  Use Google Maps if unknown.
Update Interval| How often to poll OWM and get the current temperature.  Minimum refresh interval is 10 minutes to assure you remain well below the free API limits.

> **⚠️ Important: Negative Coordinates**<br>Depending on your location, your latitude or longitude may be a negative number. You **must** include the negative sign (`-`) in the field or the system will pull weather for the wrong hemisphere.
{: .important }

<b><u>AHT20 Sensor</u></b><i> (indoor temperature only)</i><br><br>
If you opted to include an AHT20 temperature and humidity sensor as covered in the [Hardware Build Guide]({{site.links.blog_guide}}), you can set this as your source for the indoor temperature.

>**🌡️ AHT20 Sensor Must Be Enabled**<br>You must have previously enabled the Onboard Temperature sensor in the Hardware settings before you can select it as a temperature source!
{: .warning}

When the AHT20 sensor is selected as the source, additional fields are shown.

<img src="images/timetemp_tempsourceaht20.jpg" alt="aht20source" width="350px">

Setting | Purpose
-------|-------
Update Interval | When the AHT20 is the source, the initial temperature is obtained upon boot. After that, the sensor is read and the temperature is updated based on the interval specified here.  Valid range is 1 - 60 minutes.
Temperature Correction | Value to add/subtract from the raw sensor reading to get the final displayed temperature.  See discussion below.

<b><u>Correcting the Raw Temperature Reading</u></b><br>
The AHT20 sensor is very sensitive.  It can easily be influenced by nearby electrical components that generate heat (or even by its own chip).  To compensate for this, the system allows you to apply a correction of -5&deg; to +5&deg; (in tenths of a degree).  This is applied to the raw sensor reading before the temperature is saved.  It does not account for units or unit conversion.

To assist with fine tuning the temperature a "Test Sensor" button is available.  Instead of making an adjustment, rebooting, checking the temperature and repeating in an endless loop until the temperature is correct, you can simply enter a correction value and click the Test button.  The system will take a current temperature reading, apply the entered correction and immediately show the results next to the Test button.

<img src="images/timetemp_testsensor.jpg" alt="aht20source" width="320px">

By entering different values in the correction field and clicking the "Test Sensor" button, you can rapidly iterate without a reboot to fine tune the temperature until it matches the expected room temperature.

<b><u>Saving Temperature Changes</u></b>

You must use a 'Save' button to commit any changes to your temperature settings.  Saving the settings will write your values to the configuration file and reboot the system, loading your new values as the system defaults.

<img src="images/timetemp_savetemp.jpg" alt="NTP Source" width="325">

Button | Purpose
------|-----
Reset Temp Options | Resets all the temperature fields to the last saved configuration values.  Does not impact any time fields (covered in the previous sections).
Save Temp Options | Only saves the temperature settings fields.  Any changes to the fields under the time setting will be discarded upon reboot.
Reset ALL/Save ALL| If you are making changes to both the time and temperature settings, instead of saving each section individually (and losing any changes to the other), use the 'All' buttons.  When used, these will apply to BOTH the Time and Temperature settings.

### Notes on Temperature Conversions
It is important to understand how the system deals with temperature units, when it handles conversion (&deg;F &rarr; &deg;C and &deg;C &rarr; &deg;F) and when it doesn't.  This depends on whether dealing with "default" settings (those saved in the configuration file) and the "active" settings that can be changed on-the-fly, along with the source of the temperature itself.

Source or Action | Conversion
----------|--------
Open Weather Map | Open Weather Map reports temperature in degrees Kelvin (yep.. that's right!).  So when a temperature is received, the firmware automatically converts the temperature to &deg;F or &deg;C based on your current setting.
AHT20 Sensor | When requesting the temperature from the sensor, it can be requested in the desired units (the conversion is handled on the AHT20), so the request is simply sent in the currently desire units.  Once received, any specified correction is immediately applied to get the new current temperature.
MQTT | No conversion is applied.  The system expects the MQTT value to be published by the source in the desired units.
API | No conversion is applied.  The system expects the API value to be published by the source in the desired units.
When you actively switch between &deg;F and &deg;C|This can be done on the main web page or via MQTT/API.  When you apply the switch, the sources are <b>not</b> refreshed.  Instead the current temperature is simply converted.  On the next regular update cycle, the temperature will be set to the proper units using one of the above methods. 

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/initconfig' | relative_url }}" class="btn btn-outline"><- Previous: Hardware Configuration</a>
  <a href="{{ '/startsettings' | relative_url }}" class="btn btn-purple">Next: Other Startup Settings -></a>
</div>