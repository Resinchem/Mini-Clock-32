## Example API Use
_**Important: These are just 'examples'.  Your implementation may be different based on numerous factors, such as device name, pub/sub topics, etc.**_

For these examples:<br>
`[ip_address]` represents the MiniClock's IP Address<br>

---

### Turn off power

Command: `http://[ip_address]/api?power=0`&emsp;<i>(or `OFF` or `FALSE`)</i> <br>

<img src="/docs/images/troubleoperation_powerbutton.jpg" alt="powerbutton" width="200px">

<i>Result</i>: Power is immediately switched OFF.  Use `1`, `ON` or `TRUE` to turn power on again.

---

### Send an immediate ad-hoc reminder to the clock

Command: `http://[ip_addres]/api?alert=door, open, 00ff00, ff0000, 1, 30`

<img src="/docs/images/mqttcmd_alert.jpg" alt="open door" width="100px">

<i>Result</i>: Immediately flashes a 'DOOR OPEN' messages on the display.  The buzzer will sound for 1 second and then repeat every 30 seconds.  Remains on the display until dismissed.

---

### Dismiss an Active Reminder

Command: `http://[ip_address]/api?rem_dismiss=1`&emsp;<i>(or `ON` or `TRUE`)</i><br>

<i>Result</i>: Immediately dismisses active reminder and returns clock to normal operation.

---

### Set Override Mode ON and send custom character to the display

Command: `http://[ip_address]/api?over_map=101010101010101, 2, ffff00`

<img src="/docs/images/mqttcmd_overmap.jpg" alt="custom char" width="100px">

<i>Result:</i>Places the system in "override" mode and displays the custom map in segment 2.  Note that system will remain in "override" mode until explicitely returned to normal operation:

Command: `http://[ip_address]/api?override=0`&emsp;<i>(or `OFF` or `FALSE`)</i> 

See the [API Topic](https://resinchem.github.io/Mini-Clock-32/api.html) in the Firmware Documentation for requirements and a full list of available API commands.