---
layout: default
title: Hardware Configuration
parent: Initial System Setup
nav_order: 2
---

# Hardware Configuration
{: .no_toc }

---

<p align="center">
  <img src="images/top_initconfig.png" alt="Web App Header" width="400px">
</p>

After initial onboarding, you may find that the system doesn't operate or isn't behaving as intended.  This is due to default hardware values that are used for the installation.  To make the system fully functional, you **must** configure your particular hardware.

With one exception (noted below) all the settings on the Hardware Page only have 'default' settings.  That means they can only be set and changed on this page and will require a reboot to save.  They do not have an "active" counterpart that can be changed 'on-the-fly', like other some other settings (e.g. brightness, color, etc.).

>👉 **GPIO Pins**<br>The system allows you to use different GPIO pins for your devices other than the defaults provided with the firmware. But note that you cannot use GPIO 0 for any of your settings. While GPIO 0 is a valid GPIO pin on most ESP32s, within the context of this application, using "0" as a GPIO pin means that device is not used (and assigning it can prevent your ESP32 from booting properly). Do not set any GPIO pins to "0" unless you truly are not using that device/connection. Use of other strapping pins is also discouraged, but not enforced by the application.
{: .note }

Begin by opening the integrated web app by just going to the IP address of the controller in a web browser of any machine on the same network.

Near the middle of the main page, under the active controls, you will see a System Configuration section with a Hardware Settings button:<br><br>
<img src="images/initconfig_optionblock.jpg" alt="Option Block" width="300"><br>
<i>We'll eventually cover all these configuration options, but for a new install you should always start with the Hardware Settings.</i>

## The Hardware Settings Page
<img src="images/initconfig_info_section.jpg" alt="Info Section" width="300">

The top of the hardware settings page shows the current version number, a navigation button back to the main page and a few reminders.  Various settings are listed underneath. I'll show and describe each section separately, starting from the top.

> **⚠️ IMPORTANT**<br>Changes made on this page are not committed and applied until you click the 'Save &amp; Reboot' button at the bottom of the page.  If you make changes and then navigate to a different page before saving, all changes will be lost!
{: .important } 

### LED Configuration
<img src="images/initconfig_leds.jpg" alt="LED Section" width="320">

These are the settings for your LED strip/matrix.

Setting|Valid Range|Notes
-----|:----:|----
Number of LEDs| 75 | See discussion below.
Data GPIO Pin|1 - 39|The GPIO pin connected to the LEDs. Default pin is GPIO 26.
Max. Amp Draw|1 - 20|Minimum 5A power supply recommended. See below.

<i>Additional Notes:</i>

<b><u>Number of LEDs</u></b><br>
The firmware is specifically written for a serpentine-style matrix consisting of 5 rows of 15 LEDs each (75 total).  The firmware overlays letters and numbers onto the matrix based on these dimensions.  If your build has different dimensions or a different total number of LEDs, this mapping won't work correctly.

<i>If you build a matrix with different dimensions/number of LEDs, you will also need to modify the mappings in the source code and compile your own firmware!</i>  You are on your own for this step as I don't have the bandwidth to maintain different versions for different sized matrices.

<b><u>Max Amp Draw</u></b><br>
LEDs can draw a lot of current, especially at higher brightnesses.  In fact, 75 standard WS2812b LEDs at full bright white can draw a theoretical 4.5A all by themselves... not counting any power for the controller and its components.  As a safety precaution, for both the power supply, wiring and so that the ESP32 isn't starved for power, you can limit the maximum amp draw of the LEDs.  A minimum 5A power supply is recommended for the project and it is recommended that you set the maximum amp current draw to approximately 80% of the peak amp rating of your supply.  See the [build guide]({{site.links.blog_guide}}) for more information on the power supply.

### Indoor Temperature Sensor
<img src="images/initconfig_indoortemp.jpg" alt="LED Section" width="320">

Setting|Valid Range|Notes
-----|:----:|----
Enable Sensor| OFF/ON | Only enable if you included the AHT20 sensor (see [build guide]({{site.links.blog_guide}}))
Data (SDA) Pin| 0 - 39 | GPIO pin connected to SDA on AHT20. Setting to '0' will disable the sensor.  Default GPIO pin is 21.
Clock (SCL) Pin|0 - 39| GPIO pin connected to SCL on AHT20.  Setting to '0' will disable the sensor. Default GPIO pin is 22.

If you chose to include the optional AHT20 sensor for reporting indoor temperature in your build, enable it and set the appropriate GPIO pins to match what you used.  If you did not include the sensor, simply set the toggle to OFF.  You do not need to set the GPIO pins to zero to disable... the toggle is the master switch for this option.

### Buzzer
<img src="images/initconfig_buzzer.jpg" alt="LED Section" width="320">

Setting|Valid Range|Notes
-----|:----:|----
Enable Buzzer| OFF/ON | Only enable if you included a buzzer in your build (see [build guide]({{site.links.blog_guide}}))
GPIO Pin|0-39|The GPIO pin connected to the buzzer (or boost converter).  If you set this to '0', the buzzer will be disabled.
Default Duration| 0 - 5|Number of seconds the buzzer will sound at the end of a countdown.  Can be overridden by an active setting.

The buzzer can be set to sound when the countdown timer expires, but can also be used to sound a repeating or non-repeating sound when a reminder fires.  However, buzzer use is optional.  If you chose not to install a buzzer in your build, just disable the toggle switch (no need to also set the GPIO pin to 0).

### Push Buttons
<img src="images/initconfig_buttons.jpg" alt="LED Section" width="320">

Setting|Valid Range|Notes
-----|:----:|----
Enable| ON/OFF|Enable if you have installed a button.
GPIO | 0 - 39 | GPIO pin to which the button is connected

You may include up to three push buttons with your build.  The buttons have different functions based on the current mode of the system.  This is covered in a section under [General System Use](usingmain).  For any buttons not included, be sure to toggle off the switch.  You do not need to assign GPIO 0 to disable the button.

### System Indicators
<img src="images/initconfig_sysind.jpg" alt="LED Section" width="375">

Setting|Valid Range|Notes
-----|:----:|----
LED Boot Display| ON/OFF | Show the boot status on the display
ESP32 Onboard LED| ON/OFF | Use the ESP32's onboard LED to indicate a successful WiFi connection.
Onboard GPIO Pin| 0 - 39 | Most ESP32 Dev boards use GPIO2 for the onboard LED.  Only change if enabled and you know your ESP32's LEDPIN is different.

See the previous section on [The Boot Process](booting) for full details on how these indicators are used.  

### Display Auto-Off/On
<img src="images/initconfig_autooff.jpg" alt="LED Section" width="320">

Setting|Valid Range|Notes
-----|:----:|----
Enable Auto Off/On| ON/OFF | Enable or disable the auto on/off system
Auto-Off Time | 00:00 - 23:59 | Enter the time, in 24-hour format, when you wish the system to auto power off (or dim)
Off Brightness | 0 - 255 | The LED brightness level when in the "auto-off" state.  Enter "0" if you wish the display to completely power off.  Or you can enter a non-zero value to have the system dim the brightness instead of powering off. Defaults to 0.
Auto-On Time | 00:00 - 23:59 | Enter the time, in 24-hour format, when you wish the system to auto power back on (or brighten)
On Brightness | 0 - 255 | The LED brightness level when it returns to "ON" mode. Defaults to the system brightness setting.

The system can be configured to automatically power off (or dim) and power on (or brighten) at set times.  This might be used to power off the system at night when everyone is in bed and to power back up in the morning.  Use is optional and can be enable or disabled at any time via the toggle switch.

>⚠️ **Auto-Off Locks system for One Minute**<br>When auto-off/on fires, the system state is locked out for one minute.  If you attempt to change the power state during this time, your changes will be overriden during this lock-out period.  After one minute has elapsed, you can then override the power setting again. 
{: .important}

## Saving and Updating the Hardware Configuration
After making the necessary changes for your system, you **must** click the "Save & Reboot" button at the bottom of the page.

![Save_Button](images/initconfig_savebtn.jpg)

The 'Save' button will write the current settings to the saved configuration file.  The system will then reboot and configure the system with these new saved settings.  Once the reboot is complete, all your changes will be active.

>⚠️ **Navigating Away Will Lose Changes**<br>If you make changes on the hardware page and then navigate to a different page (or close the browser) _before_ clicking the 'Save & Reboot' button, all changes will be lost!
{: .important}

If you have made changes but not yet saved them, you can use the 'Reset' button to restore all hardware settings back to their last saved default values.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/webapp' | relative_url }}" class="btn btn-outline"><- Previous: Web App Overview</a>
  <a href="{{ '/timetemp' | relative_url }}" class="btn btn-purple">Next: Time &amp; Temperature Setup -></a>
</div>
