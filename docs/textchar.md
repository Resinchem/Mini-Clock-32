---
layout: default
title: Text Characters & Entry
parent: Additional Helpful Info
nav_order: 2
---

# Text Characters and Entry Options
{: .no_toc }

---

<p align="center">
  <img src="images/top_textchar.jpg" alt="Text char banner" width="350px">
</p>

The matrix display only has a total of 75 LEDs.  This is divided into four separate "segments" for showing letters and characters when the system is in normal operating mode.

<img src="images/textchar_segments.jpg" alt="display segments" width="400px">

Note that spacer columns provide some visual separation between the characters, but are also used for displaying things like the degree, the am/pm dot, or as a divider like the colon between hours:minutes when showing the time. But it also means that each character has to be rendered in a tiny 3 x 5 "matrix" of LED pixels. 

<img src="images/textchar_singlemap.jpg" alt="single char" width="75px">

Due to this limitation, some complex characters simply cannot be rendered.  In addition, for the letters A-Z or a-z, there is only one representation on the display.  This means that letters entered are <b><i>CASE INSENSITIVE</i></b>.  Sending the letter "A" or "a" will both render on the display as shown above.

>**⚙️ Override Mode**<br>When using the override mode, you can manually specify your own "mapping" string to draw custom characters or symbols.  You can also individual control each LED, meaning you can draw symbols or images that span multiple segments.  See the advanced topic [Character Mapping](charmap) for information on how to map your own characters to the display.  This page just covers sending text in the "normal" operating modes.
{: .note}

As a general rule, you can submit ASCII characters 32-122 with two exceptions, the dollar symbol (`$`) and the ampersand (`&`).  These are reserved for forcing a leading space to be shown and are used for text alignment, which is covered below.

<img src="images/textchar_asciichart.jpg" alt="ASCII chart" width="200px">

>**👉 Letters are CASE-INSENSITIVE**<br>Remember, letters are case-insensitive.  Entering a uppercase "A" _(ASCII 65)_ or a lowercase "a" _(ASCII 97)_ will render exactly the same on the display.
{: .important}

## Blank Spaces and Text Aligment

An issue with most programming languages is that leading spaces in a string are automatically dropped.  This firmware is no exception!  If you try to send a blank space in front of a two-character string like this:<br> "&emsp;UP"<br>The leading space gets removed and only the "UP" is rendered on the display.  And by default, all text is left-justified.  So, how can you take something like this 2-character string and center-align or even right-align it on the display?

Well, remember those two "special" characters (`&` and `$`) that could not be rendered on the display? We'll use those to "force" a space in the character string.  This allows you to control alignment for text strings that are less than four characters long.  For these examples, we'll use the two-character string "UP" (<i>These alignment examples were brought to you by the letters U and P</i>).

### Left-Alignment

This is the default.  You do not need to include any special 'trailing blanks' as the system will automatically use blanks to pad the end of any character string of less than four characters.

Example Text Entry:&emsp;<b>`UP`</b>

<img src="images/textchar_alignleft.jpg" alt="align left" width="125px">

Again, we <i>could</i> add two forced blanks to the end of the string (e.g. `UP&&`), but this is unnecessary and not needed since the blanks at the end of the string are assumed.

### Center-Alignment

For a two-character string, we just need to "force" the first character to be a blank.  We can use one of the special reserved characters for this.

Example Text Entry:&emsp;<b>`&UP`</b>

<img src="images/textchar_aligncenter.jpg" alt="align center" width="125px">

The system renders the special `&` character in the left-most segment as a blank, forcing the next two characters to the right.

### Right-Alignment

For a two-character string, to force it to be right-aligned, we just add two 'special' characters at the start of the string:

Example Text Entry:&emsp;<b>`$$UP`</b>

<img src="images/textchar_alignright.jpg" alt="align right" width="125px">

Notice that for this example, I used the alternate dollar symbol (`$`) instead of the ampersand (`&`) for the "spacer".  I could have just as easily entered `&&UP` and it would have rendered exactly the same on the display. With the API exception noted below, you can freely substitute either symbol as a "forced space" in your text strings.

### Embedded Spaces

While technically not an 'alignment' issue, how do you handle a space embedded in the middle of a text string?  Well, embedded spaces (<i>ASCII 32</i>) are maintained and rendered properly as a blank.  So you can just insert a normal blank or use one of the special characters.

Example Text Entry:&emsp;<b>`U P`</b> _or_ `U&P`

<img src="images/textchar_alignspace.jpg" alt="align right" width="125px">

>**⚠️ Special Note for API Use**<br> While the web application and MQTT can use either the ampersand (`&`) or the dollar sign (`$`) for a special "space" character, the ampersand has special meaning in a URL.  So when using the API to send text to the display (normal or override modes), you _**must**_ use the dollar sign (`$`) as a spacer for any text values sent.  If you use the ampersand, your command will likely fail.
{: .important}

Next we'll take a detailed look at the effects that can be applied to your text displays.

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/numvar' | relative_url }}" class="btn btn-outline"><- Previous: Numeric Value Mappings</a>
  <a href="{{ '/texteffect' | relative_url }}" class="btn btn-purple">Next: Text Effects -></a>
</div>

