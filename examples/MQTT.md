## Example MQTT Use
_**Important: These are just 'examples'.  Your implementation may be different based on numerous factors, such as device name, pub/sub topics, etc.**_

For these examples:<br>
`[pub_topic]` represents the MiniClock's state topic as defined in the app<br>
`[sub_topic]` represents the MiniClock's command topic as defined in the app

---

### Turn off power

Topic: `cmnd/[sub_topic]/power`<br>
Payload: `0`&emsp;&emsp;<i>(or `OFF` or `FALSE`)</i>

<img src="/docs/images/troubleoperation_powerbutton.jpg" alt="powerbutton" width="200px">

<i>Result</i>: Power is immediately switched OFF.  Use `1`, `ON` or `TRUE` to turn power on again.

---

### Send an immediate ad-hoc reminder to the clock

Topic: `cmnd/[sub_topic]/alert`<br>
Payload: `DOOR, OPEN, 00ff00, ff0000, 1, 30`

<img src="/docs/images/mqttcmd_alert.jpg" alt="open door" width="100px">

<i>Result</i>: Immediately flashes a 'DOOR OPEN' messages on the display.  The buzzer will sound for 1 second and then repeat every 30 seconds.  Remains on the display until dismissed.

---

### Dismiss an Active Reminder

Topic: `cmnd/[sub_topic]/rem_dismiss`<br>
Payload: `1`&emsp;&emsp;<i>(or `ON` or `TRUE`)</i>

<i>Result</i>: Immediately dismisses active reminder and returns clock to normal operation.

---

### Set Override Mode ON and send custom character to the display

Topic: `cmnd/[sub_topic]/over_map`<br>
Payload: `101010101010101, 2, ffff00`

<img src="/docs/images/mqttcmd_overmap.jpg" alt="custom char" width="100px">

<i>Result:</i>Places the system in "override" mode and displays the custom map in segment 2.  Note that system will remain in "override" mode until explicitely returned to normal operation:

Topic: `cmnd/[sub_topic]/override`<br>
Payload: `0`&emsp;&emsp;<i>(or `OFF` or `FALSE`)</i>)

See the [MQTT Topics](https://resinchem.github.io/Mini-Clock-32/mqtt.html) in the Firmware Documentation for requirements, configuration and a full list of the MQTT states and commands.