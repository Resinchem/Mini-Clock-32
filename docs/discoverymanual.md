---
layout: default
title: Manually Create Entities
parent: Home Assistant Discovery
nav_order: 3
---

# Manually Creating MQTT Entities
{: .no_toc }

---

<p align="center">
  <img src="images/top_discoverymanual.jpg" alt="Discovered Entities" width="250px">
</p>

While the "One-Click" Discovery is recommended for most users, some Home Assistant enthusiasts prefer the precise control afforded by manual YAML configuration. This method allows you to define unique IDs, specific icons, and custom availability logic directly in your configuration files.

> **❗ Advanced Users Only**<br>Manually creating MQTT entities requires a solid understanding of Home Assistant’s YAML structure and MQTT integration. If you are not comfortable editing `configuration.yaml`, it is highly recommended to use the [Automatic Discovery]({{ '/discoverymanage' | relative_url }}) method instead.
{: .important }

---

### YAML Example: System Override Switch
If you choose the manual path, you must ensure your topics match the **Publish** and **Subscribe** topics defined in your [MQTT Setup]({{ '/mqtt' | relative_url }}).

Below is an example of how the **System Override** entity might be defined in your Home Assistant configuration using YAML. 

*Note: This example assumes your state (publish) and command (subscribe) topics are both `miniclock`.*

```yaml
mqtt:
  - switch:
      unique_id: miniclock_system_override
      name: "System Override"
      state_topic: "stat/miniclock/sys_override"
      command_topic: "cmnd/miniclock/sys_override"
      availability:
        - topic: "stat/miniclock/status"
      payload_on: "ON"
      payload_off: "OFF"
      state_on: "ON"
      state_off: "OFF"
      optimistic: false
      qos: 0
      retain: true    
```

You can find all the relevant state and command topics for the various entities under the [MQTT Topics &amp; Payloads](mqtttopic) topic.

### Further Reference
Because the Home Assistant environment evolves frequently, the firmware is designed to follow standard MQTT conventions. For a comprehensive guide on creating lights, binary sensors, and buttons via YAML, please refer to the official documentation:

**[Home Assistant MQTT Integration Documentation](https://www.home-assistant.io/integrations/mqtt/)**

### Next Up
Next, we'll look at ways to update the firmware if new versions are released, or how to take the project into your own hands and modify the source firmware, because everybody wants to rule the code!

---

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/discoveryentity' | relative_url }}" class="btn btn-outline"><- Previous: Update or Hide Entities</a>
  <a href="{{ '/firmwaremain' | relative_url }}" class="btn btn-purple">Next: Firmware Updates &amp; Mods -></a>
</div>
