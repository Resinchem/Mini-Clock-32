---
layout: default
title: Home Assistant Discovery
nav_order: 7
has_children: true
has_toc: false
---

# Home Assistant Discovery
{: .no_toc }

---

<p align="center">
  <img src="images/top_discoverymain.jpg" alt="Home Assistant Discovery Overview" width="350px">
</p>

If you are a Home Assistant user, you can integrate your LED controller to use its features directly from your dashboards or utilize them in complex automations and scripts. The system offers over 25 distinct entities—including a light, sensor states and settings, and other miscellaneous values without requiring any manual YAML configuration on the Home Assistant side.  And you have control over which entity groups are included and which are omitted!
<p align="center">
  <img src="images/discoverymain_example.jpg" alt="Home Assistant Discovery Overview" width="100%">
</p>

## Prerequisites
Before attempting to enable Discovery, ensure your environment meets the following requirements:

1. **Home Assistant:** Version 2026.3 or later is recommended.
2. **MQTT Broker:** A properly configured broker must be available on your network (e.g., the official Home Assistant Mosquitto add-on/app or a standalone broker).
3. **MQTT Enabled:** You must have successfully [Enabled and Configured MQTT]({{ '/mqtt' | relative_url }}) in the MiniClock's Integration settings and verified the connection.

---

## Understanding Discovery Naming
The Discovery process creates a new "Device" in Home Assistant using the **Discovery Device Name** you specify. This name is critical because it determines how your entities appear in the Home Assistant database.

### Entity ID Generation
All created entity names are prepended with the device name. The system automatically converts the name to lowercase and replaces spaces with underscores.

**Example: Device Name "MiniClock 1"**
* `light.miniclock_1_light`
* `sensor.miniclock_1_button_a`
* `number.miniclock_1_score_left`

> **💡 Note**<br>Once Discovery is enabled, the **device name** cannot be changed without first removing the Discovery and re-adding it. Consider your naming choice carefully to avoid breaking future dashboards or automations.
{: .note }

---

## How Discovered Entities Work In Home Assistant
When the LED display is created in Home Assistant, it is created as a "Light" entity.  As a light entity, it has its own color and brightness attributes.


<img src="images/discoverymain_hacard.jpg" alt="HA Light Card" width="350px">

Note that these are separate and independent from any brightness, colors or effects set for the normal display modes.  This means that the light card or LED display attributes are only used when manually controlling the LED strip.  However, to manually control the display and not have any changes immediately reset by the MiniClock's normal process, normal operation must be disabled or overridden.

>**⚙️ System Override Mode**<br>Not all processes are halted in override mode.  Some features are still enabled, including handling MQTT and API commands so that system can be manually controlled.  See the [System Override](override) section for more details on what processes are available, and how you can control the display when in override mode.
{: .note}

<img src="images/discoverymain_overrideon.jpg" alt="override on" width="380px">

Since manually controlling the LED display requires that the system override be ON, the system will set this automatically any time you perform an action that manually causes the LED display turn on.  This is true whether using the Light Card or an automation.  

>**📌 Manual Override**<br> While turning on the "light" via the device card also automatically enables the override, you can also manually enable the override without actually turning on the LEDs.  This can be done if you simply wish to override the  system and stop normal operation.
{: .note}

So while the override is automatically enabled when turning on the LEDs via the light entity, the <b>opposite is generally not true!</b>

<img src="images/discoverymain_overrideoff.jpg" alt="override off" width="380px">

This is intentional because you may wish to maintain manual control of the LEDs even after they are toggled off.  However, you must remember to <span style="color: red; font-weight: bold; text-decoration: underline;">disable the system override</span> to return the system to normal operations.

>**🖱️ Some Commands <u>WILL</u> automatically disable the Override**<br>While the system will normally remain in override mode until explictely disabled, a few commands <b>will</b> force the override status to 'OFF' when executed.  For example, toggling the power setting always disables the override setting.  See [System Override](override) for a full list of actions that automatically enable or disable the override setting.
{: .important}

### Automation Recommendations
If controlling the LEDs via automations or scripts, it is recommended that you explicitly disable and re-enable the system override.

<i>Using the UI editor:</i><br><br>
<img src="images/discoverymain_automation.jpg" alt="UI Editor" width="380px">

<i>Using YAML:</i>
```yaml
actions:
  - action: switch.turn_on
    target:
      entity_id: switch.miniclock02_sys_override
  - action: light.turn_on
    target:
      entity_id: light.miniclock02_light
  - action: switch.turn_off
    target:
      entity_id: switch.miniclock02_sys_override

```

Since turning on the LED display also automatically enables the system override, the first action is technically unnecessary.  But it is recommended since enabling the system override also clears and sets the LEDs to an off state.

The last action, reenabling normal operation by turning the override OFF, also does not need to appear in the same automation's actions if you wish to leave the LEDs in a manual state after the automation completes.  Just remember to disable the override to return the system to automatic operation when done with manual control.

> **🚩 System not responding?**<br>As covered under [Troubleshooting](troublemain), if you have your controller integrated with an external system and the LEDs no longer seem to respond or the display remains blank, check that the System Override setting has not been left on.
{: .important }

## In This Section

* **[Enabling and Disabling Discovery]({{ '/discoverymanage' | relative_url }})** – Step-by-step instructions for the initial setup and removal of the HA integration.
* **[Editing or Hiding Discovered Entities]({{ '/discoveryentity' | relative_url }})** – Managing entity groups and a complete reference table of all discovered entities.
* **[Manually Creating MQTT Entities]({{ '/discoverymanual' | relative_url }})** – Advanced instructions for users who prefer manual YAML configuration.

---

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/override' | relative_url }}" class="btn btn-outline"><- Previous: System Override</a>
  <a href="{{ '/discoverymanage' | relative_url }}" class="btn btn-purple">Next: Enabling and Disabling Discovery -></a>
</div>