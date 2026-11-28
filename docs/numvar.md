---
layout: default
title: Numeric Value Mappings
parent: Additional Helpful Info
nav_order: 1
---

# Numeric Value Mappings
{: .no_toc }

---

<p align="center">
  <img src="images/top_numvar.jpg" alt="Numeric Var banner" width="350px">
</p>

Internally, the firmware often uses numeric values to represent certain states or options.  As a simple example, (`1`) often represents (`True`) and (`0`) represents (`False`). But it goes beyond these simple substitutions; other parameters like the clock mode or text effect are also represented by numeric values.

For normal use via the web app, these values are hidden from the end user.  But if you begin using MQTT or automations, then these numeric value equivalents are what gets published to the broker.  So it is handy to know what each numeric value represents.  These tables list the common settings, fields, or parameters that use numeric values for different options.

## Clock Mode
This indicates the current displayed mode or state of the display.

Numeric Value | Meaning | Display
:-----:|:--------|:---
0 | Clock (time) Mode | <img src="images/mode_clock.jpg" width="75px">
1 | Date Mode | <img src="images/mode_date.jpg" width="75px">
2 | Temperature Mode |<img src="images/mode_tempsingle.jpg" width="75px">
3 | Countdown Timer Mode | <img src="images/mode_timer.jpg" width="75px">
4 | Scoreboard Mode | <img src="images/mode_score.jpg" width="75px">
5 | Text Mode | <img src="images/startsettings_text_display.jpg" width="75px">
6 | Dual Time-Date | <img src="images/mode_dualdate.jpg" width="170px">
7 | Dual Time-Temp | <img src="images/mode_dualtemp.png" width="150px">
99 (reserved)| System Overide Mode (initially blank) | <img src="images/mode_blank.jpg" width="90px">

<i>Attempting to set the mode to a value greater than 7 will simply set the mode to "7". (99 is reserved for internal use and cannot be set directly via numeric value)</i>

## Text Effects
Numerical values for the various text effects.  See the following section on [Text Effects](texteffect) for more information on how each effect works.

Numeric Value | Meaning | Brief Descrip
:-----:|:--------|:---
0 | None | No text effect
1 | Flash | Entire text blinks off and on
2 | Flash-Alternate | Flashes the text three times, pauses and repeats
3 | Fade-In | Text slowly fades in from dim to bright
4 | Fade-Out | Text slowly fades out from bright to dim
5 | Appear | Text appears one letter or character at a time
6 | Appear-Flash | Same as appear, but text flashes 3x after appearing
7 | Rainbow | Each character randomly changes color

<i>Attempting to set the effect to a value greater than 7 will simply set the effect to "7".</i>

## Hour Format
This one is pretty easy.  It determines whether the time is shown in 12-hour or 24-hour format.

Numeric Value | Meaning | Display
:-----:|:--------|:---
12 | Show time in 12-hour format (with optional PM indicator) | <img src="images/mode_time12.jpg" width="75px">
24 | Show time in 24-hour format | <img src="images/mode_time24.jpg" width="75px">

<i>Attempting to set the hour format to anything other than 12 or 24 will simply fail.</i>

## Temperature Unit of Measure
MQTT publishes the current temperature units as `F` or `C`, but both MQTT and the API can use the numeric equivalents shown here.

Numeric Value | Meaning | Display
:-----:|:--------|:---
12 | Show temperature in Celsius | <img src="images/mode_tempc.jpg" width="75px">
13 | Show time in Fahrenheit | <img src="images/mode_tempf.jpg" width="75px">

<i>Attempting to set the temperature units to anything other than 12 or 13 will simply fail.</i>

## Color Codes
Standard RGB LEDs are theoretically capable of producing over 16 million individual colors.  And no, I'm not going to list all 16,777,216 of them here!  But anywhere color is used, it is set or reported as an RGB Hex Color String like this: `#123456`, but let's break this down:

`#`: This indicates the following values are part of a color hex string.  This is a remnant from early Unix standards where `#` was used to indicate an RGB string follows.

`123456`: Each two digits represents the "amount" of the primary red, green and blue that makes up the color: `#RRGGBB`. Since it is hexadecimal, each digit ranges from 0-F.  So 100% of a color would be represented by `FF` (255 in decimal), 50% would be `80` (128 in decimal) and 0% is simply `00`.  By mixing the three colors and the percentage of each, it allows those 16+ million colors.

> **✏️MQTT and API Hex Color String Note**<br>When using MQTT, a Hex Color String payload may be sent <i>with or without</i> the leading `#` in front of the actual values.  However, when using the API, <b><i>you must OMIT the leading `#`</i></b>.  In the examples below, simply strip off the leading `#` if using with the API.
{: .important}

Here are just a few examples of Hex Color Strings

Hex String | Color | Example
:-----|:----|:---:
#000000 | Black|<img src="images/color_black.png" width="75px">
#ff0000 | Red|<img src="images/color_red.png" width="75px">
#00ff00 | Green |<img src="images/color_green.png" width="75px">
#0000ff | Blue | <img src="images/color_blue.png" width="75px">
#ffff00| Yellow |<img src="images/color_yellow.png" width="75px">
#ffa500| Orange |<img src="images/color_orange.png" width="75px">
#ff00ff| Magenta |<img src="images/color_magenta.png" width="75px">
#00ffff| Cyan |<img src="images/color_cyan.png" width="75px">
#ffffff| White |<img src="images/color_white.png" width="75px">

<i>Sending an invalid color will be rejected or a substitute color may be used.</i>



<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/infomain' | relative_url }}" class="btn btn-outline"><- Previous: Additional Helpful Info</a>
  <a href="{{ '/textchar' | relative_url }}" class="btn btn-purple">Next: Text Characters & Entry -></a>
</div>