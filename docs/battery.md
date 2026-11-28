---
layout: default
title: Battery-Powered Operation
parent: Additional Helpful Info
nav_order: 4
---

# Operating the MiniClock on Battery Power
{: .no_toc }

---

<p align="center">
  <img src="images/top_battery.jpg" alt="Text effect banner" width="350px">
</p>

Since the system is small and easily transported, you may wish to occasionally move the clock to take advantage of its features.  For example, maybe you want it on your table for "game nights" to use the scoreboard or countdown timer features. Instead of dragging along a power supply, finding an available outlet and worrying about people tripping over the wire (and pulling the clock to the floor and breaking it!), you can run the system for an extended time by using a battery or power pack and a short adapter cable.

<p align="center">
  <img src="images/battery_pokertable.jpg" alt="Text effect banner" width="350px">
</p>

>**🔎 More Information**<br>The [Hardware Build Guide]({{site.links.blog_guide}}) contains more information on battery operation, including how to build the adapter cable.
{: .note}

In my testing using a 10,000 mAh battery pack, I operated the system continuously at mid-brightness for 16 hours and the battery still showed 25%-50% capacity remaining. Plenty long enough for a game night!  Of course, larger battery packs will last longer, but you can also opt for a much smaller battery pack that should give you 4-8 hours of operation.

<p align="center">
  <img src="images/battery_parts.jpg" alt="Text effect banner" width="350px">
</p>

When operating on battery power, there are no changes in operation or functionality.  You can still control the system via the local pushbuttons, web application, or MQTT/API.  There are no limitations, but battery life can be extended by running the system at lower brightness levels.

> **🔋 Not Recommended for Permanent Power**<br>While larger battery packs may be able to power the system for a few days, the power draw of the LEDs is simply too great for long-term battery operation, requiring most battery packs to be recharged every couple of days.  For this reason, it is recommended to use mains power and a power supply for permanent, long-term operation.
{: .important}

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/texteffect' | relative_url }}" class="btn btn-outline"><- Previous: Text Effects</a>
  <a href="{{ '/advancedmain' | relative_url }}" class="btn btn-purple">Next: Advanced Technical Information></a>
</div>