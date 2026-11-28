---
layout: default
title: Modifying the Firmware
parent: Firmware Updates & Mods
nav_order: 2
---

# Modifying the Firmware
{: .no_toc }

---

<p align="center">
  <img src="images/top_firmwaremod.jpg" alt="Source Code and Modification Overview" width="350px">
</p>

This section is intended for advanced users comfortable with C++, HTML, and CSS. It provides a high-level overview of the project structure and the requirements for compiling the firmware from the source code. 

> **🚀 Disclaimer: To Boldly Go...**<br>I am happy to answer general questions about how the standard firmware works, but once you begin modifying the code, you are tumbling down the rabbit hole on your own! I simply do not have the bandwidth to maintain, troubleshoot, or provide support for unique custom forks of the project.
{: .important }

## File Organization
The most efficient way to customize the project is to clone or fork the [Mini-Clock-32](https://github.com/Resinchem/Mini-Clock-32) repository. This ensures you have the correct directory structure for the Arduino IDE.

If you do not have a Github account, or prefer to download the files manually, you will need the following files, found in the `src` (source) folder:
* **Main Sketch:** `miniclock32.ino`
* **Supporting HTML:** `html.h`

Refer to the [Advanced Topics]({{ '/advancedmain' | relative_url }}) for a deep dive into the specific files and their intended roles within the system.

## IDE Configuration
While you can use various environments (like PlatformIO), the firmware was developed using the standard **Arduino IDE**. 

### Minimum Requirements
* **Arduino IDE:** Version 2.3.x or later.
* **ESP32 Board Support:** Ensure the Espressif board manager URL is added and the ESP32 platform is installed.
* **Libraries:** All external dependencies are listed at the top of the main `miniclock32.ino` sketch file.

> **💡 Library Versions**<br>Where possible, specific version numbers used during development are listed in comments next to the `#include` statements. If you encounter compilation errors, verify that your local library versions match these requirements.
{: .note }

**Example:**
`#include <DFRobot_AHT20.h>      //AHT20 temperature sensor (v1.0.0)`

## Board & Compiler Settings
Due to the complexity of the firmware and the size of the web application, standard ESP32 partition schemes will not work. You must use the following settings in the **Tools** menu:  

* **Board:** `ESP32 Dev Module`
* **Partition Scheme:** `Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)`
* **Flash Frequency:** `80MHz`
* **Upload Speed:** `921600` (or lower if your cable/bridge is unstable)
* **Core Debug Level:** `None` (Set to `Info` or `Debug` only when troubleshooting)

<i>If using a different board type, change the above settings to match your particular requirements.</i>

### Debugging
If you are modifying code and need to monitor the output, the Serial Monitor should be set to **115200 baud**. Note that since the system was designed to operate wirelessly, Serial output is disabled by default, as it requires a wired USB connection to a computer.  To enable for troubleshooting, locate the following line near the top of the source code and change the "0" to a "1":

`#define SERIAL_DEBUG 0`  //Set to 1 to enable, 0 to disable.

It is recommended that you set this back to disabled (0) after troubleshooting and before operating in wireless mode again.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/firmwareupdate' | relative_url }}" class="btn btn-outline"><- Previous: Installing Firmware Updates</a>
  <a href="{{ '/infomain' | relative_url }}" class="btn btn-purple">Next: Additional Helpful Information -></a>
</div>