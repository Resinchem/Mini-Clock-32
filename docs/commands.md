---
layout: default
title: Controller Commands
parent: General System Use
nav_order: 4
---

# Controller Commands
{: .no_toc }

---

<p align="center">
  <img src="images/top_commands.png" alt="command top image" width="450px">
</p>

The web application offers a set of standard controller commands that can perform operations such as rebooting the controller, applying firmware updates, viewing the contents of your saved configuration file or even factory resetting the controller for a new onboarding process. You can find these commands near the bottom of the main web application page, right after the System Configuration Options.<br><br>

<img src="images/commands_webpage.jpg" alt="command list" width="450px">

### Restart

 Reboots the controller. If you have applied any "Active" settings that have not been saved as new defaults, these settings will be overwritten with the last saved defaults during the reboot.

### Firmware Upgrade

This opens up a page for applying firmware updates from a compiled `_Update.bin` file, normally from the repository's [Releases](https://github.com/Resinchem/Mini-Clock-32/releases/latest) page.  You cannot upgrade using the source (.ino) files, but only with a compiled .bin file.


> **⚠️ Warning**<br>Installing the wrong firmware file on the controller will break your system. See [Installing Updates]({{ '/firmwareupdate' | relative_url }}) before proceeding.
{: .warning }

Installing firmware updates is covered in a separate upcoming topic or you can use the link in the box above to jump directly there now.

### Arduino OTA

This can be used to place the system in a special programming mode, where a modified source code version of the firmware is compiled and installed wirelessly to the controller.  Each controller broadcasts a special message that is used as a "port" in the Arduino IDE.

<img src="images/commands_arduino.jpg" alt="Arduino Ports" width="400px">

The port will show the device name followed by _OTA and the IP address of the controller.  Make sure when using this method that you are flashing the correct code to the correct controller.  If you have more than one MiniClock system, you can differentiate them by device name and IP address.

> **🌐 Port Not Found**<br>The Arduino OTA process requires that your network support and allow mDNS broadcasts.  This is an **Arduino requirement** and not a firmware issue.  If you cannot (or prefer not to) allow mDNS broadcasts, then any Arduino updates cannot be done wirelessly and you will need to use a USB cable connection for uploads.
{: .note }

Once your new code is verified and ready for upload, click the 'Arduino OTA' button.  When activated, the display will show a special 'UPLD' message in red on the display:

![ota_mode](images/commands_upload.jpg)

- As soon as the system is put into OTA mode, begin the upload from the Arduino IDE.
- If no code is received within about 20 seconds, the controller exits OTA mode and returns to normal operation.
- When in 'OTA mode', all other functions of the system are paused.  This includes:
  - No time, temperature, or other data updates will occur
  - No outbound MQTT updates are published (if enabled)
  - Web updates and local button presses are paused
  - Reminders will not trigger (until the update finishes and the system reboots)
  - No external commands are recognized or processed

If the Arduino upload is successful, the controller will automatically reboot and begin executing your modified firmware.

Note that the Arduino OTA update is generally used when making your own modifications to the firmware.  If you are just looking to install an update or upgrade from the repository, it is recommended that you use the provided Firmware Upgrade feature described above.  See the topic [Modifying the Firmware](firmwaremod) for more information on making your own changes to the firmware.

### Config Dump

You can use the config dump feature to get a JSON output of the contents of your saved configuration file.

<img src="images/commands_configdump.jpg" alt="Config Dump" width="300px">
<br>
<i>Partial example of a configuration file dump. Fields will differ based on settings/options selected</i>
<br><br>

If you have created any reminders, then the configuration dump will also contain a listing of the saved reminders.

<img src="images/commands_configremind.jpg" alt="Config Dump" width="300px">

This can be handy for troubleshooting and you may also be asked for the contents of this file if you open an issue related to the firmware in the GitHub repository.  You can simply copy/paste the prettified JSON output from the web page to the GitHub issue (or Discussions).
<br><br>
> **👁️ Home Assistant Discovery Config**<br>If you have enabled Home Assistant Discovery, the config dump from the controller will also include a second configuration file for the Discovery process.  If Discovery is not enabled, this just includes a message to that effect.  See the [Home Assistant Discovery](discoverymain) topic for more information.
{: .note }

### System Info

The system info is a plain text version of your system's settings.

<img src="images/commands_sysinfo.jpg" alt="Sys Info" width="300px">

This contains much of the same information as the Config Dump, but in addition to saved default values, it also shows the current system's ACTIVE values.  It also shows some additional system information.  This can also be a handy troubleshooting tool if the system isn't behaving as expected.

### Reset All

This performs a "factory reset" on the controller, wiping out all saved configuration data. This is normally used if you need to make a change to the WiFi or the global Device Name, as changing either of these items **requires** a full reset.

> **❗ HIGH RISK**<br>This command wipes **ALL** configuration data from the controller, including saved WiFi credentials and all configured reminders. Use this only if you intend to return the controller to its original installation state. You will have to repeat the [Onboarding]({{ '/onboarding' | relative_url }}) and [System Setup]({{ '/setupmain' | relative_url }}) processes.
{: .warning }

### External Control
Some of these commands can also be sent via MQTT or via the HTTP API.  See [Using MQTT and the API]({{ '/integrationmain' | relative_url }}) for a list of applicable commands.

## Next Steps
This completes the normal setup and operation of the system.  Next up is the Reminder System, followed by optional features like MQTT and Home Assistant integration, upgrading or modifying the firmware, advanced technical information, and a troubleshooting section.


<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/buzzer' | relative_url }}" class="btn btn-outline"><- Previous: Using the Buzzer</a>
  <a href="{{ '/remindermain' | relative_url }}" class="btn btn-purple">Next: Reminders -></a>
</div>
