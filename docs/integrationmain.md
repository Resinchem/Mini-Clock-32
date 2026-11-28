---
layout: default
title: Optional Integrations
nav_order: 6
has_children: true
has_toc: false
---

# Optional Integrations
{: .no_toc }

---

<p align="center">
  <img src="images/top_integrationmain.png" alt="Integration Header" width="420px">
</p>

By integrating your MiniClock into third-party systems, you can extend its functionality or even take over manual control of the matrix display for other purposes. Integration with an external system is <i>entirely optional</i> and not required for any base functionality of the system.

## In this section
<br>
<img src="images/mqtt_logo.jpg" alt="mqtt logo" width="150px">

MQTT is an OASIS standard messaging protocol for the Internet of Things (IoT). It is designed as an extremely lightweight publish/subscribe messaging transport that is ideal for connecting remote devices with a small code footprint and minimal network bandwidth.

* **[MQTT Setup and Config](mqtt)** - Enable and configure MQTT for the MiniClock
* **[MQTT Topics and Payloads](mqtttopic)** - Full list of available MQTT topics and valid payloads

> **<img src="images/ha_icon.png">&nbsp; Attention Home Assistant Users!**<br>
While you can certainly manually integrate the MiniClock using MQTT, check out the [Home Assistant Discovery](discoverymain) section for how you can safely add, edit and even remove the MiniClock to or from Home Assistant instantly with a single button click.  **No YAML needed!** 👍
{: .note }

<br>
<img src="images/integratemain_api.jpg" alt="mqtt logo" width="190px">

The custom-designed embedded API has nearly the same command set as MQTT, but can be used without any intermediaries, like an MQTT broker.  Third-party systems can issue a simple RESTful command directly to the system.  You can even enter commands directly into a browser's URL address bar.

* **[API HTTP Command List](api)** - Full list of available API commands and parameters
<br><br>

> **🎱 Overriding the System**<br>Both methods offer an option to 'override' the system—suspending the normal clock and sensor displays to let you take direct manual control of the LED matrix for your own custom notifications.  Before doing so, be sure you fully understand how the display works and how characters are mapped.  Please review the [Helpful Information](infomain) and [Advanced Topics](advancemain) sections before you attempt to manually control the display or you may find yourself stuck behind the eight ball!
{: .important}

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/reminderaction' | relative_url }}" class="btn btn-outline"><- Previous: Responding to Reminders</a>
  <a href="{{ '/mqtt' | relative_url }}" class="btn btn-purple">Next: MQTT Setup &amp; Config -></a>
</div>