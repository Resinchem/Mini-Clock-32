---
layout: default
title: Configuration Files
parent: Advanced Technical Info
nav_order: 1
---

# Configuration Files
{: .no_toc }

---

<p align="center">
  <img src="images/top_advancedconfig.jpg" alt="Config Files banner" width="350px">
</p>

The MiniClock system utilizes specialized configuration files to store your settings. These files are written to and read from the SPIFFS (Serial Peripheral Interface Flash File System) area of the ESP32's memory, ensuring your preferences—from Wi-Fi credentials to the saved reminders—are all preserved across reboots and power cycles.  The system uses the LittleFS format for these files.

> **⚠️ A Note on Manual Editing**<br>While these files are accessible via certain third-party utilities, **manual modification is not recommended.** A single missing comma or a stray bracket in a JSON file can prevent the controller from booting. If you need to troubleshoot, use the "Config Dump" feature in the [Controller Commands]({{ '/commands' | relative_url }}) menu to view the raw data safely. Otherwise, the web application should be used to make changes to the system settings or options.
{: .warning }

### 1. Main Configuration (`config.json`)
This is the master configuration file for the system settings. It stores system hardware settings, startup preferences, and integration details.

_Example primary config.json file_
```json
{
  "device_name": "MiniClock01",
  "milli_amps": 4000,
  "led_count": 75,
  "led_data_pin": 26,
  "brightness": 5,
  "clock_mode": 0,
  "prim_mode_time": 10,
  "alt_mode_time": 2,
  "use_onboard_led": 1,
  "onboard_led_pin": 2,
  "show_boot_leds": 1,
  "use_temp_sensor": 1,
  "aht_dat_pin": 21,
  "aht_clk_pin": 22,
  "aht_period": 10,
  "use_buzzer": 1,
  "buzzer_pin": 17,
  "buzzer_dur": 2,
  "use_button_a": 1,
  "button_a_pin": 23,
  "use_button_b": 1,
  "button_b_pin": 19,
  "use_button_c": 1,
  "button_c_pin": 18,
  "auto_on_off": 1,
  "auto_off_hr": 20,
  "auto_off_min": 15,
  "auto_off_bright": 0,
  "auto_on_hr": 6,
  "auto_on_min": 0,
  "auto_on_bright": 5,
  "time_source": 3,
  "hour_format": 12,
  "am_pm_led": 1,
  "date_format": 0,
  "ntp_server": "us.pool.ntp.org",
  "time_zone": "MST+7MDT,M3.2.0,M11.1.0"
  "auto_sync": 1,
  "auto_sync_int": 615,
  "temp_symbol": 13,
  "temp_display": 2,
  "temp_ext_source": 1,
  "temp_int_source": 3,
  "temp_correct": -5,
  "owm_key": "NA",
  "owm_lat": "38.7441",
  "owm_long": "-104.8463",
  "owm_period": 15,
  "count_min": 0,
  "count_sec": 10,
  "count_buzzer": 1,
  "score_left": 0,
  "score_right": 0,
  "score_dir_down": 0,
  "text_one": "TEXT",
  "text_two": "MODE",
  "text_row_interval": 2,
  "text_effect": 0,
  "text_speed": 9,
  "clock_color": "#00ff00",
  "pm_dot_color": "#0000ff",
  "date_mo_color": "#00ffff",
  "date_day_color": "#ffff00",
  "temp_int_color": "#ff0000",
  "temp_ext_color": "#00ff00",
  "count_color": "#00ff00",
  "count_paused_color": "#ff8000",
  "count_finalmin_color": "#ff0000",
  "score_left_color": "#0000ff",
  "score_right_color": "#00ff00",
  "text_one_color": "#ff0000",
  "text_two_color": "#0000ff",
  "mqtt_enabled": 1,
  "mqtt_addr_1": 192,
  "mqtt_addr_2": 168,
  "mqtt_addr_3": 1,
  "mqtt_addr_4": 108,
  "mqtt_port": 1883,
  "mqtt_auto_refresh": 0,
  "mqtt_tele_period": 720,
  "mqtt_user": "MQ_User",
  "mqtt_pw": "*********",
  "mqtt_topic_sub": "miniclock",
  "mqtt_topic_pub": "miniclock",
  "mqtt_time_topic": "cmnd/livetime",
  "mqtt_live_time": 1,
  "api_live_time": 0
}
```
### 2. Reminder Configuration (`reminder.json`)
This file will only exist after you've created your first reminder.  It stores all the relevant information, including the display time window and any repeating options, so reminders are never lost due to a power failure or unexpected reboot.
```json
{
  "system_time": "2026-11-25 14:15:42",
  "stored_reminders": [
    {
      "index": 1,
      "enabled": "Yes",
      "force_wake": "No",
      "name": "Wife Birthday",
      "text_one": "MARI",
      "color_one": "#ff00ff",
      "text_two": "BDAY",
      "color_two": "#00ff00",
      "start_time": "07:00",
      "end_time": "00:00",
      "audio": "Disabled",
      "schedule_rules": {
        "type": "Annual Event",
        "anniversary_date": "01-26 (MM-DD)"
      }
    },
    {
      "index": 2,
      "enabled": "No",
      "force_wake": "No",
      "name": "Submit Wrksheet",
      "text_one": "SEND",
      "color_one": "#ff0000",
      "text_two": "TIME",
      "color_two": "#ff0000",
      "start_time": "08:00",
      "end_time": "17:00",
      "buzzer_duration_sec": 2,
      "buzzer_interval_sec": 900,
      "schedule_rules": {
        "type": "Monthly (Nth Weekday)",
        "week_occurrence": "3",
        "target_day": "Thu"
      }
    },
    {
      "index": 3,
      "enabled": "Yes",
      "force_wake": "Yes",
      "name": "Golf Time",
      "text_one": "GOLF",
      "color_one": "#ffff00",
      "text_two": "TIME",
      "color_two": "#ff00ff",
      "start_time": "08:00",
      "end_time": "08:30",
      "buzzer_duration_sec": 1,
      "buzzer_interval_sec": 15,
      "last_dismissed_epoch": 1795525206,
      "schedule_rules": {
        "type": "Weekly",
        "days": "Tue"
      }
    },
    {
      "index": 4,
      "status": "Empty Slot"
      }
    },
    {
      "index": 5,
      "status": "Empty Slot"
    },
    {
      "index": 6,
      "status": "Empty Slot"
    },
    {
      "index": 7,
      "status": "Empty Slot"
    },
    {
      "index": 8,
      "status": "Empty Slot"
    },
    {
      "index": 9,
      "status": "Empty Slot"
    },
    {
      "index": 10,
      "status": "Empty Slot"
    }
  ]
}
```

### 3. Discovery Configuration (`discovery.json`)
This file is generated only after enabling [Home Assistant Discovery]({{ '/discoverymain' | relative_url }}). It tracks which entity groups are currently exposed to Home Assistant.
```json
{
  "devname": "MiniClock01",
  "controls": true,
  "sensors": true,
  "config": false,
  "diag": false,
  "sw": "v0.40"
}
```
**🔍 Future Firmware Updates**<br>Future enhancements may require changes or additions to the configuration files.  Normally this is seamless to the end user, since the configuration files are erased/recreated each time they are modified and saved via the web app.  This means any changes are picked up automatically the first time the configuration file is saved.  But always check any update's release notes for any required actions regarding the configuration.
{: .important }

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/advancedmain' | relative_url }}" class="btn btn-outline"><- Previous: Advanced Technical Info</a>
  <a href="{{ '/advancedpartition' | relative_url }}" class="btn btn-purple">Next: Partitions and Flashing -></a>
</div>