---
layout: default
title: Text Effects
parent: Additional Helpful Info
nav_order: 3
---

# Text Effects
{: .no_toc }

---

<p align="center">
  <img src="images/top_texteffect.jpg" alt="Text effect banner" width="350px">
</p>

## Effect-Related Settings

When displaying one or two text lines in the standard "Text Mode", you can optionally apply a text effect.  There are a variety of text effects available, and some act slightly differently depending on whether one or two lines of text are being shown.

Also, as covered under the [Mode & Active Settings](modes), there are two settings that potentially impact how an effect is applied:

<img src="images/texteffect_activesettings.jpg" alt="Effect Settings" width="300px">

The Row Interval and the Effect Speed also impact how an effect is rendered.  Some effects may only use one or the other and some may use both.  This is indicated in the listing below, but these are the general uses:

<b><u>Row Interval</u></b><br>
Normally only applicable when displaying two lines of text.  This controls how long each text line is shown before switching to the other.  For example, in the above screenshot, `TAKE` will show for two seconds, followed by `MEDS` for two seconds.  The pattern then repeats.

<b><u>Effect Speed</u></b><br>
Controls how fast an effect is applied.  For example, when using the Flashing effect, this controls how rapidly the text flashes.  The effect of the speed setting is also shown in the following list.

>**🔮 Notes on Effect Examples**<br>You can click on any of the examples listed below to see a short animation of the actual effect.  Click again to stop the animation.  Depending on your browser, it may take a couple seconds for the animation to start, and it may start in the middle of the animation cycle so be sure to give it time to fully cycle to see the whole effect in action.<br><br><i>Due to auto-exposure on my camera, the fade effects are not accurately shown in the animation.  Just note that brightness is either increasing or decreasing for these example animations.</i>
{: .important}

## Available Effects

<table>
  <thead>
    <tr>
      <th>Effect</th>
      <th>Text Lines</th>
      <th>Row Interval</th>
      <th>Effect Speed</th>
      <th>Example (click)</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td rowspan="2"><strong>None</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>N/A</td>
      <td>N/A</td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>How long each line is displayed.</td>
      <td>N/A</td>
      <td>N/A</td>
    </tr>
    <tr>
      <td rowspan="2"><strong>Flash</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly the text flashes.</td>
      <td><img src="images/flash_one.jpg" 
        data-swap="images/flash_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>How long each line is displayed</td>
      <td>How rapidly the text flashes.  Each row flashes as many times as possible during its "row interval" period.</td>
      <td><img src="images/flash_two.jpg" 
        data-swap="images/flash_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td rowspan="2"><strong>Flash-Alternate</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly the text flashes. Flashes three times, then pauses briefly before repeating.</td>
      <td><img src="images/flashalt_one.jpg" 
        data-swap="images/flashalt_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>N/A</td>
      <td>How rapidly the text flashes.  Each row flashes three times before switching lines. Row interval is ignored, as each row is displayed until three flashes complete, based on the speed alone.</td>
      <td><img src="images/flashalt_two.jpg" 
        data-swap="images/flashalt_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td rowspan="2"><strong>Appear</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly each character appears.</td>
      <td><img src="images/appear_one.jpg" 
        data-swap="images/appear_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>N/A</td>
      <td>How rapidly each character appears.  Each line remains on the display until all characters are displayed (including blanks).  Then switches to the second line and repeats.</td>
      <td><img src="images/appear_two.jpg" 
        data-swap="images/appear_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td rowspan="2"><strong>Appear-Flash</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly each character appears and then flashes three times.</td>
      <td><img src="images/appearflash_one.jpg" 
        data-swap="images/appearflash_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>N/A</td>
      <td>How rapidly each character appears.  Each line remains on the display until all characters are displayed (including blanks) and then flashes three times.  Then switches to the second line and repeats.</td>
      <td><img src="images/appearflash_two.jpg" 
        data-swap="images/appearflash_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td rowspan="2"><strong>*Fade-In</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly the text fades in from blank to the current LED brightness level in five equal steps. <i>See special note below.</i></td>
      <td><img src="images/fadein_one.jpg" 
        data-swap="images/fadein_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>N/A</td>
      <td>How rapidly the text fades-in.  Each row remains on the display until its fade-in is complete before switching to the other row. Row interval is ignored.</td>
      <td><img src="images/fadein_two.jpg" 
        data-swap="images/fadein_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td rowspan="2"><strong>*Fade-Out</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly the text fades out from the current LED brightness level to blank in five equal steps. <i>See special note below.</i></td>
      <td><img src="images/fadeout_one.jpg" 
        data-swap="images/fadeout_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>N/A</td>
      <td>How rapidly the text fades-out.  Each row remains on the display until its fade-out is complete before switching to the other row. Row interval is ignored.</td>
      <td><img src="images/fadeout_two.jpg" 
        data-swap="images/fadeout_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td rowspan="2"><strong>Rainbow</strong></td>
      <td align="center">1</td>
      <td>N/A</td>
      <td>How rapidly the text colors update</td>
      <td><img src="images/rainbow_one.jpg" 
        data-swap="images/rainbow_one.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
    <tr>
      <td align="center">2</td>
      <td>How long each line is displayed</td>
      <td>How rapidly the text colors update.  Colors will update as many times as possible during its "row interval" period.</td>
      <td><img src="images/rainbow_two.jpg" 
        data-swap="images/rainbow_two.gif" 
        data-state="static" 
        onclick="let temp = this.src; this.src = this.getAttribute('data-swap'); this.setAttribute('data-swap', temp);" 
        width="100" style="cursor: pointer;"></td>
    </tr>
  </tbody>
</table>

<b><u>Fade-In/Out Special Notes</u></b><br>
Both the Fade-In and Fade-Out effects rely on the current active brightness level, either fading in from zero brightness to the current active brightness or fading out from the current active brightness to zero, in five equal steps.

However, if the current brightness level is very low, the incremental changes may not be visible.  It is recommended that you set a minimum brightness level of 20 or above when using either of these effects. 

>**🖼️ Effects Only Applicable when in Text Mode**<br>Effects are not applied, nor are they used, for any text display other than the standard Text Mode.  This means effects are not used for reminder text nor for any text/characters sent via MQTT or the API when in override mode.
{: .note}

<div style="display: flex; justify-content: space-between; align-items: center; margin-top: 40px; border-top: 1px solid #333; padding-top: 20px;">
  <a href="{{ '/textchar' | relative_url }}" class="btn btn-outline"><- Previous: Text Characters & Entry</a>
  <a href="{{ '/battery' | relative_url }}" class="btn btn-purple">Next: Battery-Powered Operation></a>
</div>