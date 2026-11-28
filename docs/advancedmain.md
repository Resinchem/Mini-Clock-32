---
layout: default
title: Advanced Technical Info
nav_order: 10
has_children: true
has_toc: false
---

# Advanced Technical Information
{: .no_toc }

---

<p align="center">
  <img src="images/top_advancedmain.jpg" alt="Advanced Info Banner" width="350px">
</p>

These sections contain the deep-level technical details of the MiniClock architecture. This information is completely unnecessary for standard setup, configuration, or daily operation. Instead, it is provided for the curious, the tinkerers, and those looking to modify the firmware for their own bespoke projects.

> **🐉 Here Be Dragons**<br>By entering these pages, you are leaving the "safe zone" of standard consumer setup. I am happy to answer questions about the official firmware, but if you start rewriting the logic or swapping out hardware components, you’re officially the Captain of your own ship and total protonic reversal is a very real possibility! I simply don't have the bandwidth to troubleshoot custom forks!
{: .important }

## HTML and the UI
To keep modifications straightforward, the entire web application (HTML, CSS, and JavaScript) is stored as embedded strings within a dedicated `html.h` header file. This means you don't need to worry about managing SPIFFS assets for the UI—just compile and flash.  You also do not need to install a separate app on your computer, tablet, or phone to interact with the controller.  Wi-Fi is all that is needed!

## In This Section

* **[Configuration Files]({{ '/advancedconfig' | relative_url }})** – Detailed JSON mappings of the `config.json`, `reminder.json`, and `discovery.json` files.
* **[Partitions and Flashing]({{ '/advancedpartition' | relative_url }})** – Memory offsets and partition tables for manual flashing via the Arduino IDE or third-party utilities.
* **[Character Mapping]({{ '/charmap' | relative_url }})** – Details how characters are mapped and shown on the LED matrix display..

---

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/battery' | relative_url }}" class="btn btn-outline"><- Previous: Battery-Powered Operation</a>
  <a href="{{ '/advancedconfig' | relative_url }}" class="btn btn-purple">Next: Configuration Files -></a>
</div>