---
layout: default
title: About this Project
parent: Welcome
nav_order: 1
has_toc: false
---

# About this Project
{: .no_toc }

---

<p align="center">
  <img src="images/Modes.jpg" width="350px" alt="Car in garage">
</p>

## What is this?

This is a small, simple-to-build LED matrix with an ESP32 that offers many different features and functions.  It is a spin-off of my [full size LED matrix](https://github.com/Resinchem/Matrix-Clock-ESP32), but is portable and can be run off of battery power for multiple hours, making it ideal for game nights, temporary displays, etc.

While the smaller display size (75 vs. 400 LEDs for the full size version) does limit some functions, this mini version has additional features not found in the large, permanently-mounted version.

## Key Features

This easy-to-build matrix display features extremely flexible firmware. Listing every available option and setting would read like the terms and conditions for a Cyberdyne Systems contract, so only a high-level overview of the key features is listed below. Detailed configurations and edge-case capabilities are covered in the subsequent sections of this site.

* **Versatile Display & Audio Modes:** 
  * Multiple distinct display modes including a standard clock, date, local temperatures, countdown timer, sports scoreboard, and custom scrolling text.
  * Integrated buzzer for audible alerts with customizable duration and frequency.
* **Advanced Reminder Engine:** 
  * Schedule one-time, weekly, monthly, or custom day-interval alerts.
  * Reminders dynamically alternate on the matrix display with the primary time/date.
  * "Force Wake" capability automatically turns on the display for critical alerts even if the clock was manually powered off.
  * Optionally sound a buzzer when the reminder triggers and repeat the buzzer on a set interval
* **Embedded Web Interface:** 
  * Fully local web application requiring zero external app installations on your phone or PC—everything is managed directly through a standard web browser.
  * Live dashboard featuring an active reminder banner and quick-edit summary tables for managing schedules.
* **Robust System Overrides:** 
  * Dedicated override architecture pauses standard display loops for active alerts or manual control without breaking background network tasks.
* **Multiple Control Methods:** 
  * Tactile local controls using three physical pushbuttons for immediate interaction (toggle power, dismiss reminders, mute audio).
  * Complete system configuration and daily control via the embedded web application.
* **Optional Third-Party Integrations:** 
  * **MQTT Support:** Over 80 distinct command and state topics for granular control and status monitoring.
  * **Home Assistant Discovery:** Automatically exposes comprehensive controls, sensors, and configuration entities directly to your smart home dashboard.
  * **Comprehensive HTTP API:** Send multi-parameter commands to control text effects, colors, and timers directly via local web requests.

All other features and options are covered in the following sections of this guide.  See the navigation bar on the left if you wish to jump directly to a topic.

## Requirements

### WiFi 

That's it! The only requirement for the system is a local 2.4 GHz WiFi connection. There are no separate apps to install, no registration, no online accounts required, and no manual editing of code or configuration files.

**☁️ Optional Cloud Integrations**<br>While the system can operate completely isolated on your local network, there are optional features that require internet access if enabled. These include fetching the initial time from an external NTP server on boot and pulling outdoor weather data from OpenWeatherMap. If you prefer a strictly offline setup, you can provide time and temperature data locally via MQTT or the HTTP API.
{: .note }

## Skill Level

<span style="font-size: 17px; font-weight: bold;">Physical Build:</span>&nbsp; Beginner-to-Intermediate DIY'er

The separate [{{site.substitutions.blog_title}}]({{site.links.blog_guide}}) contains the complete step-by-step build instructions, so a review of that should give you a pretty good idea of what is involved.  While some soldering is necessary, it is pretty basic thru-hole soldering with no SMD components.  If you've done any soldering with electronic components before, you should have no issue building the system.

<span style="font-size: 17px; font-weight: bold;">Firmware Install &amp; Use:</span>&nbsp; Beginner

No coding or manual editing of configuration files are needed.  You'll just flash the firmware from the [installation](installation) page on this site by connecting the ESP32 to your computer with a data USB cable.  Once flashed, all other settings and options are handled by the embedded web application that will be accessed with a local browser.

And if you are a Home Assistant user, note that you can integrate the system directly into Home Assistant with a single button click.  No YAML and no manual configuration of any components in Home Assistant are required!

## Modifications, Customization and Hardware Support
This system was built to provide as much flexibility as possible, but replacing some hardware may require firmware modifications.  For example, if you wish to use a different ESP32 model (e.g. S3, C2) or wish to use a wired sensor other than the AHT20, you may need to slightly modify and compile your own version of the firmware.  

The [{{site.substitutions.blog_title}}]({{site.links.blog_guide}}) includes a detailed parts list indicating which components are interchangeable and which might require code modifications.  See the [Modifying the Firmware](firmwaremod) topic for more information on how to modify the firmware for your own hardware.

**I do not have the bandwidth to maintain multiple versions of the firmware for different hardware combinations. I AM A SINGLE DEVELOPER, NOT A BORG CUBE. Please do not submit issues requesting support for alternate hardware.**
{: .label .label-yellow }

### Questions?
If you can't find an answer here or in the companion [{{site.substitutions.blog_title}}]({{site.links.blog_guide}}), please post your question in the [Discussion](https://github.com/Resinchem/Mini-Clock-32/discussions) area of the repository.  I will do my best to provide guidance as time allows.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/' | relative_url }}" class="btn btn-outline"><- Previous: Welcome</a>
  <a href="{{ '/startingmain' | relative_url }}" class="btn btn-purple">Next: Getting Started -></a>
</div>