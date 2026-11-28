## Home Assistant Examples
A couple examples of interacting with the MiniClock using Home Assistant automations.

<b><u>Important Notes:</u></b>

- Assumes you have an MQTT broker and have enabled and configured [MQTT](https://resinchem.github.io/Mini-Clock-32/mqtt.html) in the MiniClock's settings.

- Assumes you've integrated the MiniClock with Home Assistant via either the [One-Click Discovery](https://resinchem.github.io/Mini-Clock-32/discoverymain.html) method or via manual YAML entities.

- Entity names may be different for your Home Assistant instance.  You would need to update any entity or device names to match your particular install.

- These are not meant as "copy/paste" examples, but only to provide you with guidance for creating your own automations.  These could be created with the UI editor as well.

### Examples:

`mqtt-time.yaml`: Shows an example of how to use Home Assistant and MQTT as a date/time source for the MiniClock.

`send_alert`: Example of sending an ad-hoc alert to the system, based on a trigger, such as a door opening/closing.

