---
layout: default
title: Character Mapping
parent: Advanced Technical Info
nav_order: 3
---

# Character Mapping
{: .no_toc }

---

<p align="center">
  <img src="images/top_charmap.jpg" alt="Char Map banner" width="350px">
</p>

While normal use of the system doesn't require you to know or understand how the word "TEXT" is shown on the display, if you are looking to create custom characters, symbols or images via the system override & MQTT, or if you are looking to modify the actual source code, understanding how the display works and how characters are overlaid will be critical.

## How the LEDs are Numbered

Using the FastLED library (or even the Neopixelbux library), the LEDs are 'addressed' by their physical position or number along the strip.  If built as covered in the [Hardware Build Guide]({{site.links.blog_guide}}), then your LEDs should be wired in a serpentine fashion with LED #1 in the lower left corner and LED #75 in the upper right. Imagine a snake weaving back and forth up the board.

<img src="images/charmap_lednums.jpg" alt="LED Numbers" width="80%"><br>
<i>Physical pixel numbering</i>

The first row on the bottom, the LED numbers increase moving from left to right, so the final LED on the bottom row is LED 15. But since the LEDs are wired in serpentine fashion, that means LED 16 is right above LED 15 and the number increase <i>as you move left</i> instead of to the right as in the first row.  Therefore LED 30 is actually the left-most LED in the second row from the bottom.  LED 31 is right above LED 30 and this row increases the count from left-to-right like the first row.  This continues until the top row, where the last LED is LED 75.

>**⚠️ The FastLED Library is Zero-Based!**<br>
While the above referenced the LED numbers by their physical position and count, the [FastLED library](https://fastled.io/) uses a zero-based array.  That just means when referencing a particular LED in code, we have to subtract one from the physical count.  So the first LED is actually referenced as `LED[0]`and the last LED is referenced as `LED[74]`.  This is easy to forget, so if your mapping renders incorrectly, double-check that you subtracted one from the physical count position.
{: .important}

## The Matrix Segments
Using the standard text methods built-in to the firmware, up to four characters can be shown on the display at any given time.  To do this, the matrix is divided up into four "segments".

<img src="images/textchar_segments.jpg" alt="matrix segments" width="80%">

The segments are defined in an array that contains the <b><i>physical</i></b> LED numbers that make up the segment:

```c
unsigned int letterPixelPos[4][15] = {
  {16,15,14,13,18,43,48,73,74,75,46,45,44,47,17},  //[0]  rightmost segment
  {20,11,10,9,22,39,52,69,70,71,50,41,40,51,21},   //[1]  second from right
  {24,7,6,5,26,35,56,65,66,67,54,37,36,55,25},     //[2]  third from right
  {28,3,2,1,30,31,60,61,62,63,58,33,32,59,29},     //[3]  leftmost, fourth from right
};
```

This means that we have to draw the character using a 3 x 5 "mini-matrix" with a total of only 15 LEDs. But if you look closely, you'll note that the order <i>within a segment</i> isn't the same as the overall strip numbering, which travels down one row and then in the opposite direction for the next row.  Instead, within a given segment, the array captures the physical LED numbers in the following order:

<img src="images/charmap_segmentnums.jpg" alt="segment numbering" width="150px"><br>
<i>Pixel order within a segment</i>

Let's use Segment 1 in the physical LED numbering image and the LEDs for segment 1 in the array (the second line) to better understand how this works.  Looking at the pixel order within a segment, the first LED (0) is the rightmost LED in the second row from the bottom within the segment.  Overlaying this on the physical LED numbering for Segment 1, we can see that this is LED <i>physical</i> position 20.  So the first element in the array is `{20, }`.  The next LED in the segment is right below, and is in physical LED position 11 `{20, 11, }`. The next two positions are in the same row, but move to the left.  These would be physical positions 10 and 9 `{20, 11, 10, 9,...}`.  This is continued until all 15 LEDs of a segment are defined in the array in the segment pixel order.

So now we have the segments defined.  But how do we overlay an actual character within a segment?

## Mapping Character to the Segment
In the application, each predefined character is created using a 15-bit 'mask' of ones and zeros.

```c
unsigned long letters[] = {
//Partial listing
...
  0b110100010001000, // [30] '>' ascii 62 (greater than)
  0b101111110000100, // [31] '?' ascii 63 (question)
  0b001111111110110, // [32] '@' ascii 64 (at)      
  0b001110101111011, // [33] 'A' ascii 65/96 - alphas
  0b001100011111111, // [34] 'B' ascii 66/98
  0b000001111111110, // [35] 'C' ascii 67/99
  0b000110111111101, // [36] 'D' ascii 68/100
...
```
<i>Partial listing of the 90+ predefined characters. Note that the `0b` prefix simply tells the compiler the following numbers are in binary format.</i>

When we overlay a character on a segment, the `1` indicates to turn an LED `ON` and a `0` means turn that LED `OFF`.  The best way to understand this is through an example.  So let's see how the letter "A" gets drawn in Segment 1.

First, as a recap, we have the physical LEDs for segment 1 in our segment array and our mapping for the letter "A" in the letter array:

```c
{20,11,10,9,22,39,52,69,70,71,50,41,40,51,21}  //segment LED positions

{0b001110101111011}  //letter "A" bitmask
```

When applying the mask to our array, we evaluate the bits starting from the far right (the Least Significant Bit).  So, looking at the first bitmask for "A", we see it has a `1`.  When mapped to the segment, this points to LED 20.  So we'll turn LED 20 on:

<img src="images/charmap_a01.jpg">

The next bitmask is also a `1`, so that means we need to also turn the next LED in the segment list, LED 11, on as well.

<img src="images/charmap_a02.jpg">

The next value in the bitmask is a `0`, which according to the segment map, means LED 10 should be turned OFF.

<img src="images/charmap_a03.jpg">

Continuing through the rest of the bitmap and the segment numbers, we end up with a final mapping that looks like this:

<img src="images/charmap_a04.jpg">&emsp;<img src="images/charmap_a_leds.jpg" width="120px">

While you normally wouldn't use this style of mapping for any of the predefined characters, it does allow you to create your own custom characters or symbols.

For example, using this mask: `101010101010101` will render this non-ASCII character:

<img src="images/charmap_custommap.jpg" width="90px">



>**👓 Helper Functions**<br>If you are using MQTT/API and you just wish to display text or one of the predefined ASCII characters on the display, you do not have to use bitmasks.  Helper functions are available for showing text or a single character in a segment.  See the MQTT and API commands under the [Optional Integration](integrationmain) for a full list of available commands.
{: .note}

## Controlling Individual LEDs
In addition to the helper functions and the custom mapping feature, you can use MQTT/API to control individual LEDs, allowing you to create images, symbols or other displays that can span segments and/or make use of the 'spacer' LED columns.  This would allow you to do creative things like showing a status or progress bar on the display:

<img src="images/override_progressbar.jpg" width="200px"><br>
<i>Example progress bar tracking a 3D printer job</i>

Understanding how the LEDs are controlled and how characters are mapped provides you with many opportunities to pair the MiniClock with an automation system, like Home Assistant, to greatly expand the system's functionality.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/advancedpartition' | relative_url }}" class="btn btn-outline"><- Previous: Partitions and Flashing</a>
  <a href="{{ '/troublemain' | relative_url }}" class="btn btn-purple">Next: Troubleshooting -></a>
</div>