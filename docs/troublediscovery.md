---
layout: default
title: Home Assistant & MQTT
parent: Troubleshooting
nav_order: 4
---

# Home Assistant and MQTT Issues
{: .no_toc }

---

<p align="center">
  <img src="images/top_troublediscovery.jpg" alt="discovery banner" width="350px">
</p>
 
Most MQTT and Home Assistant Discovery issues are the result of a configuration mismatch or a "stuck" message in the MQTT broker. Because MQTT is a middle-man service, troubleshooting often requires a utility that allows you to see exactly what is being broadcast.<br><br> 
I highly recommend **[MQTT Explorer](https://mqtt-explorer.com/)**. It is a free, open-source tool that acts as a window into your broker, allowing you to see if the MiniClock is actually talking and what it’s saying.

## General MQTT Issues
If your external system doesn't seem to be receiving MQTT messages from the controller, or if the controller doesn't seem to accept MQTT commands sent, the first thing to verify are the connectivity to the broker, then the MQTT topics and payloads.

### Broker Connectivity

During the boot process, the system will attempt to connect to the MQTT broker.  It will try up to 10 times. If the [Boot Indicators](booting) are enabled, the LED display will show each connection attempt as a magenta colored dot.

<img src="images/troublediscovery_mqttboot.jpg">

Normally this happens very rapidly, so only one dot will appear (or it may happen so fast, you miss the dot). If a connection cannot be made - the digital equivalent of calling '<i>Bueller... Bueller...</i>' without a response - then the display will briefly flash to let you know there was an issue connecting to the broker.

<img src="images/boot_mqtt_msg.jpg" alt="MQTT Error">

This could occur if the broker is down, or if you entered the wrong IP address, port or credentials when you setup the integration or if any of these values changed. An MQTT connection failure will not prevent the boot or normal operation, but all MQTT functionality will simply be disabled. 

<i>If there is an connectivity or settings issue, the connection attempt may take up to 30 seconds.  The web application will be unavailable during this time and won't be accessible until the boot operation completes.</i>

### Case Sensitivity
<br>
**<u>MQTT Topics</u>**<br>
For most MQTT brokers, topics are <B>CASE SENSITIVE</b>!

`stat/miniclock/brightness` and `stat/MiniClock/Brightness` are two completely different topics.  Assure that any commands sent.. and topics listened to by an external system... exactly match the topic (including case) that you configured under the controller's [MQTT Settings](mqtt).

**<u>MQTT Payloads</u>**<br>
MQTT payloads may also be case-sensitive, depending upon the system that is subscribing to and using those payloads.  If the third-party system sees a value of 'ON' and 'on' as two different values, then the external system may need to test for both values.

However, the MQTT commands (subscribe topics) for the controller will accept either lower or upper case for most payloads.  For example, any of the following are valid for sending an "on" state to the controller via MQTT:
`on, ON, On, True, true, TRUE, 1`  

When publishing a state, the controller will always use an upper case `ON` or `OFF`, which is what Home Assistant expects.

The [MQTT Topics](mqtttopic) section lists example payloads for both the published state topics and subscribed topics.  If an MQTT command isn't being processed properly, just be sure to check both the topic and case of the topic and payload.

### Topics Not Updating as Expected
<br>
Recall that when the system is in "Power Off" or "System Override" mode, some features such as button presses are ignored.  This also means the MQTT state for that action will not update. Other updates, such as the temperatures, are not polled during these modes.
<br><br>
However, any commands issued via MQTT or the API that change a state <b>will</b> update in the corresponding state topic. 
<br><br>
See the [MQTT Auto-Refresh and Telemetry Period](mqtt#mqtt-auto-refresh-and-the-telemetry-period) topic for more details on when MQTT topics are refreshed.

## Home Assistant Discovery: No Device or Entities Created
If you run the Discovery process in the web app but nothing appears in Home Assistant, verify the following:

* **Prerequisites:** Ensure you’ve met all the steps in the [MQTT Setup & Configuration]({{ '/mqtt' | relative_url }}) section.
* **The Integration:** Ensure you have installed the [**MQTT Integration**](https://www.home-assistant.io/integrations/mqtt/) within Home Assistant itself. This is separate from the Mosquitto broker add-on.
* **Default Settings:** Discovery relies on standard Home Assistant conventions. If you have changed the default settings of the MQTT integration in HA, Discovery may fail.

### Home Assistant MQTT Default Parameters
Ensure your Home Assistant MQTT configuration matches the default values. If you have not modified the MQTT integration options in Home Assistant, these should be your current settings:

| Parameter | Value | | Parameter | Value |
| :--- | :---: | :--- | :--- | :---: |
| **Enable Discovery** | `ON` | | **Birth message retain** | `OFF` |
| **Discovery Prefix** | `homeassistant` | | **Will message topic** | `homeassistant/status` |
| **Enable birth message** | `ON` | | **Will message payload** | `offline` |
| **Birth message payload** | `online` | | **Will message QoS** | `0` |
| **Birth message QoS** | `0` | | **Will message retain** | `OFF` |


## Home Assistant Discovery: Deleted Entities Reappear
If you delete a device in Home Assistant but it "ghosts" back into existence after a reboot, you likely have a **retained message** stuck in your MQTT broker. 

Usually, using the **REMOVE DISCOVERY** button in the MiniClock's web app prevents this. However, if you’ve reset your controller or replaced the hardware, the old "discovery" messages might still be sitting on your broker, telling Home Assistant that the old device still exists.

### Cleaning Up "Stuck" Topics
To manually purge these messages using MQTT Explorer:
1. Locate the `homeassistant/` topic.
2. Navigate through the sub-topics (e.g., `binary_sensor`, `switch`, etc.) to find the entry matching your old device name.
3. Highlight the specific topic and click the **Trash Can** icon to delete it from the broker.

&emsp;&emsp;<img src="images/troublediscovery_retained.jpg" alt="retained topics" width="500px">

You may have a lot of discovered entities from other projects as well at this one.  If you have difficulty identifying the proper topic, all Discovery topics use the MAC address of the controller.  You can see MAC address of the controller on the main page of the web application.  Use this to identify the topics added via discovery.

Repeat the above steps for all "ghost" or reappearing entities in Home Assistant.  If the device is still present, it will be removed when the last associated entity is removed.

> **⚠️ Proceed with Caution**<br>Only delete topics created by the Discovery process for the MINICLOCK controller! Deleting other retained messages in your broker may impact or disable other smart devices in your home. When in doubt, refer back to the [Home Assistant Discovery]({{ '/discoverymain' | relative_url }}) section for a full list of entity names.
{: .warning }

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/troubleoperation' | relative_url }}" class="btn btn-outline"><- Previous: General Operational Issues</a>
  <a href="{{ '/troublefaq' | relative_url }}" class="btn btn-purple">Next: FAQ and Getting Help -></a>
</div>