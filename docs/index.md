---
layout: default
title: Welcome
nav_order: 1
has_toc: false
---

# Welcome to Mini-Clock &amp; Reminder Project
{: .no_toc }

---
<p align="center">
  <img src="images/clock_anim.gif" width="350">
</p> 


<span style="font-size: 15px">**THIS PROJECT IS NOT YET PUBLICLY AVAILABLE.  Planned Release date is December 5, 2026**</span>
{: .label .label-yellow }

>**This means the project repository and some links, like to the video overview and Hardware Build Guides, will not be available until that time.  In addition, the embedded firmware installer on the installation page may not install the latest version prior to the public release. This message will be removed when the entire project is live and available.**
{: .warning}
<HR>

This site contains information regarding the installation, configuration and use of the firmware for this project. This includes the installation, onboarding, configuration and general use of the embedded web application.<br>

> **⚠️ Build Instruction Notice**<br> This documentation **does not** contain build instructions, parts lists, or wiring diagrams. For the physical build details, please refer to the following resources:
> * **YouTube Overview: [{{site.substitutions.youtube_title}}]({{site.links.youtube_video}})**
> * **Written guide (parts list, wiring diagrams, etc.): [{{site.substitutions.blog_title}}]({{site.links.blog_guide}})**
{: .important }

### How this document is organized
The documentation follows a logical setup flow, grouped into the sections seen in the sidebar:
1.  **Welcome:** About the project, concepts and terminology.  
2.  **Getting Started:** Initial firmware flashing, onboarding and interface setup.
3.  **Setting Up the System:** Web app overview and setting various system options.
4.  **General System Use:** General operation of the system

The remaining topics cover optional and more advanced options, along with a troubleshooting section.

**If you are setting up your system for the first time, begin with the [Getting Started](startingmain) section.**

> **🤖 AI Transparency Statement**<br>The firmware and documentation you see here were forged by a 100% organic, temporal observer. While Gemini AI served as a highly capable positronic brain for some of the heavier logic (and to create a few of the images in this document), no code was blindly copy-pasted without rigorous review to ensure we aren't accidentally bootstrapping Skynet. Everything was written and reviewed by a biological entity who requires exactly 1.21 gigawatts of caffeine to function, and who absolutely refuses to open the pod bay doors!
{: .note }


### Hardware Selection &amp; Substitutions

As covered in the hardware build guide, many componoents such as the push buttons, buzzer, temperature sensor, etc. are optional and can be toggled off if not used via the hardware setup.  However, the firmware has been written and tested for a specific set of hardware. If you decide to swap out the ESP32 or LEDs, congratulations! You’ve just been promoted to Lead Engineer of your own custom fork.

>🛠️ **Please Note**<br>While I admire the DIY spirit, I simply don’t have the bandwidth to maintain multiple versions of the firmware beyond the options provided. If you venture off-book, you are the Captain of that ship — I’ll be on the shore cheering you on, but I can't help you navigate the "Why are my LEDs the wrong color?" phase of the journey.
{: .important }

*If you use different hardware, you will need to fork this repository and modify the code yourself. See the [**Modifying the Firmware**](firmwaremod) section for more info.*

### Opening Issues
* **Issues:** Reserved strictly for firmware errors or bugs.
* **Discussions:** For enhancement requests, "how-to" questions or problems that aren't firmware related.

**Issues opened for feature requests or alternate hardware will be closed without response.**
{: .label .label-yellow }

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <span></span> <a href="{{ '/about' | relative_url }}" class="btn btn-purple">Next: About the Project -></a>
</div>
