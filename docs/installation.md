---
layout: default
title: Initial Firmware Installation
parent: Getting Started
nav_order: 1
has_toc: false
---

# Initial Firmware Installation
{: .no_toc }

---

<p align="center">
  <img src="images/top_installation.png" width="250px" alt="Top Image">
</p>

The first step in preparing your ESP32 hardware is flashing the initial firmware onto the ESP32 controller.

> **🛑 <u>New Installs Only!</u>**<br>The installer on this page is designed for <b>NEW</b> installs only.  If you are looking to upgrade to a new version, grab the _Update.bin file from the release and use the integrated [firmware upgrade](firmwareupdate) function in the web app.
{: .important}

---

## Prerequisites for New Installs

To complete the USB installation on this page, you will need:

* **Hardware:** A computer with an available USB port and a **microUSB Data Cable**. (Note: "Power-only" charging cables will not work).
* **Software:** A Chromium-based desktop browser (Google Chrome, Microsoft Edge, Brave, or Arc) version 89 or newer <i>(see additional note below if you don't have a compatible browser</i>).
* **Firmware File:** The installer below automatically fetches the latest stable binary (`MiniClock_vX.XX_Full.bin`).  If older versions are available, they can be selected from the dropdown list.

## 👉 Install FULL Firmware Here

**⚠️ NEW INSTALLS ONLY** - Installs the `MiniClock_vX.XX_Full.bin`
{: .warning }

Installing the Full firmware image acts as a <i>Neuralyzer</i> for your ESP32—it completely erases the controller's internal memory, wiping any saved Wi-Fi and device settings. If you are trying to update a working system without losing settings, use the embedded app's [Firmware Upgrade]({{ '/firmwareupdates' | relative_url }}) feature instead.

{% include flasher.html %}

**🖥️ USB Drivers: The Invisible Gatekeepers**<br>If your computer treats your ESP32 like an unrecognized device, you might be using a charge-only USB cable. Try a second known data cable before troubleshooting further.<br><br>If no new COM port appears when plugging in your board (and you are using a verified data cable), you may need to install the **CP2102** or **CH340** USB-to-Serial drivers for your specific ESP32 board.
{: .note }

---

## Success Criteria & Hotspot Verification

Once flashing completes:

1. Unplug and reconnect the USB cable to power cycle the ESP32.
2. Wait 10–15 seconds for the controller to initialize.
3. Scan for available Wi-Fi networks on your phone or computer.

![Flashing Hotspots](images/Flashing_Hotspots.jpg)

**Success Criteria:** If you see a Wi-Fi hotspot named `MiniClock_32_AP` (or `DeviceName_AP` if re-flashing a previously named controller), the firmware flash was successful!

---

### Next Steps

Now that your primary controller is flashed and broadcasting its setup hotspot, you are ready to connect it to your local Wi-Fi network and complete device onboarding.

Proceed to **[Onboarding and First Time Setup]({{ '/onboarding' | relative_url }})**.

> **⚠️ Multi-Device Warning**<br>If you are setting up more than one MiniClock, **flash and complete onboarding for the first unit before plugging in or flashing the second unit**. This prevents multiple devices from broadcasting identical default hotspots simultaneously.
{: .important }

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/startingmain' | relative_url }}" class="btn btn-outline"><- Previous: Getting Started</a>
  <a href="{{ '/onboarding' | relative_url }}" class="btn btn-purple">Next: Onboarding -></a>
</div>