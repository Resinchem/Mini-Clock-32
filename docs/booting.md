---
layout: default
title: The Boot Process
parent: Getting Started
nav_order: 3
has_toc: false
---

# The Boot Process
{: .no_toc }

---

<p align="center">
  <img src="images/top_boot.png" alt="The Boot Process Header" width="300px">
</p>

A lot is going on in the background when a controller first boots up... connecting to WiFi, configuring the hardware, starting up the web server and API routines and connecting to an MQTT broker (if enabled).  The system can provide some basic visual indicators of this boot process and can help you determine where a problem may exist if the controller isn't functioning as intended.

>⚠️**Enable Indicators During Setup**<br>It is highly recommended that you leave the boot indicators enabled at least during initial system configuration and setup and until you are sure all hardware and any optional integrations are working properly.  If your system has an issue during the setup/boot process and these indicators are disabled, it may be difficult to determine where and why the failure is occurring.
{: .important}

## Visual Boot Indicators: ON

When you power on the controller, the following steps occur:
* The system looks for a configuration file in its own storage (SPIFFS) partition. If not found, it enters 'Onboarding mode' and starts the WiFi Hotspot.  Setup halts at this point.  Depending on GPIO pin used, the display may show "WIFI".
* When a configuration file is found, it is opened and the default system settings are loaded.
* The system attempts to connect to your WiFi.  If it fails, the system enters onboarding mode and setup halts.
* Once Wifi is connected, the system will attempt to connect to the MQTT broker (if MQTT is enabled)
* Hardware and sensor(s) are configured and initialized.
* OTA Mode is enabled.
* When boot is complete, the system enters normal running mode.
<br><br>

_Note_:  You can disable some of these boot indicators via the web app if you don't want to see them.  The process described below assumes these indicators are enabled.
![Boot Options](images/boot_app_options.jpg)

### WiFi Connection

Most ESP32 boards have a power LED that will illuminate as soon as power is received.

![power led](images/onboard_power_led.jpg)

But most boards also have a second onboard LED (usually blue) that can be controlled via a GPIO pin (GPIO2).  If your board has one (and the option is enabled), this second LED lights up to let you know the controller is officially talking to your network and not just glowing in the dark!

![wifi led](images/onboard_blue_led.jpg)

This option can be disabled if your board does not have a second LED.  Or if your board uses a different GPIO pin for the onboard LED, you can also change that via the system's hardware settings.

In addition, the display will illuminate a series of blue dots as a progress bar during the WiFi connection process.

![wifi dots](images/boot_wifi_bluedots.jpg)

The system will make up to 30 attempts over approximately a 15-second period to connect to your WiFi.  A new blue dot appears for each attempt. Normally the system will connect in fewer than ten attempts.  

<i><u>If WiFi Connection Fails</u></i>

But if the system cannot connect to your WiFi (e.g. password or SSID changed), then the system will display "WIFI", start broadcasting the local hotspot for onboarding again and halt further setup.

![wifi text](images/boot_wifi_join.jpg)

<i><u>If WiFi Connection Succeeds</u></i>

If the system connects to your WiFi, it will briefly show the last octet of its IP address.

![ip address](images/boot_ip_address.jpg)<br>
(<i>Example for an IP address of 192.168.1<b>.206</b>)</i>

This can be helpful if you did not assign a static or reserved IP address for you system and your router assigns a new IP address.  If you find the system boots normally but you can no longer access the web app, watch for this IP address and assure this is the URL you are using to reach the web interface.

### MQTT Connection
This will only apply if you've previously enabled MQTT in the app.  If MQTT is not enabled, then this step is simply skipped and nothing is shown on the display.  Otherwise, the display shows progress dots (just like WiFi) as it attempts to establish a connection to the broker.  But this time, the progress dots are shown in a magenta color.

![mqtt dots](images/boot_mqtt_dots.jpg)

Note that the MQTT connection is normally is very fast and, in most cases, only a single magenta dot will illuminate.  In fact, it may happen so fast that you miss the dot!

<i><u>If MQTT Connection Fails</u></i>

The system will make up to 10 attempts to connect to your MQTT broker.  However, if it fails, the following is briefly shown on the display in yellow:

![mqtt fail](images/boot_mqtt_msg.jpg)

Unlike the WiFi connection, if MQTT fails it does not halt the boot process.  Instead, after approximately one second, the MQTT message will vanish and the boot continues.  MQTT will just be disabled.  If this happens after MQTT was previously working, assure the specified broker settings, including the MQTT user and password are correct.

### Hardware Configuration
After WiFi and MQTT, the system then initializes the hardware and attempts to retrieve any starting external data (if enabled).  There are four distinct steps and each is represented by a single dot on the display.  

![hardware dots](images/boot_hardware_dots.jpg)

Each dot will show one of three different colors or will remain unlit if that particular option is skipped or disabled:

Dot Color|Meaning
----|----
<i>Green Dot</i>|Passed
<i>Yellow Dot</i>|Pending (normally this is for MQTT/API sources, meaning the option is enabled but initial data has not yet been received)
<i>Red Dot</i>|The connection or initialization failed.
<i>Blank Dot</i>|Skipped or not enabled

And here is what each dot represents, starting with "Dot 1" or the left-most LED:

Dot Position|Boot Step
:---:|---
1|<b>Push Buttons and Buzzer</b><br>If any of the push buttons or the buzzer options are enabled, then they are initialized here.  If none of these are enabled, the process is skipped and the LED will remain blank.
2|<b>Indoor Temperature</b><br>If the optional internal temperature sensor is enabled, then this step initializes the sensor and attempts to obtain an initial reading.  If the internal temperature source is MQTT or API, then this will show a pending (yellow) status.  If no source is defined, then this is skipped and the LED remains off.
3|<b>Outdoor Temperature</b><br>If the external Open Weather Map is enabled as the source, then a connection is established and the system attempt to obtain the current temperature.  If the outdoor source is set to MQTT or the API, then the status will always show as "pending".  If no outdoor source is specified, the LED remains blank.
4|<b>Initial Time Syncronization</b><br>If you've selected an NTP server as your time source, then this step will attempt to establish a connection to the NTP server and get the starting time.  If the time source is set to MQTT or the API, then this will always show a "pending" status at boot.

The four steps generally happen quickly (less than 1 second).  If all checks passed (or are pending), then the display immediately clears for the final step.  However, if any of the four steps <b>fail</b> with a red LED, the display will remain in that state for slightly longer to allow you to note which LED shows a failed step.

Once the boot process completes, the display is cleared and it enters normal operating mode after a few seconds, showing whatever mode you have set for the default display (e.g. time, date, temperature, etc.).

## Visual Boot Indicators: OFF

When the option to show the boot process is disabled (<i>not recommended</i>), then the normal boot process runs as described above, but the display remains blank.  There are only a few exceptions where the display will show information when the LED Boot Display is disabled.

<b><u>Failed to Connect to Wifi</u></b><br>
If the system is unable to connect to WiFi, then "WIFI" message will be shown on the display.  Since the boot process halts and the hotspot AP is started, the system halts and waits for the controller to be onboarded again.  If you see this message, follow the [Onboarding](onboarding) steps again.

<b><u>Failed to Connect to MQTT Broker</u></b><br>
If you have enabled MQTT and the system is unable to connect to the broker, then the "MQTT" message will be shown briefly on the display.  Since this is not a "blocking" operation, the boot will continue.  But if you are relying on MQTT (or the Home Assistant integration) for interacting with the system, you should check, verify and update your MQTT settings.

As long as neither of the above steps fail, the display will remain blank until the boot completes and the default mode is shown on the display.

### Why it is recommend that you leave the LED Boot Indicators ENABLED
The boot process normally only takes around 15-20 seconds (somewhat dependent on the strength of your WiFi).  These boot indicators, when enabled, are only shown during this boot and do not affect any other settings or functionality.

Even if you have a perfectly functioning system, something could change in the future that prevents the system from completing a normal boot.  If the indicators are turned off, you may not see any problems initially... or the display could simply remain blank with no indication as to why.  The LED display during boot can be very handy should something change... changed WiFi password or SSID, the MQTT broker is unreachable, a hardware component has failed, an external service isn't reachable, etc.  If you leave the boot indicators enabled, you won't be left saying <i>'Houston, we have a problem'</i> without knowing exactly where to start troubleshooting.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/onboarding' | relative_url }}" class="btn btn-outline"><- Previous: Onboarding</a>
  <a href="{{ '/setupmain' | relative_url }}" class="btn btn-purple">Next: Initial System Setup -></a>
</div>








