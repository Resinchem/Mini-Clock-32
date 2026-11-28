---
layout: default
title: Update or Hide Entities
parent: Home Assistant Discovery
nav_order: 2
---

# Updating or Hiding Discovered Entities
{: .no_toc }

---

<p align="center">
  <img src="images/top_discoveryentity.jpg" alt="Discovered Entities" width="350px">
</p>

One of the most powerful features of the Discovery system is the ability to choose exactly which components of the system are exposed to Home Assistant. You can add or remove groups of entities at any time to keep your dashboard clean and relevant.

---

## Updating an Existing Discovery
The MiniClock controller stores your previous settings in a `discovery.json` file. This allows you to modify your entity list without creating duplicates in Home Assistant.

### Modifying Entity Groups
1. Navigate to the **Discovery** section on the **Integrations** page.
2. Your previously selected groups will be pre-populated.
3. Check any additional groups you wish to add, or uncheck groups you wish to remove.
4. Click the **UPDATE DISCOVERY** button.

> **💡 Device Name Limitation**<br>The **Device Name** is used to generate unique MQTT discovery topics. Because of this, you cannot change the Device Name once Discovery is enabled. To change the name, you must first [Remove Discovery]({{ '/discoverymanage' | relative_url }}) and then recreate it with the new name.
{: .note }

### The Update Button
When you click **UPDATE DISCOVERY**, the system immediately sends "clearance" messages for any removed groups and "discovery" messages for any new ones. 

> **⚠️ Dashboard Warning**<br>If you remove an entity group that is currently in use on a Home Assistant dashboard or in an automation, those items will show as "Unavailable" or may break entirely.
{: .warning }

---

## Handling Hardware Changes and Firmware Upgrades
Because Discovery relies on a unique string (Device Name + MAC Address), certain events or actions require attention:

* **System Reset (Same ESP32):** If you perform a factory reset (no need to blow on the cartridge) but use the same hardware and the same Device Name, running Discovery again will simply "take over" the existing entities in Home Assistant.
* **New ESP32 / Different Name:** If you replace the controller or change the name, Home Assistant will treat it as a brand-new device. In this case, it is best to delete the old device from the Home Assistant **Devices** page to avoid clutter.
* **Firmware Updates:** Some firmware updates may introduce new features like LED effects that might require an update to Discovery.  If needed, this will be noted in the release notes for the updated version.

>**🔧 Hardware Changes**<br>If you make permanent hardware changes to your system after Discovery is enabled (e.g., enabling/disabling the buzzer or indoor temperature sensor), the recommendation is to completely Remove and Re-enable Discovery to ensure the correct entities are created. If you only want to change which existing entities are exposed to your dashboard, simply make your selections and click Update Discovery.
{: .note}

## Entities Created Reference Table
The following table lists the entities created in Home Assistant based on your selections. Note that settings, such as what hardware is enabled or disabled, will also impact the entities created. Entities for any disabled hardware are automatically skipped. 

*Note: `device_name` refers to your specified Discovery Device Name (converted to lowercase with underscores).*

 Entity Group | Entities Created | Friendly Name 
 :--- | :--- | :--- 
**Controls**|`light.device_name_light`<br>*(Includes brightness & color attributes)*<br>`select.device_name_mode`<br>`button.device_name_rem_dismiss`<br>`button.device_name_rem_mute`<br>`switch.device_name_sys_override`|Display<br><br>Display Mode<br>Reminder Dismiss<br>Reminder Mute<br>System Override
**Sensors**|`binary_sensor.device_name_button_a`<br>`binary_sensor.device_name_button_b`<br>`binary_sensor.device_name_button_c`<br>`binary_sensor.device_name_rem_active`<br>`sensor.device_name_rem_name`<br>`sensor.device_name_temp_int`<br>`sensor.device_name_temp_ext`|Button A<br>Button B<br>Button C<br>Reminder Active<br>Reminder Name<br>Temperature Indoor<br>Temperature Outdoor
**Configuration**|`number.device_name_buzzer_duration`<br>`switch.device_name_buzzer_enabled`<br>`number.device_name_score_left`<br>`number.device_name_score_right`<br>`button.device_name_score_reset`<br>`text.device_name_text_one`<br>`text.device_name_text_two`<br>`button.device_name_timer_reset`<br>`switch.device_name_timer_running`<br>`text.device_name_timer_sec`|Buzzer Duration<br>Buzzer Enabled<br>Score Left<br>Score Right<br>Scoreboard Reset<br>Text Line 1<br>Text Line 2<br>Timer Reset<br>Timer Start<br>Timer Start Time (mm:ss)
**Diagnostics**|`sensor.device_name_ipaddr`<br>`sensor.device_name_macaddr`<br>`sensor.device_name_last_boot`<br>`button.device_name_restart`|IP Address<br>MAC Address<br>Boot Time<br>Restart

### Additional Notes
* If your system is configured without a particular hardware component (say a buzzer), then all entities related to that component will be omitted and will not be created.
* To control the LEDs manually via the Light entity or via automations, then ensure you first enable the `System Override` switch.  See more information on manually controlling the system under the [MQTT](mqttcmd) and [API](api) command topics.  Toggle this setting back off to reenable normal system operation.

> **💡 Customization**<br>You can safely rename these entities or change their icons directly within the Home Assistant UI without affecting the controller's firmware.  But note that future Discovery updates may overwrite your changes or create duplicate entities.
{: .note }

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/discoverymanage' | relative_url }}" class="btn btn-outline"><- Previous: Enable or Disable Discovery</a>
  <a href="{{ '/discoverymanual' | relative_url }}" class="btn btn-purple">Next: Manually Creating MQTT Entities -></a>
</div>