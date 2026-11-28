---
layout: default
title: Configuration & Hardware
parent: Troubleshooting
nav_order: 2
---

# Configuration & Hardware Issues
{: .no_toc }

---

<p align="center">
  <img src="images/top_troubleconfig.jpg" alt="config banner" width="380px">
</p>

If you can access the MiniClock's web application, this generally means the system has been successfully flashed and onboarded.  If the web application isn't available, then there is normally an issue with the flash/onboarding process.  Check the [Getting Started](startingmain) and the [Setup](setupmain) sections of this guide again to ensure a step wasn't missed.

However, if you can access the web application but the system still isn't behaving as expected, there could be a minor misconfiguration or a true hardware issue causing the problem.  Here are some common things to review.

## Verify Proper Wiring and GPIO Pins
Double-check your wiring and GPIO pins.  It is very easy (and common) to get some pins reversed, like the AHT20 sensor's SDA and SCL pins.  The good news is that if you did get the GPIO pins reversed, you don't necessarily need to desolder and rewire.  Instead just change the GPIO pin assignment under the Hardware Settings via the web app.

<img src="images/troubleconfig_gpiopins.jpg" alt="gpio pins" width="250px">

Also ensure that the proper hardware is enabled/disabled based on your build and that the wiring/mounting locations are correct.  Remember that if you make any changes to the hardware settings you **_must_** use the 'Save & Reboot' button to commit your changes and have them applied to the system.

>👉 **Verify LED Strip Wiring**<br>Remember that addressable LED strips have a single data direction, so there is a 'start' and 'end' of the strip. This is indicated by an arrow on the strip:<br><br><img src="images/troubleconfig_ledstrip.jpg" width="200px"><br><br>If you wire the data line to the wrong end, only a single LED will light up.  Also recall that each strip in the matrix alternates directions.  See the [Hardware Build Guide]({{site.links.blog_guide}}) and [Character Mapping](charmap) for more information.
{: .important}

## Enable All Boot Options
<img src="images/troubleconfig_bootoptions.jpg" alt="boot options" width="380px">

If not already enabled, ensure the boot indicator options are enabled.  These use the ESP32's onboard LED along with the LED display to indicate certain parts of the boot process.  These are described under the [Boot Process](booting) topic and can help identify where a particular issue may be occurring.  If desired, you can toggle these options back off after any problems are resolved.

## Use the Config Dump and System Info Features
<img src="images/troubleconfig_configdump.jpg" alt="boot options" width="400px">


The system provides two different debugging features, specifically designed to help with configuration issues.
- **Config Dump**: Shows the contents of the saved `config.json`, `reminder.json`, and `discovery.json` files, saved locally on the ESP32.

- **System Info**: Full system information, including a listing of current 'Default' vs. 'Active' settings.

Review both of these options to see if a saved option is incorrect or maybe it's a situation where an 'active' setting is overriding the expected 'default'.  

## Verify Hardware Functionality
The system provides test buttons for the AHT20 sensor and the buzzer if you installed these options:

<img src="images/troubleconfig_testbuttons.jpg" alt="boot options" width="340px">

For other hardware, you need to use standard troubleshooting techniques.  If you followed the recommendation of the [Hardware Build Guide]({{site.links.blog_guide}}), then the hardware components are all tested during a breadboard/bench test.  But also check all your wiring routing and connections as well.

## If All Of the Above Checks Out...
If all wiring, hardware and the other checks above appear OK, but the system still isn't working as expected, check the following section on General Operational issues.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/troublesetup' | relative_url }}" class="btn btn-outline"><- Previous: Initial Setup Troubleshooting</a>
  <a href="{{ '/troubleoperation' | relative_url }}" class="btn btn-purple">Next: General Operational Issues -></a>
</div>