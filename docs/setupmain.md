---
layout: default
title: Initial System Setup
nav_order: 3
has_children: true
has_toc: false
---

# Initial System Setup
{: .no_toc }

---

<p align="center">
  <img src="images/top_setupmain.png" alt="System Setup Header" width="350px">
</p>

Once the system has been onboarded and the controller is booting normally, you can begin to configure the system for your particular hardware and specific needs.  This includes options like the number of LEDs, data sources, and other global options.

This section covers the core configuration of your hardware and the default system settings:

* **[Web App Overview]({{ '/webapp' | relative_url }})** - Accessing the app and understanding the interface.
* **[Hardware Configuration]({{ '/initconfig' | relative_url }})** - Setting up the system for your exact hardware.
* **[Time and Temperature Setup]({{ '/timetemp' | relative_url }})** - Choosing sources for the time and temperatures.
* **[Other System Settings]({{ '/startsettings' | relative_url }})** - Other settings to review when first configuring your system.

> **💡 Configuration Logic**<br>It is important to understand that the system manages two distinct "sets" of settings:
> * **Default Settings:** Saved values loaded when the system first starts up or reboots.
> * **Active Settings:** Values currently in use (which may be temporary until the next reboot).
>
> This distinction is covered in more detail in the next section, the [Web App Overview]({{ '/webapp' | relative_url }}).
{: .note }

---

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/booting' | relative_url }}" class="btn btn-outline"><- Previous: The Boot Process</a>
  <a href="{{ '/webapp' | relative_url }}" class="btn btn-purple">Next: Web App Overview -></a>
</div>