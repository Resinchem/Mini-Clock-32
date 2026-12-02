# Mini-Clock-32
An easy-to-build mini-clock, timer, scoreboard and reminder system based on the ESP32. 
<p align="center">
<img src="docs/images/clock_anim.gif" width="200px"><br>
<img src="docs/images/Modes.jpg" width="300px">
</p>

## Some Key Features Include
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

## Build and Use Instructions
Resource | Details
-----|------
[Video Overview of the Project](https://youtu.be/R3FNJjuwIRQ) | YouTube overview of the project and build.
[Hardware Build Guide](https://resinchemtech.blogspot.com/2026/10/mini-matrix32.html) | Includes parts lists, wiring diagrams, assembly instructions and more.
[Firmware Installation and User Guide](https://resinchem.github.io/Mini-Clock-32/) | Covers installing the firmware, onboarding and general use of the system

## Supporting this Project and Future Developement 

### _Always free!_

It takes substantial time, effort and cost to develop and maintain this project and all the related documentation. But my goal is to always provide the code and documentation for free... **without paywalls, subscriptions or implementing some sort of half-assed "freemimum" model.** 

<i>The system will also never collect your data or force any annoying ads down your throat!</i>

If you find this project helpful and would like to say 'thanks', please consider supporting it and future development at:

<a href="https://www.buymeacoffee.com/resinchemtech" target="_blank"><img src="https://cdn.buymeacoffee.com/buttons/v2/default-yellow.png" alt="Buy Me A Coffee" style="height: 60px !important;width: 217px !important;" ></a>
