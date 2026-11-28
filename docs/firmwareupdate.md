---
layout: default
title: Installing Updates
parent: Firmware Updates & Mods
nav_order: 1
---

# Installing Firmware Updates
{: .no_toc }

---

<p align="center">
  <img src="images/top_firmwareupdate.jpg" alt="Firmware Update Header" width="380px">
</p>

From time to time, new versions of the firmware are released to provide bug fixes, new features, or support for updated hardware. This section covers how to obtain the latest files and apply them safely to your system.

## Update Notifications
Since the system is designed for local privacy and operates without a constant internet "phone home" connection, there is no automatic push notification for updates within the web app.

To stay informed, it is recommended to "Watch" the official repository:
1. Log into your GitHub account.
2. Navigate to the [Mini-Clock-32](https://github.com/Resinchem/Mini-Clock-32) repository.
3. Set a **Watch** notification for "Releases."

&emsp;&emsp;<img src="images/firmwareupdate_githubwatch.jpg" alt="Github Watch" width="500px">

Assure you have enabled notifcations in your Github settings and you can receive an email or a push notification in Github whenever a new release is published.

## Obtaining the Latest Firmware
The most recent stable files are always located in the **Releases** section of the GitHub repository.

<img src="images/firmwareupdate_githubrelease.jpg" alt="Github Releases" width="550px">


### Release Notes
Each release includes notes detailing exactly what changed. Read these notes carefully so you fully understand how an update may impact your current system and setup.

> **❗ Pay Attention to Breaking Changes**<br>Always check the release notes for a **BREAKING CHANGES** section. These may require you to perform extra configuration steps or hardware adjustments during the upgrade process.
{: .important }

_Example of a Breaking Changes section in release notes:_<br>
<img src="images/firmwareupdate_githubbreaking.jpg" alt="Breaking Change" width="550px">

### Which file do I need?
If you are running the standard, unmodified firmware, you only need the `_Update.bin` files under the release's assets:
* **Example Update File:** `MiniClock_vX.XX_Update.bin`


*(X.XX represents the version number)*

> **💡 Full vs. Update Files**<br>Each release contains TWO .bin files under the assets.  In addition to the `_Update.bin`, the assets will also contain a `_Full.bin` version.  The "Full" version is meant for new installs only.  If you install the "Full" version onto an existing controller, all your configuration settings (including WiFi credentials) will be overwritten and you will have to onboard and configure your controller again.  
{: .note }

_You do not need the Source code files unless you are looking to modify the firmware_.

## Installing the Update


1. Navigate to the **Controller Commands** section of the controller you wish to upgrade.
2. Click the **Firmware Upgrade** button.

&emsp;&emsp;&emsp;&emsp;<img src="images/firmwareupdate_mainpage.jpg" alt="Main Menu" width="400px">

3. On the upgrade page, verify the **Device Name** to ensure you are updating the correct controller (especially if you have multiple MiniClocks on your network). 

&emsp;&emsp;&emsp;&emsp;<img src="images/firmwareupdate_updatepage.jpg" alt="web update page" width="300px">

4. Click **Choose File** and select the `_Update.bin` file you downloaded.

5. Click **UPDATE**.<br>

A progress bar will appear. Once the upload reaches 100%, the controller will automatically reboot.

>**⚠️ Caution**<br>Once the flashing progress bar begins, step away from the keyboard! Pulling power or otherwise disrupting the system mid-flash is a quick route to corrupting the controller. Treat it like a Mogwai: keep it away from bright light, don't get it wet, and whatever you do, never unplug it after midnight (or mid-update).
{: .important }

## Verifying the Update
Once the system reboots, navigate to the top of the controller's main page. The version string in the header should now reflect the updated version number.

<img src="images/firmwareupdate_postmain.jpg" alt="New version number" width="230px">

If the old version number is still displayed, the update failed and the system successfully "rolled back" to the previous firmware. You can attempt the flash again or consult the [Troubleshooting](troublemain) topics. 

## Using Third-Party Utilities
While the internal web update is the recommended path, utilities like [ESPConnect](https://thelastoutpostworkshop.github.io/ESPConnect/) can be used as a fallback.

> **⚠️ Critical: Partition Layouts**<br>Due to the complexity of the firmware, this project uses non-standard partition sizes. 
> * **DO NOT** select "Erase Flash" before flashing; this will wipe your configuration files and Wi-Fi credentials.
> * Your utility **must** support custom partition offsets. Failure to respect the partition layout will result in a boot failure.  See [Advanced](advancemain) topics for information on required partitions.
{: .warning }

## Updating Modified Firmware
If you have customized the C++, HTML, or CSS, applying an official `.bin` update **will overwrite all your changes.** You must instead pull the updated source code from GitHub and re-apply your modifications manually before compiling.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/firmwaremain' | relative_url }}" class="btn btn-outline"><- Previous: Firmware Updates &amp; Mods</a>
  <a href="{{ '/firmwaremod' | relative_url }}" class="btn btn-purple">Next: Modifying the Firmware -></a>
</div>