---
layout: default
title: MQTT Setup & Config
parent: Optional Integrations
nav_order: 1
---

# MQTT Setup and Configuration
{: .no_toc }

---

<p align="center">
  <img src="images/mqtt_logo.jpg" alt="MQTT Overview" width="250px">
</p>

If you wish to use MQTT with the system, you must meet a few prerequisites and also enable and configure MQTT in the web application. If you are unfamiliar with MQTT, you may wish to watch the following first, which covers the basics of MQTT, with a focus on using MQTT with Home Assistant:

YouTube Video: [MQTT 101: Integrate your DIY Devices into Home Assistant](https://youtu.be/Q0S0xOW35k8)

## Prerequisites
To use MQTT you must have a local MQTT broker available on your network. While you can technically use a cloud-based MQTT provider, this is not recommended due to the lag introduced between sending a command and having it received by the system. One of the most popular free local versions is [Eclipse Mosquitto](https://mosquitto.org/).

If you are a Home Assistant user, you can turn Home Assistant into your MQTT broker by installing the MQTT broker app/add-on. See the official [Home Assistant Documentation](https://www.home-assistant.io/apps/) for more information on installing apps.


## Understanding Topics
MQTT works using a subscribe/publish method. The system allows you to define these topics, and your external system must use these same topics for proper communication.

* **Publish (stat/):** All messages sent by the controller are published to your base topic, automatically prepended with `stat/`.
* **Subscribe (cmnd/):** All topics subscribed to by the controller are prepended with `cmnd/`.

## Enabling and Configuring MQTT
MQTT configuration is found under the controller's **Integrations** page, accessible from the main page of the web application.

<img src="images/mainpage_config_integrations.jpg" alt="main menu" width="300px">

MQTT Setup is listed at the top of the optional integrations page.

<img src="images/mqtt_setup.jpg" alt="integration button" width="350px">

You can simply slide the toggle to enable or disable MQTT.  When disabled, the remaining fields are locked.  When configuring MQTT, you must also complete the following fields (all are required):

Field|Details
----|----
Broker IP Address|The IP address where your broker lives.  If using the Home Assistant MQTT add-on, then this will be the IP address of your Home Assistant. Note that entering an IP address of `0.0.0.0` will also disable MQTT.
MQTT Broker Port|Normally this is 1883, but set to the proper port for your broker.
MQTT User Name|The name of a valid user for the broker.  If applicable, this user should have permission to both read (subscribe) and write (publish) to topics.
MQTT Password|The password for the MQTT user account.
MQTT Subscribe Topic|The MQTT Topic that the MiniClock will subscribe to and listen for external commands. The topic entered here is automatically prefixed with `cmnd/`, indicating 'commands'. The topic may be up to 16 alphanumeric characters.  Spaces and symbols are not permitted.  <i>Lower case letters are strongly recommended.</i>
MQTT Publish Topic|The MQTT topic where the MiniClock will publish its states.  The topic entered here is prefixed with `stat/` to indicate 'state'. The topic may be up to 16 alphanumeric characters.  Spaces and symbols are not permitted. <i>Lower case letters are strongly recommended.</i>
MQTT Auto-Refresh|Since the system automatically publishes state updates whenever a change occurs, this option is normally not needed and should be left disabled.  However, you may have a special situation that requires that all topics be refreshed on a set schedule.  See the discussion below.

> **📞 Verifying Broker Connectivity**<br>Once MQTT has been enabled, you can always reopen this page to check MQTT connectivity.  Next to the MQTT IP address, a message will indicate if the system is <b><i><font color="#34b021">Enabled & Connected</font></i></b> or <b><i><font color="#a67307">Enabled - Not Connected</font></i></b>.
{: .important}

### Additional Information on Topics
As mentioned above, the system automatically prepends `cmnd/` to your subscribe topic and `stat/` to your publish topic.  This is to keep commands and state updates separate and avoids potential "ghosting" issues due to retained command topics.

For example, if you enter `miniclock` as both the subscribe and publish topic, then state topics will be published from the MiniClock to the broker using the base topic of `stat/miniclock/...`.  These are generally published with a retain flag of **TRUE**.

Similarly, the MiniClock system will subscribe and listen for commands posted to the base topic of `cmnd/miniclock/...`.  Commands issued to these topics from third party systems should post them with a retain flag of **FALSE**.

> **💡 Integration Tip**<br>Since the system prepends `stat/` and `cmnd/` automatically, you can use the same string for both (e.g., `miniclock`) to simplify your naming convention, but this is optional and you can use different topics if desired.
{: .note }

## MQTT Auto-Refresh and the Telemetry Period
By default, the system publishes a MQTT message any time a state changes.  This means that your MQTT broker/integration always remains in sync with the true state of the system.  However, you may have special needs that require that MQTT states be updated on a regular cycle, even if the states have not changed.  For most routine uses, the option to 'Auto-Refresh' should remain disabled.

However, since Home Assistant will trigger on an MQTT message even if the payload does not change, you can force a refresh of MQTT topics that will also trigger your automation.

> **⚠️ Only Enable if Truly Needed**<br>This can create a lot of unnecessary traffic on your broker.  You should only enable this option if needed for a unique case.
{: .important}

When enabled, a new field appears for specifying the update period:

<img src="images/mqtt_telemetry.jpg" alt="mqtt telemetry" width="320px">

Setting | Purpose
----|----
MQTT Auto-Refresh|Enables or disables the auto-refresh
Idle Telemetry Period | How often the MQTT state topics are refreshed.  Can range from once per hour (60 minutes) to once per day (1,440 minutes).

## Saving and Updating MQTT Configuration Changes
<img src="images/initconfig_savebtn.jpg" alt="command buttons">

If you make any changes to the MQTT settings, <i>including simply toggling the enable switch</i>, you **must** click the 'Save &amp; Reboot' button to commit your changes.  MQTT settings are saved in your primary configuration file and MQTT is enabled during the boot process, so any changes (including just enabling/disabling MQTT), require this save and reboot process.

If you've made changes and not yet saved them, you can use the 'Reset' button to restore all fields to the last saved default values.


<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/integrationmain' | relative_url }}" class="btn btn-outline"><- Previous: Optional Integrations</a>
  <a href="{{ '/mqtttopic' | relative_url }}" class="btn btn-purple">Next: MQTT Topics &amp; Payloads -></a>
</div>