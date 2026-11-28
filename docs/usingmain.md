---
layout: default
title: General System Use
nav_order: 4
has_children: true
has_toc: false
---

# General System Use
{: .no_toc }

---

<p align="center">
  <img src="images/top_usingmain.png" alt="System Setup Header" width="375px">
</p>

Now that you've done the hard work of building the system, flashing the firmware, onboarding and setting the initial hardware and startup settings, it's time to actually start using the system! Whether you're adjusting colors, setting up reminders, or controlling the system via MQTT or the API, these pages cover the "how-to" of your new MiniClock and Reminder System.

## Understanding Active vs. Default Settings

While this was also covered under the [Web App Overview](webapp) topic, it's worth repeating here.  Up until this point, we've primarily covered the default settings.  But there is another group of settings called the active settings.

### Default Settings
These are the settings that are saved to a local configuration file and are automatically loaded any time the controller boots up.  This includes the previously covered hardware settings and most of the system startup settings that are saved as part of the configuration.

### Active Settings
Active settings are ones you make via the web application (or via MQTT/API) that are in effect for the current active session.  They remain in effect until changed or until the controller reboots, at which point the default settings become active.

### How to Determine Which Settings are Being Modified
As a general rule, any page or section that is going to make changes to the saved defaults will have a button labeled as either "Save & Reboot" or "Set as Defaults".

![default_buttons](images/webapp_defaultbtn.jpg)

These buttons also have a reddish/pink background to indicate they will make a permanent change to the configuration file.  Buttons that say "Apply" or have a green background generally mean that the values will only update the ACTIVE settings.  

![default_buttons](images/webapp_activebtn.jpg)

Active settings are applied immediately, which is another clue.  Changes to DEFAULT settings always require a reboot to save/reload any changes.  Most **active** changes are made on the main page of the web application.

<p align="center">
  <img src="images/usingmain_mainpage.jpg" alt="General System Use" width="300px">
</p>

Note that the active settings shown will switch based on the mode selected via the top buttons.  The settings shown will only be applicable to the current mode.  But all active settings forms have the same common buttons at the bottom of the settings.

Button | Purpose/Use
------|-----
Load Defaults | Will load the form with the last saved default values <i>but does not apply them or make them active</i>. If you wish to make the loaded defaults 'active', you still need to apply them.
Apply|This immediately applies all the current values as the 'active' settings.  If the setting changes the display, you should immediately see the change.  Does not affect any saved default settings.
Set as Defaults | If you decide you want to make the current <i>active</i> settings the new system boot defaults, you can click the button right on this page as opposed to trying to remember the settings and recreating them in the Startup Settings page.  Your current saved defaults will be overwritten with the displayed active settings.  The system will reboot and load up your new defaults.
System Messages|Under the buttons, a system message will be shown when clicking any of the above three buttons.  If you are making a change that might not be immediately visible on the display (or you aren't in visual range), then these messages will let you know if the action was successful or had an issue.  The message vanishes automatically after a few seconds.


### In This Section
* **[Display Modes &amp; Active Settings]({{ '/modes' | relative_url }})** - Covers the various display modes with notes on active settings for each.
* **[Using the Local Buttons]({{ '/pushbuttons' | relative_url }})** - Covers how the local pushbuttons (if installed) are used for controlling the display.
* **[Using the Buzzer]({{ '/buzzer' | relative_url }})** - Using the local buzzer (if installed)
* **[Controller Commands]({{ '/commands' | relative_url }})** - Special commands for restarting the controller, applying firmware updates and more.
<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/startsettings' | relative_url }}" class="btn btn-outline"><- Previous: System Startup Settings</a>
  <a href="{{ '/modes' | relative_url }}" class="btn btn-purple">Next: Display Modes &amp; Settings -></a>
</div>