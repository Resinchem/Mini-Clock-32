---
layout: default
title: Reminders
nav_order: 5
has_children: true
has_toc: false
---

# The Reminder System
{: .no_toc }

---

<p align="center">
  <img src="images/top_remindersmain.png" alt="Reminder Header" width="405px">
</p>

In addition to the eight different display modes and all their features, the MiniClock also has a robust reminder system. This system can be used to flash visual reminders (with an optional audio alert) on the display -  no string around your finger or yellow ribbon around the old oak tree required!  

Some key highlights of the reminder system include:

* **Up to 10 Independent Reminders:** Create and store up to 10 separate reminders directly on the MiniClock—completely local, with no cloud services or smart home hub required.
* **Flexible Scheduling Options:** Set up one-time events, weekly schedules (on selected days of the week), monthly dates, or custom day intervals (such as every 14 or 30 days) for recurring tasks.
* **Customizable Display Alerts:** Display one or two lines of custom text in your choice of colors. When triggered, active reminders alternate cleanly with your current display mode.
* **Optional Audio Alerts:** Pair any reminder with the buzzer (if installed), with configurable sound durations and repeat intervals until the alert is muted or dismissed.
* **Power-Off Override:** Mark important reminders to automatically wake the display and sound the alert even if the clock is currently powered off.
* **Quick Enable & Disable:** Keep occasional or seasonal reminders saved and toggle them on or off anytime from the web app without having to delete and recreate them.
* **Multiple Ways to Mute or Dismiss:** Silence the buzzer or dismiss an active reminder from the web app banner, using the local pushbuttons, or via MQTT, Home Assistant, and the HTTP API.

### In This Section:

- [Creating and Managing Reminders](remindercreate) - Schedule, edit and select the text and other options for your reminders.

- [How Reminders Are Displayed](reminderdisplay) - Covers what is shown on the display when a reminder triggers.

- [Responding to a Reminder](reminderaction) - What actions can be taken, and how, when a reminder fires and is being displayed.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/commands' | relative_url }}" class="btn btn-outline"><- Previous: Controller Commands</a>
  <a href="{{ '/remindercreate' | relative_url }}" class="btn btn-purple">Next: Creating and Managing Reminders -></a>
</div>