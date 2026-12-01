//v0.40
// Literal strings
// =================
//  STANDARD FOOTER
// =================
const char *html_footer = R"literal(
  <footer>
    <br>&copy;2026 by Resinchem Tech. All rights reserved. Documentation, source and license available on <a href="https://github.com/Resinchem/Mini-Clock-32" target="_blank">Github</a>.
  </footer>
  </body>
  </html>
)literal";

// ===================
//   ONBOARDING PAGE
// ===================
const char *onboard = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*VAR_APP_NAME* Onboarding</title>
      <style>
        body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
      </style>
  </head>
  <body>
    <h1>*VAR_APP_NAME* Onboarding</h1>
    Version: *VAR_CURRENT_VER* <br><br>
    Please enter your WiFi information below. These are CASE-SENSITIVE and limited to 64 characters each.<br><br>
    <form method="post" enctype="application/x-www-form-urlencoded" action="/onboard">
      <table>
        <tr>
        <td><label for="ssid">SSID:</label></td>
        <td><input type="text" name="ssid" maxlength="64" value="*SSID*" required></td>
        </tr>
        <tr>
        <td><label for="wifipw">Password:</label></td>
        <td><input type="password" name="wifipw" maxlength="64" value="*WIFIPW*"></td>
        </tr>
      </table><br>
      <b>Device Name: </b>Please give this device a unique name from all other devices on your network, including other installs of *VAR_APP_NAME*. 
      This will be used to set the WiFi and OTA hostnames.<br><br>
      A maximum of 16 alphanumeric (a-z, A-Z, 0-9, -) or hyphen characters, no spaces:
      <table>
        <tr>
        <td><label for="devicename">Device Name:</label></td>
        <td><input type="text" name="devicename" maxlength="16" value="*DEVICENAME*" required></td>
        </tr>
      </table>  
      <br><br>
      <input type="submit" value="Submit">
    </form>
  </body></html>
)literal";

// -------------------
//  Post Onboard Page 
// ------------------- 
const char *onboardpost = R"literal(
<!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0"> 
    <title>*VAR_APP_NAME* Connection Status</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; color: #000000; padding: 20px; line-height: 1.4; }
      .card { background: white; padding: 20px; border-radius: 8px; box-shadow: 0 4px 6px rgba(0,0,0,0.1); max-width: 500px; margin: auto; text-align: center; }
      .status { font-weight: bold; padding: 4px 8px; border-radius: 4px; display: inline-block; margin: 10px 0; }
      .pending { background-color: #ffeeba; color: #856404; }
      .success { background-color: #d4edda; color: #155724; }
      .failed { background-color: #f8d7da; color: #721c24; }
      .btn { text-align: center; background-color:#ADC6C7; font-size: 14px; font-weight: bold; border-radius: 8px; padding: 12px 24px; border: none; cursor: pointer; margin-top: 20px; text-decoration: none; display: inline-block; color: black; }
      .warning-box { margin-top: 15px; padding: 12px; border: 1px dashed #666; background-color: #f9f9f9; border-radius: 6px; font-size: 13px; text-align: left; }
      .info-list { text-align: left; margin: 15px auto; max-width: 320px; font-size: 14px; background: #f5f5f5; padding: 10px; border-radius: 4px; display: none; }
    </style>
  </head>
  <body>
    <div class="card">
      <h3 id="main-title">Onboarding Progress</h3>
      <p id="main-desc">The controller is currently attempting to authenticate and join your local Wi-Fi network. This process may take up to <b>2 minutes</b>! Please wait...</p>
      <div>
        Connection Status: <span id="conn-status" class="status pending">PENDING</span>
      </div>
      <div id="info-display" class="info-list">
        Network SSID: <strong><span id="res-ssid">-</span></strong><br>
        Assigned IP: <strong><span id="res-ip">0.0.0.0</span></strong>
      </div>
      <div id="msg-box" class="warning-box">
        <strong>Notice:</strong> Do not close this browser window or reset your device. Your phone may briefly disconnect from the configuration hotspot while the radio negotiates its connection channel.
      </div>
       <div id="action-area"></div>
    </div>
    <script>
      var pollCount = 0;
      var targetDevice = '*DEVICE_NAME*';
      function runStatusPoll() {
        pollCount++;
        fetch('/onboard-status')
          .then(response => response.json())
          .then(data => handleResponse(data))
          .catch(err => {
            fetch('http://' + targetDevice + '.local/onboard-status')
              .then(res => res.json())
              .then(data => handleResponse(data))
              .catch(e => {
                if (pollCount < 30) {
                  setTimeout(runStatusPoll, 2000);
                } else {
                  document.getElementById('conn-status').innerText = 'TIMEOUT / DISCONNECTED';
                  document.getElementById('conn-status').className = 'status failed';
                  document.getElementById('main-desc').innerText = 'Lost link tracking to the setup host. Please re-verify your network configurations.';
                  document.getElementById('msg-box').innerHTML = '<strong>Connection Timeout:</strong> The controller timed out trying to connect. The setup hotspot has been restarted automatically.';
                  document.getElementById('action-area').innerHTML = '<input type="button" class="btn" value="Try Again" onclick="location.href=\'/\';">';
                }
              });
          });
      }
      function handleResponse(data) {
        if (data.status === 'success') {
          document.getElementById('main-title').innerText = 'Successfully Connected!';
          document.getElementById('main-desc').innerText = 'Onboarding complete! The settings have been processed successfully.';
          document.getElementById('conn-status').innerText = 'SUCCESSFUL';
          document.getElementById('conn-status').className = 'status success';
          document.getElementById('res-ssid').innerText = data.ssid || '*SSID*';
          document.getElementById('res-ip').innerText = data.ip;
          document.getElementById('info-display').style.display = 'block';
          document.getElementById('msg-box').innerHTML = '<strong>Onboarding Complete:</strong> The device profile is locked in and the controller is rebooting. Once your phone reconnects to normal wifi, you can visit the web interface by using the button below or entering the IP address in any browser on the same WiFi network.';
          document.getElementById('action-area').innerHTML = '<a class="btn" href="http://' + data.ip + '">Visit Device</a>';
        } 
        else if (data.status === 'failed') {
          document.getElementById('main-title').innerText = 'Connection Failed';
          document.getElementById('main-desc').innerText = 'The controller was unable to connect to your access point router.';
          document.getElementById('conn-status').innerText = 'FAILED';
          document.getElementById('conn-status').className = 'status failed';
          document.getElementById('msg-box').innerHTML = '<strong>Authentication Failure:</strong> Verify that your SSID and password entries match exactly. Both variables are strictly case-sensitive.';
          document.getElementById('action-area').innerHTML = '<input type="button" class="btn" value="Try Again" onclick="location.href=\'/\';">';
        } 
        else {
          if (pollCount < 30) setTimeout(runStatusPoll, 2000);
        }
      }
      setTimeout(runStatusPoll, 2000);
    </script>
  </body>
  </html>
)literal";

// ====================
//    MAIN APP PAGE
// ====================
const char *mainpage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Main Page</title>
      <style>
        body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
      </style>
  </head>
    <body>
    <H1>*VAR_APP_NAME* Main Page</H1>
    Firmware Version: *VAR_CURRENT_VER*<br><br>
    <table border="1">
      <tr><td style="padding-left: 5px; padding-right: 5px;">Device Name:</td>
          <td style="padding-left: 5px; padding-right: 5px; color:#016200;">*DEVICENAME*</td></tr>
      <tr><td style="padding-left: 5px; padding-right: 5px;">WiFi Network:</td>
          <td id="ssidname" style="padding-left: 5px; padding-right: 5px; color:#016200;">*SSID*</td></tr>
      <tr><td style="padding-left: 5px; padding-right: 5px;">MAC Address:</td>
          <td style="padding-left: 5px; padding-right: 5px; color:#016200;">*MACADDR*</td></tr>
      <tr><td style="padding-left: 5px; padding-right: 5px;">IP Address:</td>
          <td style="padding-left: 5px; padding-right: 5px; color:#016200;">*IPADDR*</td></tr>
    </table>
    <h2>Active Mode and Controls</h2>
    <div id="overridebanner" style="display: none; width: 50%; background-color: #fff3cd; color: #856404; padding: 5px; border: 1px solid #ffeeba; border-radius: 8px; text-align: left; margin-bottom: 20px;">
      <h2>System Override Active</h2>
      <p>The display is currently being controlled by an external system (e.g., Home Assistant). Local controls are temporarily paused.</p>
      <button type="button" id="override" name="override" onclick="handleAction('global', 'command', 'clearoverride')" 
              style="font-size: 16px; border-radius: 8px; width: 160px; height: 40px; background-color: #f8d7da; color: #721c24;">
        Disable Override
      </button>
    </div>
    <form id="frmglobal">
      <table border="0">
        <tr>
          <td><button type="button" id="btnpower" id="btnpower" style="font-size: 16px; border-radius: 8px; width: 120px; height: 40px; 
                background-color: #63f542;" onclick="handleAction('global', 'command', 'power')">Power: On</button></td>
          <td>&emsp;Brightness:</td>
          <td><input type="range" id="brightness" name="brightness" min="0" max="255" step="1" title="Set brightness level when system is active" value="64" 
                style="width: 100%;" oninput="document.getElementById('brightnessval').textContent = (this.value < 3) ? this.value + ' (Warning: LEDs may not illuminate)' : this.value"
                oninput="document.getElementById('brightnessval').textContent = (this.value < 3) ? this.value + ' (Warning: LEDs may not illuminate)' : this.value"
                onchange="handleAction('global', 'apply')">              
                </td>
          <td>&nbsp;<span id="brightnessval" name="brightnessval" style="color: indigo; font-weight: bold;">64</span></td>
        </tr>      
      </table>
    </form><br>
    <div id="reminderBanner" style="display: none; max-width: 500px; background-color: #ffcccc; border: 1px solid #ff0000; border-radius: 8px; padding: 15px; margin-bottom: 20px; text-align: left;">
      <h2 id="remindtitle" style="margin-top: 0; color: #cc0000; margin-bottom: 15px;">&#x23F0; Active Reminder</h2>
      <button type="button" class="btn" style="background-color: #ff4444; color: white; padding: 10px 20px; font-size: 16px; margin-right: 10px; border-radius: 5px; cursor: pointer; border: none;" onclick="handleAction('global', 'command', 'rem_dismiss')">Dismiss</button>
      <button type="button" id="btnMuteReminder" class="btn" style="background-color: #ffaa00; color: white; padding: 10px 20px; font-size: 16px; border-radius: 5px; cursor: pointer; border: none;" onclick="handleAction('global', 'command', 'rem_mute')">Mute Audio</button>
    </div>
    <table id="modebuttons" style="border: none;">
      <tr>
        <td><button type="button" id="btnclock" name="btnclock" style="font-size: 16px; background-color: #f3fa70; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(0)">Clock</button></td>
        <td><button type="button" id="btndate" name="btndate" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(1)">Date</button></td>
        <td><button type="button" id="btntemp" name="btntemp" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(2)">Temperature</button></td>
        <td><button type="button" id="btncount" name="btncount" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(3)">Countdown</button></td>
      </tr><tr>
        <td><button type="button" id="btnscore" name="btnscore" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(4)">Scoreboard</button></td>
        <td><button type="button" id="btntext" name="btntext" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(5)">Text Display</button></td>
        <td><button type="button" id="btndualdate" name="btndualdate" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(6)">Time & Date</button></td>
        <td><button type="button" id="btndualtemp" name="btndualtemp" style="font-size: 16px; background-color: #d6c9d6; text-align: center; 
              border-radius: 8px; width: 120px; height: 35px;" onclick="switchMode(7)">Time & Temp</button></td>
      </tr>
    </table>
    <form id="frmclock" method="POST">
      <table style="border: none;">
        <tr>
          <td><h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Active Clock Settings</h3></td>
          <td><div style="margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">&emsp;
            <a id="clockresync" href="javascript:void(0);" onclick="handleAction('clock', 'resync');">Resync...</a></div></td>
        </tr>
      </table>
      <table style="border: none">
        <tr>
          <td>Time Format:</td>
          <td style="padding-bottom: 5px;">
            <input type="radio" id="12hr" name="hourformat" value="12" onchange="hourDispChanged()">12-hour&nbsp;
            <input type="radio" id="24hr" name="hourformat" value="24" onchange="hourDispChanged()">24-hour</td>
          <td style="padding-bottom: 5px;"><span id="hourfmtmsg" name="hourfmtmsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Time Color:</td>
          <td><input type="color" id="clockcolor" name="clockcolor" style="width: 80px;" value="#00ff00"></td>
          <td><span id="clockcolormsg" style="color: red;">&nbsp;</span></td>
        </tr>
        <tr id="ampmindictor">
          <td>AM/PM Indicator:</td>
          <td colspan="2">
            <input type="checkbox" id="ampmind" name="ampmind"
              style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                    #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;">
            <span id="ampmindmsg" style="color: #0000ff;">&nbsp;Only available for 12-hour format</span></td>
        </tr><tr>
          <td>PM Indicator Color:</td>
          <td><input type="color" id="pmdotcolor" name="pmdotcolor" style="width: 80px;" value="#0000ff"></td>
          <td><span id="pmdotcolormsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table><br>
      <input type="hidden" id="ampmindval" name="ampmindval" value="0">
      <button type="button" id="colordfltbtn" name="colordfltbtn" value="clockdfltbtn" title="Load last default/boot settings"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('clock', 'defaults')">Load Defaults</button>&ensp;
      <button type="button" id="colorapplybtn" name="colorapplybtn" value="clockapplybtn" title="Make current settings Active"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('clock', 'apply')">Apply</button>&ensp;
      <button type="submit" id="colorsavebtn" name="colorsavetbtn" value="clocksavebtn" title="Save current settings as new defaults"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#faadb7;"
              formaction="/mainsave?form=clock" onclick="return confirmMainSave()">Set as Defaults</button><br>
      <span id="clockactivemsg" style="display: inline-block; margin-top: 10px; color: crimson;">&nbsp;</span>
    </form>
    <form id="frmdate" method="POST" style="display: none;">
      <table style="border: none;">
        <tr>
          <td><h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Active Date Settings</h3></td>
          <td><div style="margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">&emsp;
            <a id="dateresync" href="javascript:void(0);" onclick="handleAction('date', 'resync');">Resync...</a></div></td>
        </tr>
      </table>
      <table style="border: none">
        <tr>
          <td>Date Format:</td>
          <td style="padding-bottom: 5px;">
            <input type="radio" id="monthday" name="dateformat" value="0">MM&bull;DD&ensp;
            <input type="radio" id="daymonth" name="dateformat" value="1">DD&bull;MM</td>
          <td style="padding-bottom: 5px;"><span id="datefmtmsg" name="datefmtmsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Date Month Color:</td>
          <td><input type="color" id="datemocolor" name="datemocolor" style="width: 80px;" value="#00ffff"></td>
          <td><span id="datemomsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Date Day Color:</td>
          <td><input type="color" id="datedaycolor" name="datedaycolor" style="width: 80px;" value="#ff00ff"></td>
          <td><span id="datedaymsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table><br>
      <button type="button" id="datedfltbtn" name="datedfltbtn" value="datedfltbtn" title="Load last default/boot settings"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('date', 'defaults')">Load Defaults</button>&ensp;
      <button type="button" id="dateapplybtn" name="dateapplybtn" value="dateapplybtn" title="Make current settings Active"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('date', 'apply')">Apply</button>&ensp;
      <button type="submit" id="datesavebtn" name="datesavetbtn" value="datesavebtn" title="Save current settings as new defaults"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#faadb7;"
              formaction ="/mainsave?form=date" onclick="return confirmMainSave()">Set as Defaults</button><br>
      <span id="dateactivemsg" style="display: inline-block; margin-top: 10px; color: crimson;">&nbsp;</span>
    </form>
    <form id="frmtemp" method="POST" style="display: none;">
      <table style="border: none;">
        <tr>
          <td><h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Active Temperature Settings</h3></td>
          <td><div style="margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">&emsp;
            <a id="tempresync" href="javascript:void(0);" onclick="handleAction('temp', 'resync');">Resync...</a></div></td>
        </tr>
      </table>
      <table style="border: none;">
        <tr>
          <td>Units:</td>
          <td><input type="radio" id="tempf" name="tempsymbol" value="13">Fahrenheit&ensp;
              <input type="radio" id="tempc" name="tempsymbol" value="12">Celsius</td>
          <td><span id="tempsymmsg" name="tempsymmsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Display:</td>
          <td><input type="radio" id="tempdual" name="tempdisplay" value="0">Dual&ensp;
              <input type="radio" id="tempext" name="tempdisplay" value="1">Outdoor Only&ensp;
              <input type="radio" id="tempint" name="tempdisplay" value="2">Indoor Only</td>
          <td><span id="tempdispmsg" name="tempdispmsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table>
      <table style="border: none;">  
        <tr>
          <td>Indoor Temp Color:&ensp;</td>
          <td><input type="color" id="tempintcolor" name="tempintcolor" style="width: 80px;" value="#00ffff"></td>
          <td><span id="tempintcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Outdoor Temp Color:</td>
          <td><input type="color" id="tempextcolor" name="tempextcolor" style="width: 80px;" value="#ff00ff"></td>
          <td><span id="tempextcolormsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table><br>
      <button type="button" id="tempdfltbtn" name="tempfltbtn" value="datedfltbtn" title="Load last default/boot settings"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('temp', 'defaults')">Load Defaults</button>&ensp;
      <button type="button" id="tempapplybtn" name="tempapplybtn" value="tempapplybtn" title="Make current settings Active"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('temp', 'apply')">Apply</button>&ensp;
      <button type="submit" id="tempsavebtn" name="tempsavetbtn" value="tempsavebtn" title="Save current settings as new defaults"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#faadb7;"
              formaction ="/mainsave?form=temp" onclick="return confirmMainSave()">Set as Defaults</button><br>
      <span id="tempactivemsg" style="display: inline-block; margin-top: 10px; color: crimson;">&nbsp;</span>
    </form>
    <form id="frmcount" method="POST" style="display: none;">
      <table style="border: none;">
        <tr>
          <td><h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Active Countdown Timer Settings</h3></td>
          <td><div style="margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">&emsp;
            <a id="countresync" href="javascript:void(0);" onclick="handleAction('count', 'resync');">Resync...</a></div></td>
        </tr>
      </table>
      <table style="border: none;">
        <tr>
          <td>Starting Time:</td>
          <td><input type="text" id="countmin" name="countmin" inputmode="numeric" pattern="[0-9]*" style="width: 38px; text-align: right;" value="0" 
                onchange="formatTimeField(this, 0, 99)" onblur="formatTimeField(this, 0, 99)">:</td>
          <td><input type="text" id="countsec" name="countsec" inputmode="numeric" pattern="[0-9]*" style="width: 38px;" value="0"
                onchange="formatTimeField(this, 0, 59)" onblur="formatTimeField(this, 0, 59)"></td>
          <td><span id="countmsg"style="color: #000088;">&nbsp;(min:sec)</span></td>
        </tr><tr>
          <td colspan="4" style="text-align: center; padding-top: 10px; padding-bottom: 15px;">
              <button type="button" id="countstartbtn" name="countstartbtn" value="countstartbtn" style="background-color: #04AA6D; 
                color:white; text-align: center; font-size: 16px; border-radius: 12px; width: 110px; height: 35px;"
                onclick="countStart()">Start Timer</button>&nbsp;
              <button type="button" id="countresetbtn" name="countresetbtn" value="countresetbtn" style="background-color: #e0df80; 
                color: black; text-align: center; font-size: 16px; border-radius: 12px; width: 110px; height: 35px;"
                onclick="countReset()">Reset Timer</button></td>
        </tr>
      </table>
      <table style="border: none;">
        <tr>
          <td>Sound Buzzer:</td>
          <td><input type="checkbox" id="countbuzzer" name="countbuzzer" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; 
                 background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1; border-radius: 20px; cursor: pointer; 
                 outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="countbuzzermsg"style="color: #000088;">&nbsp;Buzzer will sound at end of countdown</span></td> 
        </tr>
      <table>
        <tr style="padding-bottom: 15px;">
          <td>Buzzer Duration:</td>
          <td><input type="number" id="buzzerdur" name="buzzerdur" min="0" max="5" step="1" style="width: 30px;" value="0">&nbsp;seconds (0-5)</td>
          <td><button type="button" id="buzztestbtn" name="buzztestbtn" value="buzztestbtn" style="background-color: #ADC6C7; 
                color:black; border-radius: 12px; font-size: 16px; height: 30px; width: 85px;" onclick="buzzTest()">&nbsp;Test&nbsp;
                </button></td>
          <td><span id="buzzerdurmsg" style="color: #ff0000;">&nbsp;</td>
        </tr>
      </table>
      <table style="border: none;">
        <tr>
          <td>Paused Color:</td>
          <td><input type="color" id="countpausedcolor" name="countpausedcolor" style="width: 80px;" value="#ff8000"></td>
          <td><span id="countpausedcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Running Color:</td>
          <td><input type="color" id="countcolor" name="countcolor" style="width: 80px;" value="#00ff00"></td>
          <td><span id="countcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Final Min Color:</td>
          <td><input type="color" id="countfinalmincolor" name="countfinalmincolor" style="width: 80px;" value="#ff0000"></td>
          <td><span id="countfinalmincolormsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table><br>
      <input type="hidden" id="countbuzzerval" name="countbuzzerval" value="0">
      <button type="button" id="countdfltbtn" name="countdfltbtn" value="countdfltbtn" title="Load last default/boot settings"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('count', 'defaults')">Load Defaults</button>&ensp;
      <button type="button" id="countapplybtn" name="countapplybtn" value="countapplybtn" title="Make current settings Active"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('count', 'apply')">Apply</button>&ensp;
      <button type="submit" id="countsavebtn" name="countsavetbtn" value="countsavebtn" title="Save current settings as new defaults"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#faadb7;"
              formaction ="/mainsave?form=count" onclick="return confirmMainSave()">Set as Defaults</button><br>
      <span id="countactivemsg" style="display: inline-block; margin-top: 10px; color: crimson;">&nbsp;</span>
    </form>
    <form id="frmscore" method="POST" style="display: none;">
      <table style="border: none;">
        <tr>
          <td><h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Active Scoreboard Settings</h3></td>
          <td><div style="margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">&emsp;
            <a id="scoreresync" href="javascript:void(0);" onclick="handleAction('score', 'resync');">Resync...</a></div></td>
        </tr>
      </table>
      <table style="border: none;">
        <tr style="text-align: center;">
          <td style="text-align: center;">&ensp;Left Score&ensp;</td>
          <td style="text-align: center;">&ensp;Right Score&ensp;</td>
          <td>&nbsp;</td>
        </tr><tr style="text-align: center;">
          <td style="text-align: center;"><input type="number" id="scoreleft" name="scoreleft" min="0" max="99" step="1" style="width: 38px; text-align: center;" value="0"></td> 
          <td style="text-align: center;"><input type="number" id="scoreright" name="scoreright" min="0" max="99" step="1" style="width: 38px; text-align: center;" value="0"></td> 
          <td><span id="scoremsg" style="color: red">&nbsp;</span></td>
        </tr><tr>
          <td style="text-align: center;">&ensp;
            <button type="button" id="scoreleftzerobtn" name="scoreleftzerobtn" value="scoreleftzerobtn" style="font-size: 16px; background-color: #d6c9d6; 
              text-align: center; width: 40px;" onclick="scoreZero(0)">0</button>
            <button type="button" id="scoreleftplusbtn" name="scoreleftplusbtn" value="scoreleftplusbtn" style="font-size: 16px; background-color: #d6c9d6; 
              text-align: center; width: 40px;" onclick="scorePlus(0)">+</button>
            <button type="button" id="scoreleftminusbtn" name="scoreleftminusbtn" value="scoreleftminusbtn" style="font-size: 16px; background-color: #d6c9d6; 
              text-align: center; width: 40px;" onclick="scoreMinus(0)">-</button>&ensp;
          </td>
          <td style="text-align: center;">&ensp;
            <button type="button" id="scorerightzerobtn" name="scorerightzerobtn" value="scorerightzerobtn" style="font-size: 16px; background-color: #d6c9d6; 
              text-align: center; width: 40px;" onclick="scoreZero(1)">0</button>
            <button type="button" id="scorerightplusbtn" name="scorerightplusbtn" value="scorerightplusbtn" style="font-size: 16px; background-color: #d6c9d6; 
              text-align: center; width: 40px;" onclick="scorePlus(1)">+</button>
            <button type="button" id="scorerightminusbtn" name="scorerightminusbtn" value="scorerightminusbtn" style="font-size: 16px; background-color: #d6c9d6; 
              text-align: center; width: 40px;" onclick="scoreMinus(1)">-</button>&ensp;
          </td>
          <td><span id="scorebtnmsg" style="color: red">&nbsp;</span></td>
        </tr><tr>
          <td style="text-align: center; padding-top: 12px;">Color</td>
          <td style="text-align: center; padding-top: 12px;">Color</td>
          <td>&nbsp;</td>
        </tr><tr>
          <td style="text-align: center;">&ensp;
            <input type="color" id="scoreleftcolor" name="scoreleftcolor" style="width: 100px;" value="#ff0000">&ensp;
          </td><td style="text-align: center;">&ensp;
            <input type="color" id="scorerightcolor" name="scorerightcolor" style="width: 100px;" value="#00ff00">&ensp;
          </td>
          <td>&nbsp;</td>
        </tr>
      </table><br>
      <span style="color: #000088;"><i>'Set as Defaults' only applies to colors, not current scores!</i></span><br>
      <button type="button" id="scoredfltbtn" name="scoredfltbtn" value="scoredfltbtn" title="Load last default/boot settings"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('score', 'defaults')">Load Defaults</button>&ensp;
      <button type="button" id="scoreapplybtn" name="scoreapplybtn" value="scoreapplybtn" title="Make current settings Active"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('score', 'apply')">Apply</button>&ensp;
      <button type="submit" id="scoresavebtn" name="scoresavetbtn" value="scoresavebtn" title="Save current settings as new defaults"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#faadb7;"
              formaction ="/mainsave?form=score" onclick="return confirmMainSave()">Set as Defaults</button><br>
      <span id="scoreactivemsg" style="display: inline-block; margin-top: 10px; color: crimson;">&nbsp;</span>
    </form>
    <form id="frmtext" method="POST" style="display: none;">
      <table style="border: none;">
        <tr>
          <td><h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Active Text Settings</h3></td>
          <td><div style="margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">&emsp;
            <a id="textresync" href="javascript:void(0);" onclick="handleAction('text', 'resync');">Resync...</a></div></td>
        </tr>
      </table>
      <table style="border: none;">
        <tr style="text-align: center;">
          <td style="text-align: center;">&ensp;Text 1&ensp;</td>
          <td style="text-align: center;">&ensp;Text 2&ensp;</td>
          <td>&nbsp;</td>
        </tr><tr style="text-align: center;">
          <td><input type="text" id="textone" name="textone" maxlength="4" style="width: 60px;" oninput="filterAsciiText(this)"></td>
          <td><input type="text" id="texttwo" name="texttwo" maxlength="4" style="width: 60px;" oninput="filterAsciiText(this)"></td>
          <td><span id="textvalmsg" style="color: red">&nbsp;</span></td>
        </tr><tr>
          <td style="text-align: center;">Color</td>
          <td style="text-align: center;">Color</td>
          <td>&nbsp;</td>
        </tr><tr>
          <td style="text-align: center;">&ensp;
            <input type="color" id="textonecolor" name="textonecolor" style="width: 100px;" value="#ff0000">&ensp;
          </td><td style="text-align: center;">&ensp;
            <input type="color" id="texttwocolor" name="texttwocolor" style="width: 100px;" value="#00ff00">&ensp;
          </td>
          <td><span id="textcolormsg" style="color: red">&nbsp;</span></td>        
        </tr>
      </table>
      <table style="border: none;">
        <tr>
          <td>Row Interval:</td>
          <td><input type="range" id="textrowint" name="textrowint" min="1" max="10" step="1" title="Set speed of alternating text rows" value="1" 
              style="width: 100%;" oninput="document.getElementById('textrowintval').textContent = (this.value < 2) ? this.value + ' second' : this.value + ' seconds'"></td>
          <td>&nbsp;<span id="textrowintval" name="textrowintval" style="color: indigo;">1</span></td>
        </tr><tr>
          <td>Text Effect:</td>
          <td><select id="texteffect" name="texteffect"></select></td>
          <td><span id="texteffectmsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Effect Speed:</td>
          <td><input type="range" id="textspeed" name="textspeed" min="1" max="10" step="1" title="Set speed for selected effect" value="5" 
                style="width: 100%;" oninput="document.getElementById('textspeedval').textContent = this.value"></td>
          <td>&nbsp;<span id="textspeedval" name="textspeedval" style="color: indigo; font-weight: bold;">5</span></td> 
        </tr>
      </table><br>
      <button type="button" id="textdfltbtn" name="textdfltbtn" value="textdfltbtn" title="Load last default/boot settings"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('text', 'defaults')">Load Defaults</button>&ensp;
      <button type="button" id="textapplybtn" name="textapplybtn" value="textapplybtn" title="Make current settings Active"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#a4f086;" 
              onclick="handleAction('text', 'apply')">Apply</button>&ensp;
      <button type="submit" id="textsavebtn" name="textsavetbtn" value="textsavebtn" title="Save current settings as new defaults"
              style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 35px; background-color:#faadb7;"
              formaction ="/mainsave?form=text" onclick="return confirmMainSave()">Set as Defaults</button><br>
      <span id="textactivemsg" style="display: inline-block; margin-top: 10px; color: crimson;">&nbsp;</span>
    </form>
    <form id="frmdualdate">
      <h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Time & Date Settings</h3></td>
      <ul>
        <li>Change time/temp display via the Clock or Date Modes above</li>
        <li>Change the cycle times under <a href="/display">Startup Settings</a></li>
      </ul>
    </form>
    <form id="frmdualtemp">
      <h3 style="text-decoration: underline; margin-top: 12px; margin-bottom: 8px; vertical-align: bottom;">Time & Temperature Settings</h3></td>
      <ul>
        <li>Change time/temp display via the Clock or Temperature Modes above</li>
        <li>Change the cycle times under <a href="/display">Startup Settings</a></li>
      </ul>
    </form>
    <h2>System Configuration</h2>
    <table border=1 cellpadding="5px">
      <tr>
        <td><button type="button" id="btnsystem" name="btnsystem" 
            style="text-align: center; font-size: 14px; border-radius: 8px; width: 140px; height: 30px; background-color:#ADC6C7;" 
            onclick="location.href = './system';">Hardware Settings</button></td>
        <td>GPIO pins, Number of LEDs, Sensors, Buttons, etc.</td>
      </tr><tr>
        <td><button type="button" id="btntime" name="btntime" 
            style="text-align: center; font-size: 14px; border-radius: 8px; width: 140px; height: 30px; background-color:#ADC6C7;" 
            onclick="location.href = './timetemp';">Time & Temp Setup</button></td>
        <td>Configure Time, Date and Temperature Options</td>
      </tr><tr>
        <td><button type="button" id="btnsettings" name="btnsettings" 
            style="text-align: center; font-size: 14px; border-radius: 8px; width: 140px; height: 30px; background-color:#ADC6C7;" 
            onclick="location.href = './display';">Startup Settings</button></td>
        <td>Modes, Brightness, Colors, Starting Values, more...</td>
      </tr><tr>
        <td><button type="button" id="btnreminder" name="btnreminder" 
            style="text-align: center; font-size: 14px; border-radius: 8px; width: 140px; height: 30px; background-color:#ADC6C7;" 
            onclick="location.href = './reminders';">Reminder Setup</button></td>
        <td>Configure and Enable/Disable Reminders</td>
      </tr><tr>
        <td><button type="button" id="btnintegrate" name="btnintegrate" 
            style="text-align: center; font-size: 14px; border-radius: 8px; width: 140px; height: 30px; background-color:#ADC6C7;" 
            onclick="location.href = './integrations';">Integrations</button></td>
        <td>MQTT Setup, Home Assistant Discovery (<i>Optional</i>)</td>
      </tr>
    </table>
    <br><br>
    <h2 style="margin-top: -10px;">Controller Commands</h2>
    <table border="1" cellpadding="5px">
      <tr>
        <td><button type="button" id="btnrestart" style="text-align: center; background-color:#e0df80; font-size: 14px; border-radius: 8px; width: 140px; height: 28px;" 
              onclick="confirmRestart()">Restart</button></td>
        <td>This will reboot the <i><b>*DEVICENAME*</b></i> controller and reload default boot values.</td>
      </tr><tr>
        <td><button type="button" id="btnupdate" style="text-align: center; background-color:#e0df80; font-size: 14px; border-radius: 8px; width: 140px; height: 28px;"
              onclick="location.href = './firmwareupdate';">Firmware Upgrade</button></td>
        <td>Upload and apply new firmware from a local compiled .bin file.</td>
      </tr><tr>
        <td><button type="button" id="btnotamode" style="text-align: center; background-color:#e0df80; font-size: 14px; border-radius: 8px; width: 140px; height: 28px;"
              onclick="location.href = './otaupdate';">Arudino OTA</button></td>
        <td><span id="otabtnmsg">Put system in Arduino OTA mode for approx. 20 seconds to flash modified firmware from IDE.</span></td>
      </tr><tr>
        <td><button type="button" id="btnconfigdump" style="text-align: center; background-color:#e0df80; font-size: 14px; border-radius: 8px; width: 140px; height: 28px;"
              onclick="location.href = './configdump';">Config Dump</button></td>
        <td>See contents of the saved configuration file (config.json).</td>
      </tr><tr>
        <td><button type="button" id="btninfo" style="text-align: center; background-color:#e0df80; font-size: 14px; border-radius: 8px; width: 140px; height: 28px;"
              onclick="location.href = './info';">System Info</button></td>
        <td>Plain text output of system settings, default and active variables.</td>
      </tr><tr>
        <td><button type="button" id="btnreset" style="text-align: center; background-color: #fa0f2e; color: #ffffff; font-size: 14px; border-radius: 8px; width: 140px; height: 28px;" 
              onclick="confirmReset()">RESET ALL</button></td>
        <td><b><font color=red>WARNING</font></b>: This will clear all settings, including WiFi, on the <i><b>*DEVICENAME*</b></i> controller.</td>
      </tr>
    </table>
    <script>
      function updateDOM(data) {
        for (const key in data) {
          let radios = document.querySelectorAll(`input[name="${key}"]`);
          if (radios.length > 0 && radios[0].type === "radio") {
            let radio = document.querySelector(`input[name="${key}"][value="${data[key]}"]`);
            if (radio) radio.checked = true;
          } else {          
            const el = document.getElementById(key);
            if (el) {
              if (el.type === "checkbox") {
                el.checked = (data[key] == 1);
              } else {
                el.value = data[key];
              }
            }
          }
        }
        //Handle master power button
        if (data.btnpower !== undefined) {
          const pBtn = document.getElementById("btnpower");
          if (pBtn) {
            if (data.btnpower === 1) {
              pBtn.textContent = "Power: On";
              pBtn.style.color = "#000000";
              pBtn.style.backgroundColor = "#2ee605";
            } else {
              pBtn.textContent = "Power: Off";
              pBtn.style.color = "#ffffff";
              pBtn.style.backgroundColor = "#a6071c";
            }
          }
        }
        // Manual updates for span text that don't have standard 'value' attributes
        if (data.brightness !== undefined && document.getElementById("brightnessval")) {
          let bVal = data.brightness;
          document.getElementById("brightnessval").textContent = (bVal < 3) ? bVal + ' (Warning: LEDs may not illuminate)' : bVal;
        }
        if (data.textrowint !== undefined && document.getElementById("textrowintval")) {
           document.getElementById("textrowintval").textContent = (data.textrowint < 2) ? data.textrowint + ' second' : data.textrowint + ' seconds';
        }
        if (data.textspeed !== undefined && document.getElementById("textspeedval")) {
           document.getElementById("textspeedval").textContent = data.textspeed;
        }
        if (data.hourformat !== undefined) {
          document.getElementById("ampmindmsg").innerHTML = ((data.hourformat == 24) ?  "&nbsp;Only available for 12-hour format" : "&nbsp;"); 
        }
        //Checkbox toggles
        updateToggleVisual(document.getElementById("ampmind"));
        updateToggleVisual(document.getElementById("countbuzzer"));
        // Update Timer Button State if timerstatus is provided by the server
        if (data.timerstatus !== undefined) {
          const startBtn = document.getElementById("countstartbtn");
          if (startBtn) {
            if (data.timerstatus === 1) {
                startBtn.textContent = "Stop Timer";
                startBtn.style.color = "#ffffff;";
                startBtn.style.backgroundColor = "#ad1111";
            } else {
                startBtn.textContent = "Start Timer";
                startBtn.style.color = "#000000;";
                startBtn.style.backgroundColor = "#04AA6D";
            }
          }
        }
        // Populate Text Effect Dropdown if data is provided
        if (data.effects !== undefined) {
          const effectSelect = document.getElementById("texteffect");
          if (effectSelect && effectSelect.options.length === 0) {
            data.effects.forEach(effect => {
              const option = document.createElement("option");
              option.value = effect.indexnum;
              option.textContent = effect.effectname;
              effectSelect.appendChild(option);
            });
          }
          // Ensure the active effect is selected after populating
          if (data.texteffect !== undefined && effectSelect) effectSelect.value = data.texteffect;
        }
        if (data.rem_active !== undefined) {
          const remBanner = document.getElementById("reminderBanner");
          const muteBtn = document.getElementById("btnMuteReminder");
          const remTitle = document.getElementById("remindtitle");
          if (remBanner && muteBtn) {
            if (data.rem_active === 1) {
              remBanner.style.display = "block";
              muteBtn.style.display = (data.rem_audio === 1) ? "inline-block" : "none";
              if (remTitle && data.rem_name) {
                remTitle.innerHTML = "&#x23F0; Active Reminder (" + data.rem_name + ")";
              }
            } else {
              remBanner.style.display = "none";
            }
          }
        }
      }
      function updateToggleVisual(ctrl) {
        // Swaps the radial gradient background depending on the .checked state
        ctrl.style.background = ctrl.checked 
          ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' 
          : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
        if (ctrl.id === "ampmind") {
          document.getElementById("ampmindval").value = (ctrl.checked ? 1 : 0);
        } else if (ctrl.id === "countbuzzer") {
          document.getElementById("countbuzzerval").value = (ctrl.checked ? 1 : 0);
        }
      }
      function formatTimeField(input, min, max) {
        let val = input.value.replace(/\D/g, '');  //Remove non-numeric
        if (val === '') val = '0';
        let num = parseInt(val, 10);
        if (num < min) num = min;
        if (num > max) num = max;
        input.value = ((input.id == "countsec") ? String(num).padStart(2, '0') : String(num));
      }
      function hourDispChanged() {
        const selectedValue = document.querySelector('input[name="hourformat"]:checked')?.value;
        const ind = document.getElementById("ampmind");
        const msg = document.getElementById("ampmindmsg");
        if (selectedValue == 12) {
          msg.textContent = "";
          ind.disabled = false;
          ind.checked = true;  
        } else {
          ind.checked = false;
          ind.disabled = true;
          msg.innerHTML = "&nbsp;Only available for 12-hour format";
        }
        updateToggleVisual(ind);
      }
      function filterAsciiText(inputField) {
        inputField.value = inputField.value.replace(/[^\x20-\x5F\x61-\x7A]/g, '');
      }
      function switchMode(newMode) {
        //Submit to server to set clockMode
        handleAction('global', 'command', 'setmode_' + newMode);
        showModeForm(newMode);
      }
      function showModeForm(whichMode, isOverride = false) {
        const modes = ["clock", "date", "temp", "count", "score", "text", "dualdate", "dualtemp"];
        document.getElementById("overridebanner").style.display = isOverride ? "block" : "none";
        document.getElementById("frmglobal").style.display = isOverride ? "none" : "block";
        document.getElementById("modebuttons").style.display = isOverride ? "none" : "table";

        for (let i = 0; i < modes.length; i++) {
          let isActive = ((i === whichMode) && (!isOverride));
          document.getElementById("btn" + modes[i]).style.backgroundColor = isActive ? "#f3fa70" : "#d6c9d6";
          document.getElementById("frm" + modes[i]).style.display = isActive ? "" : "none";
        }
      }
      function pollGlobalData() {
        if (document.hidden) return;
        fetch('/mainjson?form=global')
          .then(response => response.json())
          .then(data => {
            if (data.btnpower !== undefined) {
              const pBtn = document.getElementById("btnpower");
              if (pBtn) {
                if (data.btnpower === 1) {
                  pBtn.textContent = "Power: On";
                  pBtn.style.color = "#000000";
                  pBtn.style.backgroundColor = "#63f542";
                } else {
                  pBtn.textContent = "Power: Off";
                  pBtn.style.color = "#ffffff";
                  pBtn.style.backgroundColor = "#a6071c";
                }
              }
            }
            if (data.brightness !== undefined && document.activeElement !== document.getElementById('brightness')) {
              document.getElementById('brightness').value = data.brightness;
              document.getElementById("brightnessval").textContent = (data.brightness < 3) ? data.brightness + ' (Warning: LEDs may not illuminate)' : data.brightness;
            } 
            if (data.clockmode !== undefined) {
              let overrideActive = (data.sysoverride === 1);
              showModeForm(data.clockmode, overrideActive);
            }
            if (data.rem_active !== undefined) {
              const remBanner = document.getElementById("reminderBanner");
              const muteBtn = document.getElementById("btnMuteReminder");
              const remTitle = document.getElementById("remindtitle");
              if (remBanner && muteBtn) {
                if (data.rem_active === 1) {
                  remBanner.style.display = "block";
                  muteBtn.style.display = (data.rem_audio === 1) ? "inline-block" : "none";
                  if (remTitle && data.rem_name) {
                    remTitle.innerHTML = "&#x23F0; Active Reminder (" + data.rem_name + ")";
                  }
                } else {
                  remBanner.style.display = "none";
                }
              }
            }
          })
          .catch(error => console.log("Polling error (ignored):", error));
      }
      function handleAction(formName, action, cmd = "") {
        let formElement = null;
        let msgSpan = null;
        function showMessage(text) {
          if (msgSpan) {
            msgSpan.textContent = text;
            if (msgSpan.hideTimer) clearTimeout(msgSpan.hideTimer);
            msgSpan.hideTimer = setTimeout(() => {
              msgSpan.innerHTML = "&nbsp;";
            }, 5000);            
          }
        }
        formElement = document.getElementById("frm" + formName);
        msgSpan = document.getElementById(formName + "activemsg");
        showMessage(" ");
        if (action === 'resync' || action === 'defaults') {
          fetch(`/mainjson?form=${formName}&type=${action}`)
            .then(response => response.json())
            .then(data => {
              updateDOM(data);
              showMessage((action === 'resync') ? "Values refreshed with current active settings." : "Defaults loaded, but not applied");
            }).catch(() => { showMessage("Error fetching data."); });
            
        } else if (action === 'apply') {
          if (formElement && !formElement.reportValidity()) return;
          const formData = new FormData(formElement);
          formData.append("form", formName); 
          fetch('/mainapply', { method: 'POST', body: formData })
            .then(response => response.text())
            .then(text => { showMessage("Current settings are now ACTIVE."); })
            .catch(() => { showMessage("Error applying settings."); });
        } else if (action === 'command') {
          let fetchOptions = { method: 'POST' };
            if (formElement) {
              fetchOptions.body = new URLSearchParams(new FormData(formElement));
            }
          fetch(`/maincmd?form=${formName}&cmd=${cmd}`, fetchOptions)
            .then(response => response.json())
            .then(data => {
              updateDOM(data);
              showMessage(" ");
            }).catch(() => { showMessage("Command failed."); });
        }
      }
      // Initial Page Load Fetch
      document.addEventListener("DOMContentLoaded", () => {
        fetch('/mainjson') 
          .then(response => response.json())
          .then(data => {
            updateDOM(data);
            if (data.clockmode !== undefined) {
              let overrideActive = (data.sysoverride === 1);
              showModeForm(data.clockmode, overrideActive);
            }
            const toggleIds = ["ampmind", "countbuzzer"];
            toggleIds.forEach(id => {
              const toggle = document.getElementById(id);
              if (toggle) {
                updateToggleVisual(toggle);
                toggle.addEventListener("change", function() {
                  updateToggleVisual(this);
                });
              }
            });
          })
          .catch(error => console.error("Error loading initial data:", error));
        setInterval(pollGlobalData, 3000);
      });
      // Button Command Wrappers
      function scorePlus(side) { handleAction('score', 'command', side === 0 ? 'leftplus' : 'rightplus'); }
      function scoreMinus(side) { handleAction('score', 'command', side === 0 ? 'leftminus' : 'rightminus'); }
      function scoreZero(side) { handleAction('score', 'command', side === 0 ? 'leftzero' : 'rightzero'); }
      
      function countStart() { handleAction('count', 'command', 'start'); }
      function countReset() { handleAction('count', 'command', 'reset'); }
      function buzzTest() { handleAction('count', 'command', 'buzztest'); }

      function confirmMainSave() {
        return confirm("Save current settings as new defaults?\n\n Controller will reboot.");
      }

      function confirmRestart() {
        var userConfirmed = confirm("Are you sure you want to restart the system?");
        if (userConfirmed) {
          window.location.href = "./restart";
        }
      }
      function confirmReset() {
        var userConfirmed = confirm("Are you SURE you wish to reset the controller?  You will need to onboard again!");
        if (userConfirmed) {
          window.location.href = "./reset";
        }
      }
    </script>
)literal";

// -----------------------
//  MAIN SAVE/UPDATED PAGE
// -----------------------
const char *postmain = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Hardware Settings Submitted</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1 id="topheading" style="color: #1e5c14;">*VAR_APP_NAME* Hardware Settings Updated</h1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <h2 id="subheading" style="color: #0d4d08;">Active changes saved to configuration file as new defaults.</h2><br>
    The device will automatically reboot.<br><br> 
    After the boot(s) completes, you may:<br><br>
    <button type="button" id="btnmain" style="text-align: center; font-size: 16px; border-radius: 8px; width: 160px; height: 40px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">Return to Main Page</button><br><br>
    <i>Do not use the browser back button as the page may not reflect most recent data.</i><br>
)literal";

// =========================
//    Hardware Setup Page
// =========================
const char *systempage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Hardware Setup</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Hardware Setup</H1>
    Firmware Version: *VAR_CURRENT_VER*<br><br>
    <button type="button" id="btnmain" style="text-align: center; background-color:#ADC6C7; font-size: 14px; border-radius: 8px; width: 150px; height: 35px;"
             onclick="location.href = '/';"><< Return to Main</button><br><br>       
    <table style="border: 1px solid black; color: #000088;">
    <tr><td>&nbsp;&bull; Verify that GPIO pin selections are appropriate for input/output types.</td></tr>
    <tr><td>&nbsp;&bull; It is recommended to avoid use of strapping pins.</td></tr>
    <tr><td>&nbsp;&bull; <b>GPIO 0 cannot be used for any pins</b>. Valid pins are 1-39.</td></tr>
    <tr><td>&nbsp;&bull; No changes are made to the system until you click 'Save & Reboot'</td></tr>
    </table>
    <form id="frmsystem" action="/systemapply" method="post">
      <h2 style="color: #640494;">Hardware Configuration</h2>
      <h3 style="text-decoration: underline;">LED Strip/Matrix</h3>
      <table border="0">
        <tr>
          <td>Number of LEDs:</td>
          <td><input type="number" id="numleds" name="numleds" min="5" max="100" step="1" style="width: 40px;" value="0"></td>
          <td><span id="numledsmsg" style="color: #ff0000;">&nbsp;</span></td>
        </tr><tr>
          <td>Data GPIO Pin:</td>
          <td><input type="number" id="ledpin" name="ledpin" min="1" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="ledgpiomsg" style="color: #ff0000;">&nbsp;</td>
        </tr><tr>
          <td>Max. Amp Draw:</td>
          <td><input type="number" id="amps" name="amps" min="1" max="20" step="0.1" style="width: 45px;" value="0.0">&nbsp;amps</td>
          <td><span id="ampmsg" style="color: #045e04;"><i>(recommend about 80% of power supply rating)</i></span></td>
        </tr>
      </table>
      <h3 style="text-decoration: underline;">Indoor Temperature Sensor</h3>
      <table border="0">
        <tr>
          <td>Enable Onboard Temperature Sensor:</td>
          <td><input type="checkbox" id="usetempsensor" name="usetempsensor" 
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="usetempmsg" style="color: #000088;">&emsp;</span></td>
        </tr>
      </table>  
      <table id="ahtpins" border="0">
        <tr>
          <td>Data (SDA) Pin:</td>
          <td><input type="number" id="ahtdatpin" name="ahtdatpin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="ahtdatmsg" style="color: #ff0000;">&nbsp;</td>
        </tr><tr>
          <td>Clock (SCL) Pin:</td>
          <td><input type="number" id="ahtclkpin" name="ahtclkpin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="ahtclkmsg" style="color: #ff0000;">&nbsp;</td>
        </tr>
      </table>
      <h3 style="text-decoration: underline;">Buzzer Setup</h3>
      <table border=0>
        <tr>
          <td>Enable Buzzer:</td>
          <td><input type="checkbox" id="usebuzzer" name="usebuzzer" 
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="buzzermsg" style="color: #000088;">&emsp;</span></td>
        </tr>
      </table>  
      <table id="buzzerdtl" border="0">
        <tr>
          <td>GPIO Pin:</td>
          <td><input type="number" id="buzzerpin" name="buzzerpin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="buzzerpinmsg" style="color: #ff0000;">&nbsp;</td>
        </tr><tr>
          <td>Default Duration:</td>
          <td><input type="number" id="buzzerdur" name="buzzerdur" min="0" max="5" step="1" style="width: 30px;" value="0">&nbsp;seconds (0-5)</td>
          <td><span id="buzzerdurmsg" style="color: #ff0000;">&nbsp;</td>
        </tr>
      </table>
      <h3 style="text-decoration: underline;">Push Button Setup</h3>
      <table border="0">
        <tr>
          <td>Enable Button A:</td>
          <td><input type="checkbox" id="usebuttona" name="usebuttona"
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td id="buttonadtl">GPIO:&emsp;<input type="number" id="buttonapin" name="buttonapin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="buttonamsg" style="color: #ff0000;">&nbsp;</td>
        </tr><tr>
          <td>Enable Button B:</td>
          <td><input type="checkbox" id="usebuttonb" name="usebuttonb"
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td id="buttonbdtl">GPIO:&emsp;<input type="number" id="buttonbpin" name="buttonbpin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="buttonbmsg" style="color: #ff0000;">&nbsp;</td>
        </tr><tr>
          <td>Enable Button C:</td>
          <td><input type="checkbox" id="usebuttonc" name="usebuttonc"
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td id="buttoncdtl">GPIO:&emsp;<input type="number" id="buttoncpin" name="buttoncpin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td><span id="buttoncmsg" style="color: #ff0000;">&nbsp;</td>
        </tr>
      </table>
      <h2 style="color: #640494;">Boot and Power Options</h2>
      <h3 style="text-decoration: underline;">System Indicators</h3>
      <table border="0">
        <tr>
          <td>LED Boot Display:</td>
          <td><input type="checkbox" id="usebootleds" name="usebootleds" 
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="bootledsmsg" style="color: #000088;">&emsp;- Use LED display to show boot process</span></td>
        </tr><tr>  
          <td>ESP32 Onboard LED:</td>
          <td><input type="checkbox" id="useonboardled" name="useonboardled" 
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="onboardledsmsg" style="color: #000088;">&emsp;- Use ESP32 onboard LED to show successful WiFi Connection</span></td>
        </tr><tr id="gpiorow">
          <td>Onboard GPIO Pin:</td>
          <td><input type="number" id="onboardpin" name="onboardpin" min="0" max="39" step="1" style="width: 30px;" value="0"></td>
          <td>&nbsp;</td>
        </tr>
      </table>
      <h3 style="text-decoration: underline;">Display Auto-Off/On</h3>
      <table border="0">
        <tr>
          <td>Enable Auto Off/On:</td>
          <td><input type="checkbox" id="autoonoff" name="autoonoff"
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="autoonoffmsg" style="color: #000088;">&emsp;</span></td>
        </tr>
      </table>
      <span id="autoonoffinfo" style="color: #000088;"></span>
      <table id="tblOnOff" border="0">
        <tr>
          <td>Auto-Off Time:</td>
          <td><input type="text" id="autooffhr" name="autooffhr" inputmode="numeric" pattern="[0-9]*" maxlength="2" style="width: 25px; text-align: center;" value="00"
                onchange="formatTimeField(this, 0, 23)" onblur="formatTimeField(this, 0, 23)">:
              <input type="text" id="autooffmin" name="autooffmin" inputmode="numeric" pattern="[0-9]*" maxlength="2" style="width: 25px; text-align: center;" value="00" 
                onchange="formatTimeField(this, 0, 59)" onblur="formatTimeField(this, 0, 59)">
          </td>
          <td>Off Brightness:</td>
          <td><input type="number" id="autooffbright" name="autooffbright" min="0" max="255" step="1" style="width: 40px;" value="0">&emsp;(0-255)</td>
        </tr><tr>
          <td>Auto-On Time:</td>
          <td><input type="text" id="autoonhr" name="autoonhr" inputmode="numeric" pattern="[0-9]*" maxlength="2" style="width: 25px; text-align: center;" value="00"
                onchange="formatTimeField(this, 0, 23)" onblur="formatTimeField(this, 0, 23)">:
              <input type="text" id="autoonmin" name="autoonmin" inputmode="numeric" pattern="[0-9]*" maxlength="2" style="width: 25px; text-align: center;" value="00" 
                onchange="formatTimeField(this, 0, 59)" onblur="formatTimeField(this, 0, 59)">
          </td>
          <td>On Brightness:</td>
          <td><input type="number" id="autoonbright" name="autoonbright" min="0" max="255" step="1" style="width: 40px;" value="0">&emsp;(0-255)</td>
        </tr>
      </table>
      <!-- hidden fields for checkboxes -->
        <input type="hidden" id="bootledsval" name="bootledsval" value="0">
        <input type="hidden" id="onboardledval" name="onboardledval" value="0">
        <input type="hidden" id="usetempsensorval" name="usetempsensorval" value="0">
        <input type="hidden" id="usebuzzerval" name="usebuzzerval" value="0">
        <input type="hidden" id="usebuttonaval" name="usebuttonaval" value="0">
        <input type="hidden" id="usebuttonbval" name="usebuttonbval" value="0">
        <input type="hidden" id="usebuttoncval" name="usebuttoncval" value="0">
        <input type="hidden" id="autoonoffval" name="autoonoffval" value="0">
      <br>
      <table>
        <tr>
          <td><button type="button" id="btnreset" name="btnreset" title="Reset all values to current defaults" 
               style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#e0df80;"
               onclick="document.location='http://*IPADDR*/system'">Reset</button>&nbsp&nbsp;</td>
          <td><button type="submit" id="btnsubmit" title="Save current changes to config and reboot controller" 
               style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#FAADB7;">
               Save & Reboot</button>&nbsp&nbsp;</td>
        </tr>
      </table>
    </form>
    <script>
      function fetchData() {
        fetch("/systemjson")
          .then(response => response.json())
          .then(data => {
            const useOnboard = Number(data.use_onboard_led);
            const useBootLEDs = Number(data.show_boot_leds);
            const useTempSensor = Number(data.use_temp_sensor);
            const useBuzzer = Number(data.use_buzzer);
            const useButtonA = Number(data.use_button_a);
            const useButtonB = Number(data.use_button_b);
            const useButtonC = Number(data.use_button_c);
            const autoOnOff = Number(data.auto_on_off);
            document.getElementById("useonboardled").checked = (useOnboard == 1);
            document.getElementById("usebootleds").checked = (useBootLEDs == 1);
            document.getElementById("usetempsensor").checked = (useTempSensor == 1);
            document.getElementById("usebuzzer").checked = (useBuzzer == 1);
            document.getElementById("usebuttona").checked = (useButtonA == 1);
            document.getElementById("usebuttonb").checked = (useButtonB == 1);
            document.getElementById("usebuttonc").checked = (useButtonC == 1);
            document.getElementById("autoonoff").checked = (autoOnOff == 1);
            document.getElementById("numleds").value = data.led_count;
            document.getElementById("onboardpin").value = data.onboard_led_pin;
            document.getElementById("ledpin").value = data.led_data_pin;
            document.getElementById("amps").value = data.amps;
            document.getElementById("ahtdatpin").value = data.aht_dat_pin;
            document.getElementById("ahtclkpin").value = data.aht_clk_pin;
            document.getElementById("buzzerpin").value = data.buzzer_pin;
            document.getElementById("buzzerdur").value = data.buzzer_dur;
            document.getElementById("buttonapin").value = data.button_a_pin;
            document.getElementById("buttonbpin").value = data.button_b_pin;
            document.getElementById("buttoncpin").value = data.button_c_pin;
            document.getElementById("autoonhr").value = String(data.auto_on_hr).padStart(2, '0');
            document.getElementById("autoonmin").value = String(data.auto_on_min).padStart(2, '0');
            document.getElementById("autoonbright").value = data.auto_on_bright;
            document.getElementById("autooffhr").value = String(data.auto_off_hr).padStart(2, '0');
            document.getElementById("autooffmin").value = String(data.auto_off_min).padStart(2, '0');
            document.getElementById("autooffbright").value = data.auto_off_bright;
            //Hidden checkbox fields
            document.getElementById("onboardledval").value = useOnboard;
            document.getElementById("bootledsval").value = useBootLEDs;
            document.getElementById("usetempsensorval").value = useTempSensor;
            document.getElementById("usebuzzerval").value = useBuzzer;
            document.getElementById("usebuttonaval").value = useButtonA;
            document.getElementById("usebuttonbval").value = useButtonB;
            document.getElementById("usebuttoncval").value = useButtonC;
            document.getElementById("autoonoffval").value = autoOnOff;

            updateToggleVisual(document.getElementById("useonboardled"));
            updateToggleVisual(document.getElementById("usebootleds"));
            updateToggleVisual(document.getElementById("usetempsensor"));
            updateToggleVisual(document.getElementById("usebuzzer"));
            updateToggleVisual(document.getElementById("usebuttona"));
            updateToggleVisual(document.getElementById("usebuttonb"));
            updateToggleVisual(document.getElementById("usebuttonc"));
            updateToggleVisual(document.getElementById("autoonoff"));
          })
          .catch(error => console.error("Error fetching data:", error));
      }

      function updateToggleVisual(ctrl) {
        // Swaps the radial gradient background depending on the .checked state
        const isChecked = (ctrl.checked);
        ctrl.style.background = isChecked 
          ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' 
          : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
        if (ctrl.id === "usebootleds") {
           document.getElementById("bootledsval").value = (ctrl.checked ? 1 : 0);
        } else if (ctrl.id === "useonboardled") {
          const gpioRow = document.getElementById("gpiorow");
          const onboardPin = document.getElementById("onboardpin");
          if (gpioRow) {
            if (isChecked) {
              gpioRow.style.display = "";
            } else {
              gpioRow.style.display = "none";
            }
          }
          document.getElementById("onboardledval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "usetempsensor") {
          const tbltemp = document.getElementById("ahtpins");
          if (tbltemp) tbltemp.style.display = isChecked ? "" : "none";
          document.getElementById("usetempsensorval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "usebuzzer") {
          const tblbuzz = document.getElementById("buzzerdtl");
          if (tblbuzz) tblbuzz.style.display = isChecked ? "" : "none";
          document.getElementById("usebuzzerval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "usebuttona") {
          const buttonDtl = document.getElementById("buttonadtl");
          if (buttonDtl) buttonDtl.style.display = isChecked ? "" : "none";
          document.getElementById("usebuttonaval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "usebuttonb") {
          const buttonDtl = document.getElementById("buttonbdtl");
          if (buttonDtl) buttonDtl.style.display = isChecked ? "" : "none";
          document.getElementById("usebuttonbval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "usebuttonc") {
          const buttonDtl = document.getElementById("buttoncdtl");
          if (buttonDtl) buttonDtl.style.display = isChecked ? "" : "none";
          document.getElementById("usebuttoncval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "autoonoff") {
          const autoDtl = document.getElementById("tblOnOff");
          if (autoDtl) {
            autoDtl.style.display = isChecked ? "" : "none";
            if (isChecked) {
              document.getElementById("autoonoffinfo").innerHTML = "&nbsp;<i><b>*Enter times in 24-hour format</b> (e.g. 22:00 = 10:00 pm)</i>";
            } else {
              document.getElementById("autoonoffinfo").innerHTML = "";
            }
          }
          document.getElementById("autoonoffval").value = (isChecked ? 1 : 0);
        }
      }
      function formatTimeField(input, min, max) {
        let val = input.value.replace(/\D/g, '');  //Remove non-numeric
        if (val === '') val = '0';
        let num = parseInt(val, 10);
        if (num < min) num = min;
        if (num > max) num = max;
        input.value = String(num).padStart(2, '0');
      }
      function checkGPIOPins() {
        let retVal = true;
        let focusSet = false;
        if (Number(document.getElementById("ledpin").value) == 0) {
          retVal = false;
          document.getElementById("ledgpiomsg").textContent = "GPIO 0 cannot be used!";
          document.getElementById("ledpin").focus();
          focusSet = true;
        }
        if (document.getElementById("usetempsensor").checked) {
          if (Number(document.getElementById("ahtdatpin").value) == 0) {
            retVal = false;
            document.getElementById("ahtdatmsg").textContent = "GPIO 0 cannot be used!";
            if (!focusSet) {
              document.getElementById("ahtdatpin").focus();
              focusSet = true;
            }
          }
          if (Number(document.getElementById("ahtclkpin").value) == 0) {
            retVal = false;
            document.getElementById("ahtclkmsg").textContent = "GPIO 0 cannot be used!";
            if (!focusSet) {
              document.getElementById("ahtclkpin").focus();
              focusSet = true;
            }
          }
        }
        if (document.getElementById("usebuzzer").checked) {
          if (Number(document.getElementById("buzzerpin").value) == 0) {
            retVal = false;
            document.getElementById("buzzerpinmsg").textContent = "GPIO 0 cannot be used!";
            if (!focusSet) {
              document.getElementById("buzzerpin").focus();
              focusSet = true;
            }
          }
        }
        if (document.getElementById("usebuttona").checked) {
          if (Number(document.getElementById("buttonapin").value) == 0) {
            retVal = false;
            document.getElementById("buttonamsg").textContent = "GPIO 0 cannot be used!";
            if (!focusSet) {
              document.getElementById("buttonapin").focus();
              focusSet = true;
            }
          }
        }
        if (document.getElementById("usebuttonb").checked) {
          if (Number(document.getElementById("buttonbpin").value) == 0) {
            retVal = false;
            document.getElementById("buttonbmsg").textContent = "GPIO 0 cannot be used!";
            if (!focusSet) {
              document.getElementById("buttonbpin").focus();
              focusSet = true;
            }
          }
        }
        if (document.getElementById("usebuttonc").checked) {
          if (Number(document.getElementById("buttoncpin").value) == 0) {
            retVal = false;
            document.getElementById("buttoncmsg").textContent = "GPIO 0 cannot be used!";
            if (!focusSet) {
              document.getElementById("buttoncpin").focus();
              focusSet = true;
            }
          }
        }
        if ((document.getElementById("useonboardled").checked) && (Number(document.getElementById("onboardpin").value) == 0)) {
          retVal = false;
          document.getElementById("onboardledmsg").textContent = "GPIO 0 cannot be used!";
          if (!focusSet) {
            document.getElementById("onboardpin").focus();
            focusSet = true;
          }
        }
        return retVal;
      }
      document.addEventListener("DOMContentLoaded", fetchData);
      document.addEventListener("DOMContentLoaded", function() {
        const toggleIds = ["usebootleds", "useonboardled", "usetempsensor", "usebuzzer", "usebuttona", "usebuttonb", "usebuttonc", "autoonoff"];
        toggleIds.forEach(id => {
          const toggle = document.getElementById(id);
          if (toggle) {
            updateToggleVisual(toggle);
            toggle.addEventListener("change", function() {
              updateToggleVisual(this);
            });
          }
        });
      });
      document.getElementById("frmsystem").addEventListener("submit", async function (event) {
        event.preventDefault();
        if (checkGPIOPins()) {
          var okToSave = confirm("Save all settings?  Controller will reboot!");
          if (okToSave) {
            this.action = "/systemapply";
            this.method = "POST";
            this.submit();
            return;
          }
        }
      });
    </script>
)literal";

// -----------------------
//  HARDWARE UPDATED PAGE
// -----------------------
const char *postsystem = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Hardware Settings Submitted</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1 id="topheading" style="color: #1e5c14;">*VAR_APP_NAME* Hardware Settings Updated</h1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <h2 id="subheading" style="color: #0d4d08;">System changes saved to configuration file.</h2><br>
    The device will automatically reboot.<br><br> 
    After the boot(s) completes, you may:<br><br>
    <button type="button" id="btnmain" style="text-align: center; font-size: 16px; border-radius: 8px; width: 160px; height: 40px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">Return to Main Page</button><br><br>
    <i>Do not use the browser back button as the page may not reflect most recent data.</i><br>
)literal";

// =======================
//    TIME & TEMP PAGE
// =======================
const char *timetemppage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Time and Temp Setup</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Time and Temperature Setup</H1>
    Firmware Version: *VAR_CURRENT_VER*<br><br>
    <button type="button" id="btnmain" style="text-align: center; background-color:#ADC6C7; font-size: 14px; border-radius: 8px; width: 150px; height: 35px;"
             onclick="location.href = '/';"><< Return to Main</button><br><br>   
    <table style="border: 1px solid black; color: #000088;">
    <tr><td>&nbsp;&bull; Values reflect <i><b>saved config values</b></i> and not necessarily current state.</td></tr>
    <tr><td>&nbsp;&bull; No changes are made to the system until you click a Save/Apply button.</td></tr>
    <tr><td>&nbsp;&bull; Time/Temp settings can be saved individually or together via "Save All".</td></tr>
    <tr><td>&nbsp;&bull; Default Colors are configured under <a href="/display">Display Settings</a>.</td></tr>
    <tr><td>&nbsp;&bull; <i>MQTT must be enabled before it can be selected as a source.</i></td></tr>
    </table>
    <form id="frmtime" action="/timetempapply?whichData=time" method="post">
       <h2 style="margin-bottom: 8px; color: #640494;">Time Setup & Default Options<h2>
       <h3 style="text-decoration: underline; margin-bottom: 8px;">Time & Date Display</h3>
       <table border="0">
         <tr>
           <td>Time Format:</td>
           <td style="padding-bottom: 5px;">
             <input type="radio" id="12hr" name="hourformat" value="12" onchange="hourDispChanged()">12-hour&ensp;
             <input type="radio" id="24hr" name="hourformat" value="24" onchange="hourDispChanged()">24-hour</td>
           <td style="padding-bottom: 5px;"><span id="hourfmtmsg" name="hourfmtmsg" style="color: red;">&nbsp;</span></td>
          </tr>
        </table>
        <table id="tlbampm" border="0">
          <tr id="ampmindictor">
            <td>AM/PM Indicator:</td>
            <td>
              <input type="checkbox" id="ampmind" name="ampmind"
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
            <td><span id="ampmindmsg" style="color: #0000ff;">&nbsp;Only available for 12-hour format</span></td>
          </tr>
        </table>
        <table>
          <tr>
            <td>Date Format:</td>
            <td style="padding-bottom: 5px;">
              <input type="radio" id="monthday" name="dateformat" value="0">MM&bull;DD&ensp;
              <input type="radio" id="daymonth" name="dateformat" value="1">DD&bull;MM</td>
            <td style="padding-bottom: 5px;"><span id="datefmtmsg" name="datefmtmsg" style="color: red;">&nbsp;</span></td>
          </tr>
        </table>
        <h3 style="text-decoration: underline; margin-bottom: 8px;">Time Source &amp; Syncing</h3>
        <table style="border: none;">
          <tr>
            <td>Time Source:</td>
            <td><input type="radio" id="sourcenone" name="timesource" value="0" title="Manually set time" onchange="timeSourceChanged()">Manual&ensp;
            <input type="radio" id="sourcentp" name="timesource" value="3" title="Get time from NTP server" onchange="timeSourceChanged()">NTP&ensp;
            <input type="radio" id="sourcemqtt" name="timesource" value="1" title="Get time from MQTT (must be sent by external source)" onchange="timeSourceChanged()">MQTT&ensp;
            <input type="radio" id="sourceapi" name="timesource" value="2" title="Get time from API (must be sent by external source)" onchange="timeSourceChanged()">API</td>
          </tr>
        </table>
        <span id="timesrcmsg" style="color: #18470f; display: inline-block; padding-top: 10px; padding-bottom: 15px;">Manual Time will need to be reset upon each reboot or power loss.</span><br>
        <table id="tblsrcmanual" border="0">
          <tr>
            <td>Set Date &amp; Time:</td>
            <td><input type="datetime-local" id="localtime" name="localtime" min="2025-01-01T00:00:00" max="2099-12-31T23:59:59" 
                   title="MUST be in mm/dd/yyyy hh:mm am/pm format" value=""><td>
            <td>&ensp;<button type="submit" id="settimebtn" name="setimebtn" value="set_time" title="Apply time to clock now"
                style="text-align: center; font-size: 16px; border-radius: 10px; width: 110px; height: 30px; background-color:#FAADB7;">Apply Now</button></td>
            <td>&ensp;<span id="manualtimemsg" name="manualtimemsg" style="color: red;">&nbsp;</span></td>
          </tr>
        </table>
        <table id="tblsrcntp" style="border: none; display: none;">
          <tr>
            <td>NTP Server URL:</td>
            <td><input type="text" id="ntpserver" name="ntpserver" maxlength="50" style="width: 15em;" 
                title="NTP Server URL. Use 'Lookup' if unsure"  value=""></td>
            <td><a href="https://www.ntppool.org" target="_blank">Lookup...</a></td>
          </tr><tr>
            <td>Time Zone (posix):</td>
            <td><input type="text" id="timezone" name="timezone" maxlength="50" style="width: 15em;" 
                title="Time zone in POSIX format. Use 'Lookup' if unsure" value=""></td>
            <td><a href="https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv" target="_blank">Lookup...</a></td>
          </tr><tr>
            <td>Auto-Resync:</td>
            <td>
              <input type="checkbox" id="autosync" name="autosync"
                style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                      #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
            <td><span id="autosyncmsg" style="color: #0000ff;">&nbsp;Disabled: Time only syncs at boot</span></td>
          </tr><tr id="rowresync">
            <td>Resync Interval:</td>
            <td><input type="number" id="syncint" name="syncint" min="15" max="1440" step="15" style="width: 4em;" 
                title="How often to sync time from NTP server, in minutes" value="60">&nbsp;(15 - 1440 minutes)</td>
            <td><span id="syncintcmsg" name="syncintcmsg" style="color: red">&nbsp;</span></td>
          </tr>
        </table>
        <table id="tblsrcmqtt" style="border: none; display: none;">
          <tr>
            <td>MQTT Time Full Topic:</td>
            <td><input type="text" id="timetopic" name="timetopic" maxlength="50" style="width: 10em;" 
                title="Topic must match the topic used by external source" value=""></td>
            <td>&ensp;</td>
          </tr><tr>
            <td>MQTT Time Use:</td>
            <td><input type="radio" id="mqttsync" name="mqttuse" value="0">Boot Sync Only&ensp;
                <input type="radio" id="mqttlive" name="mqttuse" value="1">Live Updates</td>
            <td><span id="mqttusemsg" name="mqttusemsg" style="color: red;">&nbsp;</span></td>
          </tr>
        </table><br>
        <table>
          <tr>
            <td><button type="button" id="timeresetbtn" name="timeresetbtn" value="reset_time" title="Reset all time values to current boot defaults"
                  style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 45px; background-color:#e0df80;"
                  onclick="fetchData('time')">Reset Time Options</button>&ensp;</td>
            <td><button type="submit" id="timesavebtn" name="timesavebtn" value="save_time" title="Save Time Settings and reboot controller to activate"
                  style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 45px; background-color:#FAADB7;"
                  >Save Time Options</button></td>
          </tr>
        </table><br>
        <!-- Hidden fields -->
        <input type="hidden" id="ampmindval" name="ampmindval" value="0">
        <input type="hidden" id="autosyncval" name="autosyncval" value="0">
        <input type="hidden" id="manualyear" name="manualyear" value="2025">
        <input type="hidden" id="manualmonth" name="manualmonth" value="1">
        <input type="hidden" id="manualday" name="manualday" value="1">
        <input type="hidden" id="manualhour" name="manualhour" value="0">
        <input type="hidden" id="manualminute" name="manualminute" value="0">
        <!-- end hidden -->
    </form>
    <h2 style="color: #640494;">Temperature Setup & Options</h2>
    <form id="frmtemp" action="/tempapply?whichData=temp" method="post">
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Temperature Display</h3>
      <table border="0">
        <tr>
          <td>Units:</td>
          <td><input type="radio" id="tempf" name="tempsymbol" value="13">Fahrenheit&ensp;
              <input type="radio" id="tempc" name="tempsymbol" value="12">Celsius</td>
          <td><span id="tempsymmsg" name="tempsymmsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Display:</td>
          <td><input type="radio" id="tempdual" name="tempdisplay" value="0">Dual&ensp;
              <input type="radio" id="tempext" name="tempdisplay" value="1">Outdoor Only&ensp;
              <input type="radio" id="tempint" name="tempdisplay" value="2">Indoor Only</td>
          <td><span id="tempdispmsg" name="tempdispmsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table>
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Outdoor Temperature Source</h3>
      <table>
        <tr>
          <td>Outdoor Source:</td>
          <td><input type="radio" id="extsrcenone" name="exttempsrc" value="0" title="Disable outdoor temperature" onchange="extTempSourceChanged()">None/Disable&ensp;
          <input type="radio" id="extsrcmqtt" name="exttempsrc" value="1" title="Get temperature from MQTT (must be sent by external source)" onchange="extTempSourceChanged()">MQTT&ensp;
          <input type="radio" id="extsrcapi" name="exttempsrc" value="2" title="Get temperature from API (must be sent by external source)" onchange="extTempSourceChanged()">API&ensp;
          <input type="radio" id="extsrcowm" name="exttempsrc" value="3" title="Get time from OWM (requires API key)" onchange="extTempSourceChanged()">Open Weather Map</td>
        </tr>
      </table>
      <span id="extsrcmsg" style="color: #18470f; display: inline-block; padding-top: 10px; padding-bottom: 15px;">Disabled will always report 0&deg; for outdoor temperature.</span><br>
      <table id="tblextowm" style="border: none; display: none;">
        <tr>
          <td>OWM API Key:</td>
          <td><input type="text" id="owmkey" name="owmkey" maxlength="34" style="width: 20em;" value=""></td>
          <td><span id="owmkeymsg" style="color: red;">&nbsp;</span><td>
        </tr><tr>
          <td>OWM Latitude:</td>
          <td><input type="text" id="owmlat" name="owmlat" title="Enter latitude for your location" style="width: 6em;" value=""></td>
          <td><span id="owmlatmsg" style="color: red;">&nbsp;</span><td>
        </tr><tr>
          <td>OWM Longitude:</td>
          <td><input type="text" id="owmlong" name="owmlong" title="Enter latitude for your location" style="width: 6em;" value=""></td>
          <td><span id="owmlongmsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Update Interval:</td>
          <td><input type="number" id="owmperiod" name="owmperiod" min="10" max="60" step="1" title="How often, in minutes, to poll OWM"
                style="width: 3em;" value="">&nbsp;(10-60 minutes)</td>
          <td>&nbsp;</td>
        </tr>
      </table>    
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Indoor Temperature Source</h3>
      <table>
        <tr>
          <td>Indoor Source:</td>
          <td><input type="radio" id="intsrcenone" name="inttempsrc" value="0" title="Disable indoor temperature" onchange="intTempSourceChanged()">None/Disable&ensp;
          <input type="radio" id="intsrcmqtt" name="inttempsrc" value="1" title="Get temperature from MQTT (must be sent by external source)" onchange="intTempSourceChanged()">MQTT&ensp;
          <input type="radio" id="intsrcapi" name="inttempsrc" value="2" title="Get temperature from API (must be sent by external source)" onchange="intTempSourceChanged()">API&ensp;
          <input type="radio" id="intsrcaht" name="inttempsrc" value="3" title="Get time from local AHT20 Sensor" onchange="intTempSourceChanged()">AHT20 Sensor</td>
        </tr>
      </table>
      <span id="intsrcmsg" style="color: #18470f; display: inline-block; padding-top: 10px; padding-bottom: 15px;">Disabled will always report 0&deg; for indoor temperature.</span><br>
      <table id="tblaht" style="border: none; display: none;">
        <tr>
          <td>Update Interval:</td>
          <td><input type="number" id="ahtperiod" name="ahtperiod" min="1" max="60" step="1" title="How often to read temperature from sensor"
                style="width: 3em;" value="5">&nbsp;(1-60 minutes)</td>
          <td><span id="ahtpermsg" name="ahtpermsg" style="color: red;">&nbsp;</td>
          <td>&nbsp;</td>
          <td>&nbsp;</td>
        </tr><tr>
          <td>Temperature Correction:</td>
          <td><input type="number" id="tempcorrect" name="tempcorrect" min="-5" max="5" step="0.1" title="Set correction offset for AHT20" 
                style="width: 4em;: value="0.0">&nbsp;(-5&deg; to +5&deg;)</td>
          <td><span id="tempcorrmsg" name="tempcorrmsg" style="color: red;">&nbsp;</td>
          <td><button type="button" id="btntest" name="btntest"  style="border-radius: 6px; background-color: #add8e6; cursor: pointer;"
                onclick="testTemperature()">Test Sensor</button></td>
          <td><span id="tempresult" name="tempresult" style="margin-left: 10px; font-weight: bold; color: #000088;"></span>     
        </tr>
      </table><br>
        <table>
          <tr>
            <td><button type="button" id="tempresetbtn" name="tempresetbtn" value="reset_temp" title="Reset all temperature settings to current boot defaults"
                  style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 45px; background-color:#e0df80;"
                  onclick="fetchData('temp')">Reset Temp Options</button>&ensp;</td>
            <td><button type="submit" id="timesavebtn" name="timesavebtn" value="save_temp" title="Save Temperature Settings and reboot controller to activate"
                  style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 45px; background-color:#FAADB7;"
                  >Save Temp Options</button></td>
          </tr>
        </table><br>
    </form>
    Use the following to Reset or Save <b>both</b> the current Time and Temperature Settings (a reboot will occur).<br>
    <table style="border-width: 2px; border-style: solid; border-collapse: separate; border-spacing: 10px">
      <tr>
        <td><button type="button" id="allresetbtn" name="allresetbtn" value="reset_all" title="Reset time and temperature settings to current boot defaults"
              style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 35px; color:#ffff00; font-weight: bold; background-color:#000000;"
              onclick="fetchData('all')">Reset ALL</button>&ensp;</td>
        <td><button type="button" id="allsavebtn" name="allsavebtn" value="save_all" title="Save Time & Temperature Settings and reboot controller to activate"
              style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 35px; color:#f78d9b; font-weight: bold; background-color:#000000;"
              onclick="saveAll()">Save ALL</button></td>
      </tr>
    </table>
    <script>
      let prevTimeSource = 0;
      let prevIntTempSource = 0;
      let prevExtTempSource = 0;
      let mqttEnabled = 0;
      function fetchData(whichData = "all") {
        fetch("/timetempjson")
          .then(response => response.json())
          .then(data => {
            mqttEnabled = Number(data.mqtt_enabled);
            if ((whichData == "all") || (whichData == "time")) {
              const timeSource = Number(data.time_source);
              const amPmInd = Number(data.am_pm_ind);
              const dateFormat = Number(data.date_format);
              prevTimeSource = timeSource;
              document.getElementById("frmtime").elements["hourformat"].value = Number(data.hour_format);
              document.getElementById("ampmind").checked = (amPmInd == 1);
              document.getElementById("ampmindval").value = amPmInd;
              document.getElementById("frmtime").elements["dateformat"].value = dateFormat;
              document.getElementById("frmtime").elements["timesource"].value = timeSource;
              document.getElementById("ntpserver").value = data.ntp_server;
              document.getElementById("timezone").value = data.time_zone;
              document.getElementById("autosync").checked = (Number(data.auto_sync) == 1);
              document.getElementById("autosyncval").value = Number(data.auto_sync);
              document.getElementById("syncint").value = Number(data.auto_sync_int);
              document.getElementById("timetopic").value = data.mqtt_time_topic;
              document.getElementById("frmtime").elements["mqttuse"].value = Number(data.mqtt_live_time);
              // document.getElementById("frmtime").elements["apiuse"].value = Number(data.api_live_time);
              hourDispChanged();
              enableTimeFields(timeSource);
              updateToggleVisual(document.getElementById("ampmind"));
              updateToggleVisual(document.getElementById("autosync"));
            }
            if ((whichData == "all") || (whichData == "temp")) {
              prevIntTempSource = Number(data.temp_int_source);
              prevExtTempSource = Number(data.temp_ext_source);
              document.getElementById("frmtemp").elements["tempsymbol"].value = Number(data.temp_symbol);
              document.getElementById("frmtemp").elements["tempdisplay"].value = Number(data.temp_display);
              document.getElementById("frmtemp").elements["exttempsrc"].value = Number(data.temp_ext_source);
              document.getElementById("owmkey").value = data.owm_key;
              document.getElementById("owmlat").value = data.owm_lat;
              document.getElementById("owmlong").value = data.owm_long;
              document.getElementById("owmperiod").value = Number(data.owm_period);
              document.getElementById("frmtemp").elements["inttempsrc"].value = prevIntTempSource;
              document.getElementById("ahtperiod").value = Number(data.aht_period);
              document.getElementById("tempcorrect").value = (parseFloat(data.temp_correct)).toFixed(1);
              extTempSourceChanged();
              intTempSourceChanged();
            }
        })
        .catch(error => console.error("Error fetching data:", error));
      }
      function enableTimeFields(source) {
        document.getElementById("tblsrcmanual").style.display = ((source == 0) ? "" : "none");
        document.getElementById("tblsrcntp").style.display = ((source == 3) ? "" : "none");
        document.getElementById("tblsrcmqtt").style.display = ((source == 1) ? "" : "none");
        //document.getElementById("tblsrcapi").style.display = ((source == 2) ? "" : "none");
        const msg = document.getElementById("timesrcmsg");
        switch (source) {
          case 0:
            msg.textContent = "Manual Time will need to be reset upon each reboot or power loss.";
            break;
          case 1:
            msg.textContent = "MQTT Time is synced at boot, and optionally with each new message.";
            break;
          case 2:
            msg.textContent = "API Time starts at default on boot and syncs whenever an API time command is received.";
            break;
          case 3:
            msg.textContent = "NTP Time is synced at boot and optionally resynced at specified interval.";
            break;
          default:
            msg.textContent = "";
            break;
        }
      }
      function hourDispChanged() {
        const selectedValue = document.querySelector('input[name="hourformat"]:checked')?.value;
        const ind = document.getElementById("ampmind");
        const msg = document.getElementById("ampmindmsg");
        if (selectedValue == 12) {
          msg.textContent = "";
          ind.disabled = false;
        } else {
          ind.checked = false;
          ind.disabled = true;
          msg.innerHTML = "&nbsp;Only available for 12-hour format";
        }
        updateToggleVisual(ind);
      }
      function timeSourceChanged() {
        let selectedSource = 9;
        const timeSource = document.getElementsByName("timesource");
        const localTime = document.getElementById("localtime");
        for (let i = 0; i < timeSource.length; i++) {
          if (timeSource[i].checked) {
            selectedSource = Number(timeSource[i].value);
            break;
          }
        }
        if ((selectedSource == 1) && (mqttEnabled == 0)) {
          alert("MQTT is not enabled and cannot be selected.\nYou must enable MQTT under 'Integrations' before it can be used as a source!");
          document.querySelector(`input[name="timesource"][value="${prevTimeSource}"]`).checked = true;
          return;
        } else {
          prevTimeSource = selectedSource;
          enableTimeFields(selectedSource);
        }
      }
      function extTempSourceChanged() {
        let selectedSource = 0;
        const extSource = document.getElementsByName("exttempsrc");
        const msg = document.getElementById("extsrcmsg");
        const tblOWM = document.getElementById("tblextowm");
        for (let i = 0; i < extSource.length; i++) {
          if (extSource[i].checked) {
            selectedSource = Number(extSource[i].value);
            break;
          }
        }
        if ((selectedSource == 1) && (mqttEnabled == 0)) {
          alert("MQTT is not enabled and cannot be selected.\nYou must enable MQTT under 'Integrations' before it can be used as a source!");
          document.querySelector(`input[name="exttempsrc"][value="${prevExtTempSource}"]`).checked = true;
          return;
        } else {
          prevExtTempSource = selectedSource;
        }
        switch (selectedSource) {
          case 1:
            msg.textContent = "Temperature will update each time an MQTT message is received.";
            tblOWM.style.display = "none";
            break;
          case 2:
            msg.textContent = "Temperature will update each time an API message is received.";
            tblOWM.style.display = "none";
            break;
          case 3:
            msg.textContent = "Open Weather Map requires an account and API key (see documentation).";
            tblOWM.style.display = "";
            break;
          default:
            msg.innerHTML = "Disabled will always report 0&deg; for outdoor temperature.";
            tblOWM.style.display = "none";
            break;
        }
      }
      function intTempSourceChanged() {
        let selectedSource = 0;
        const extSource = document.getElementsByName("inttempsrc");
        const msg = document.getElementById("intsrcmsg");
        const tblAHT = document.getElementById("tblaht");
        for (let i = 0; i < extSource.length; i++) {
          if (extSource[i].checked) {
            selectedSource = Number(extSource[i].value);
            break;
          }
        }
        if ((selectedSource == 1) && (mqttEnabled == 0)) {
          alert("MQTT is not enabled and cannot be selected.\nYou must enable MQTT under 'Integrations' before it can be used as a source!");
          document.querySelector(`input[name="inttempsrc"][value="${prevIntTempSource}"]`).checked = true;
          return;
        } else {
          prevIntTempSource = selectedSource;
        }
        switch (selectedSource) {
          case 1:
            msg.textContent = "Temperature will update each time an MQTT message is received.";
            tblAHT.style.display = "none";
            break;
          case 2:
            msg.textContent = "Temperature will update each time an API message is received.";
            tblAHT.style.display = "none";
            break;
          case 3:
            msg.textContent = "Temperature will be obtained at boot, then once per each update interval.";
            tblAHT.style.display = "";
            break;
          default:
            msg.innerHTML = "Disabled will always report 0&deg; for indoor temperature.";
            tblAHT.style.display = "none";
        }
      }
      function updateToggleVisual(ctrl) {
        // Swaps the radial gradient background depending on the .checked state
        const isChecked = (ctrl.checked);
        ctrl.style.background = isChecked 
          ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' 
          : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
        if (ctrl.id === "ampmind") {
           document.getElementById("ampmindval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "autosync") {
          const tbltemp = document.getElementById("ahtpins");
          const autoSyncMsg = document.getElementById("autosyncmsg");
          const syncRow = document.getElementById("rowresync");
          document.getElementById("autosyncval").value = (isChecked ? 1 : 0);
          if (isChecked) {
            autoSyncMsg.textContent = "";
            syncRow.style.display = "";
          } else {
            autoSyncMsg.textContent = "Disabled: Time only syncs at boot";
            syncRow.style.display = "none";
          }
        } 
      }
      function setCurTime() {
        const frmTime = document.getElementById("formtime");
        const timeField = document.getElementById("localtime");
        const newTime = timeField.value;
        if (!newTime) {
          document.getElementById("manualtimemsg").textContent = "Please provide a valid date/time!";
          return false;
        } else {
          document.getElementById("manualtimemsg").textContent = "";
        }
        const selectedTime = new Date(newTime);
        document.getElementById("manualyear").value = selectedTime.getFullYear();
        document.getElementById("manualmonth").value = Number(selectedTime.getMonth());
        document.getElementById("manualday").value = selectedTime.getDate();
        document.getElementById("manualhour").value = selectedTime.getHours();
        document.getElementById("manualminute").value = selectedTime.getMinutes();
        return true;
      }
      function testTemperature() {
        const resultSpan = document.getElementById("tempresult");
        if (resultSpan) resultSpan.innerText = "Reading...";

        fetch('/testtemp')
          .then(response => {
            if (!response.ok) throw new Error("Network error");
            return response.text(); // Read the plain text string sent by the ESP32
          })
          .then(data => {
            // The 'data' variable now holds temperature string (e.g., "72.5")
            const correction = parseFloat(document.getElementById("tempcorrect").value) || 0.0;
            const newTemp = parseFloat(data) + correction;
            const correctedTag = (correction !== 0) ? " <i>(corrected)</i>" : "";
            const amPmVal = document.querySelector('input[name="tempsymbol"]:checked');
            const unit = (amPmVal && amPmVal.value == 12) ? " C" : " F";
            if (resultSpan) {
              resultSpan.innerHTML = newTemp.toFixed(1) + "&deg;" + unit + correctedTag;
            } else {
              alert("Current Temperature: " + newTemp + " °"); // Fallback if no span exists
            }
          })
          .catch(error => {
            console.error("Failed to read temperature:", error);
            if (resultSpan) resultSpan.innerText = "Error reading sensor";
          });        
      }
      document.addEventListener("DOMContentLoaded", function() {
        fetchData("all");
        const toggleIds = ["ampmind", "autosync"];
        toggleIds.forEach(id => {
          const toggle = document.getElementById(id);
          if (toggle) {
            updateToggleVisual(toggle);
            toggle.addEventListener("change", function() {
              updateToggleVisual(this);
            });
          }
        });
      });

      document.getElementById("frmtime").addEventListener("submit", async function (event) {
        event.preventDefault();
        const frm = document.getElementById("frmtime");
        const btnVal = event.submitter.value;
        if (btnVal == "save_time") {
          var okToReboot = confirm("Time options will be saved and controller will REBOOT.\n\n Continue?");
          if (okToReboot) {
            this.action = "/timetempapply?whichData=time";
            this.submit();
          }
          return;
        } else if (btnVal == "set_time") {
          if (setCurTime()) {
            const yearValue = Number(document.getElementById("manualyear").value);
            const monthValue = Number(document.getElementById("manualmonth").value);
            const dayValue = Number(document.getElementById("manualday").value);
            const hourValue = Number(document.getElementById("manualhour").value);
            const minuteValue = Number(document.getElementById("manualminute").value);
            const errMsg = document.getElementById("manualtimemsg");
            const timeData = {
              newyear: yearValue,
              newmonth: monthValue,
              newday: dayValue,
              newhour: hourValue,
              newminute: minuteValue
            };
            fetch("/settime", {
              method: "POST",
              headers: {
                "Content-Type": "application/json",
              },
              body: JSON.stringify(timeData),
            })
            .then(response => {
              if (response.ok) {
                errMsg.style = "color: green;"
                errMsg.textContent = "Time successfully set.";
              } else {
                errMsg.style = "color: red;"
                errMsg.textContent = "Time could not be set.  Check date/time values.";
              }
            });
          }
        }
      });
      document.getElementById("frmtemp").addEventListener("submit", async function (event) {
        event.preventDefault();
        const frm = document.getElementById("frmtemp");
        const btnVal = event.submitter.value;
        if (btnVal == "test_temp") {

        } else if (btnVal == "save_temp") {
          var okToReboot = confirm("Temperature options will be saved and controller will REBOOT.\n\n Continue?");
          if (okToReboot) {
            this.action = "/timetempapply?whichData=temp";
            this.submit();
          }
          return;
        }
      });
      function saveAll() {
        var okToReboot = confirm("ALL changes on the page will be saved and controller will REBOOT.\n\n Continue?");
        if (okToReboot) {
          const combinedForm = document.createElement('form');
          combinedForm.method = 'post';
          combinedForm.action = '/timetempapply?whichData=all';
          // Gather the data from both existing forms
          const dataTime = new FormData(document.getElementById('frmtime'));
          const dataTemp = new FormData(document.getElementById('frmtemp'));
          // Helper function to copy fields into the new combined form
          function appendDataToForm(formData) {
            for (const [key, value] of formData.entries()) {
              const hiddenInput = document.createElement('input');
              hiddenInput.type = 'hidden';
              hiddenInput.name = key;
              hiddenInput.value = value;
              combinedForm.appendChild(hiddenInput);
            }
          }
          // Inject the fields from both forms
          appendDataToForm(dataTime);
          appendDataToForm(dataTemp);
          // Append to the document and submit
          document.body.appendChild(combinedForm);
          combinedForm.submit();
        }
      }
    </script>
)literal";

// ------------------------
//  TIME/TEMP UPDATED PAGE
// ------------------------
const char *posttimetemp = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Hardware Settings Submitted</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1 id="topheading" style="color: #1e5c14;">*VAR_APP_NAME* Time/Temperature Settings Updated</h1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <h2 id="subheading" style="color: #0d4d08;">Time and/or Temperature changes saved to configuration file.</h2><br>
    The device will automatically reboot.<br><br> 
    After the boot(s) completes, you may:<br><br>
    <button type="button" id="btnmain" style="text-align: center; font-size: 16px; border-radius: 8px; width: 160px; height: 45px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">Return to Main Page</button><br><br>
    <i>Do not use the browser back button as the page may not reflect most recent data.</i><br>
)literal";

// ===========================
//   DISPLAY SETUP & OPTIONS
// ===========================
const char *displaypage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Startup Settings</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* System and Startup Settings</H1>
    Firmware Version: *VAR_CURRENT_VER*<br><br>
    <button type="button" id="btnmain" style="text-align: center; background-color:#ADC6C7; font-size: 14px; border-radius: 8px; width: 150px; height: 35px;"
             onclick="location.href = '/';"><< Return to Main</button><br><br>   
    <table style="border: 1px solid black; color: #000088;">
    <tr><td>&nbsp;&bull; These are <b>DEFAULT</b> settings applied to the system at boot time.</td></tr>
    <tr><td>&nbsp;&bull; Values may not necessarily match the current <i>ACTIVE</i> state.</td></tr>
    <tr><td>&nbsp;&bull; No changes are made to the system until you click the 'Save & Reboot' button.</td></tr>
    </table>
    <h2 style="color: #640494;">General Display Settings</h2>
    <h3 style="text-decoration: underline; margin-bottom: 8px;">Modes and Brightness</h3>
    <form id="frmdisplay" action="/displayapply" method="POST">
      <table border="0">
        <tr>
          <td>Starting Mode:</td>
          <td><select id="clockmode" name="clockmode"></select></td>
          <td><span id="clockmodemsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Default Brightness:</td>
          <td><input type="range" id="brightness" name="brightness" min="0" max="255" step="1" title="Set brightness level when system is active" value="64" 
              style="width: 100%;" oninput="document.getElementById('brightnessval').textContent = (this.value < 3) ? this.value + ' (Warning: LEDs may not illuminate)' : this.value"></td>
          <td>&nbsp;<span id="brightnessval" name="brightnessval" style="color: indigo; font-weight: bold;">64</span></td>
        </tr>
      </table>
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Default Colors</h3>
      These are just the values loaded at boot.  You may change any <i>ACTIVE</i> color via the mode settings.<br>
      <table border="0">
        <tr>
          <td colspan="2" style="color: #eded00; background-color: #656565"><b>Clock &amp; Time</b></td>
        </tr><tr>
          <td>Time Color:</td>
          <td><input type="color" id="clockcolor" name="clockcolor" style="width: 80px;" value="#0000ff"></td>
          <td><span id="clockcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>PM Indicator Color:</td>
          <td><input type="color" id="pmdotcolor" name="pmdotcolor" style="width: 80px;" value="#0000ff"></td>
          <td><span id="pmdotcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td colspan="2" style="color: #eded00; background-color: #656565"><b>Dates</b></td>
        </tr><tr>
          <td>Date Month Color:</td>
          <td><input type="color" id="datemocolor" name="datemocolor" style="width: 80px;" value="#00ffff"></td>
          <td><span id="datemomsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Date Day Color:</td>
          <td><input type="color" id="datedaycolor" name="datedaycolor" style="width: 80px;" value="#ff00ff"></td>
          <td><span id="datedaymsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td colspan="2" style="color: #eded00; background-color: #656565"><b>Temperatures</b></td>
        </tr><tr>
          <td>Indoor Temp Color:</td>
          <td><input type="color" id="tempintcolor" name="tempintcolor" style="width: 80px;" value="#ff0000"></td>
          <td><span id="tempintcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Outdoor Temp Color:</td>
          <td><input type="color" id="tempextcolor" name="tempextcolor" style="width: 80px;" value="#00ff00"></td>
          <td><span id="tempextcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td colspan="2" style="color: #eded00; background-color: #656565"><b>Countdown Timer</b></td>
        </tr><tr>
          <td>Paused Color:</td>
          <td><input type="color" id="countpausedcolor" name="countpausedcolor" style="width: 80px;" value="#ff8000"></td>
          <td><span id="countpausedcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Running Color:</td>
          <td><input type="color" id="countcolor" name="countcolor" style="width: 80px;" value="#00ff00"></td>
          <td><span id="countcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Final Min Color:</td>
          <td><input type="color" id="countfinalmincolor" name="countfinalmincolor" style="width: 80px;" value="#ff0000"></td>
          <td><span id="countfinalmincolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td colspan="2" style="color: #eded00; background-color: #656565"><b>Scoreboard Colors</b></td>
        </tr><tr>
          <td>Left Score Color:</td>
          <td><input type="color" id="scoreleftcolor" name="scoreleftcolor" style="width: 80px;" value="#ff0000"></td>
          <td><span id="scoreleftcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Right Score Color:</td>
          <td><input type="color" id="scorerightcolor" name="scorerightcolor" style="width: 80px;" value="#00ff00"></td>
          <td><span id="scorerightcolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td colspan="2" style="color: #eded00; background-color: #656565"><b>Text Colors</b></td>
        </tr><tr>
          <td>Line One Color:</td>
          <td><input type="color" id="textonecolor" name="textonecolor" style="width: 80px;" value="#ff0000"></td>
          <td><span id="textonecolormsg" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>Line Two Color:</td>
          <td><input type="color" id="texttwocolor" name="texttwocolor" style="width: 80px;" value="#0000ff"></td>
          <td><span id="texttwocolormsg" style="color: red;">&nbsp;</span></td>
        </tr>
      </table>
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Countdown Timer Defaults</h3>
      These are the default starting values for the countdown timer.  Max starting time: 99:59.<br><br>
      <table border="0">
        <tr>
          <td>Starting Time:</td>
          <td><input type="text" id="countmin" name="countmin" inputmode="numeric" pattern="[0-9]*" style="width: 38px; text-align: right;" value="0" 
                onchange="formatTimeField(this, 0, 99)" onblur="formatTimeField(this, 0, 99)">:</td>
          <td><input type="text" id="countsec" name="countsec" inputmode="numeric" pattern="[0-9]*" style="width: 38px;" value="0"
                onchange="formatTimeField(this, 0, 59)" onblur="formatTimeField(this, 0, 59)"></td>
          <td><span id="countmsg"style="color: #000088;">&nbsp;(min:sec)</span></td>
        </tr>
      </table>
      <table border="0">
        <tr>
          <td>Sound Buzzer:</td>
          <td><input type="checkbox" id="countbuzzer" name="countbuzzer" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; 
                 background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1; border-radius: 20px; cursor: pointer; 
                 outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="countbuzzermsg"style="color: red;">&nbsp;</span></td> 
        </tr>
      </table>
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Scoreboard Defaults</h3>
      Starting scores for scoreboard mode.  Note that you may opt to have scores <i>decrease</i> instead of increase.<br><br>
      <table border="0">
        <tr>
          <td style="text-align: center;">&ensp;Left Score&ensp;</td>
          <td style="text-align: center;">&ensp;Right Score&ensp;</td>
          <td>&nbsp;</td>
        </tr><tr>
          <td style="text-align: center;"><input type="number" id="scoreleft" name="scoreleft" min="0" max="99" step="1" style="width: 38px; text-align: center;" value="0"></td> 
          <td style="text-align: center;"><input type="number" id="scoreright" name="scoreright" min="0" max="99" step="1" style="width: 38px; text-align: center;" value="0"></td> 
        </tr>
      </table>
      <table border="0">
        <tr>
          <td>Use Decreasing Scores:</td>
          <td><input type="checkbox" id="scoredirdown" name="scoredirdown" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; 
                  background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1; border-radius: 20px; cursor: pointer; 
                  outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"></td>
          <td><span id="scoredirmsg"style="color: red;">&nbsp;</span></td> 
        </tr>
      </table>
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Text Mode Defaults</h3>
      Valid characters: Letters, numbers and some characters.  See documentation.<br>
      Use '&' to insert a space at start or end of text.<br><br> 
      <table border="0">
      <tr>
        <td>Text Line One:</td>
        <td><input type="text" id="textone" name="textone" maxlength="4" style="width: 60px;" oninput="filterAsciiText(this)"></td>
        <td><span id="textonemsg" style="color: red;">&nbsp</span></td>
      </tr><tr>
        <td>Text Line Two:</td>
        <td><input type="text" id="texttwo" name="texttwo" maxlength="4" style="width: 60px;" oninput="filterAsciiText(this)"></td>
        <td><span id="texttwomsg" style="color: red;">&nbsp</span></td>
      </tr><tr>
          <td>Row Interval:</td>
          <td><input type="range" id="textrowint" name="textrowint" min="1" max="10" step="1" title="Set speed of alternating text rows" value="1" 
              style="width: 100%;" oninput="document.getElementById('textrowintval').textContent = (this.value < 2) ? this.value + ' second' : this.value + ' seconds'"></td>
          <td>&nbsp;<span id="textrowintval" name="textrowintval" style="color: indigo;">1</span></td>
      </tr><tr>
        <td>Default Effect:</td>
        <td><select id="texteffect" name="texteffect"></select></td>
        <td><span id="texteffectmsg" style="color: red;">&nbsp;</span></td>
      </tr><tr>
        <td>Effect Speed:</td>
        <td><input type="range" id="textspeed" name="textspeed" min="1" max="10" step="1" title="Set speed for selected effect" value="5" 
              style="width: 100%;" oninput="document.getElementById('textspeedval').textContent = this.value"></td>
        <td>&nbsp;<span id="textspeedval" name="textspeedval" style="color: indigo; font-weight: bold;">5</span></td> 
      </tr>
      </table>
      <h3 style="text-decoration: underline; margin-bottom: 8px;">Alternating Display Cycle Times</h3>
      These refer to Dual-Mode Options and Reminders. For alternating time modes, time is always 'primary'.<br>
      <i>(Example: To show reminders for 2 seconds once per minute, set primary to 60 and alternate to 2)</i><br><br>
      <table border="0">
        <tr>
          <td>Primary Mode Cycle Time:</td>
          <td><input type="number" id="primmodetime" name="primmodetime" min="1" max="120" step="1" style="width: 40px;" value="10"></td>
          <td>&nbsp;seconds (1-120)</td>
          <td><span id="primtimemsg" style="color: red">&nbsp;</span></td>
        </tr><tr>
          <td>Alternate Mode Cycle Time:</td>
          <td><input type="number" id="altmodetime" name="altmodetime" min="1" max="30" step="1" style="width: 40px;" value="2"></td>
          <td>&nbsp;seconds (1-30)</td>
          <td><span id="alttimemsg" style="color: red">&nbsp;</span></td>
        </tr>
      </table>
      <br>
      <table>
        <tr>
          <td><button type="button" id="btnreset" name="btnreset" title="Reset all values to current saved defaults" 
               style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#e0df80;"
               onclick="document.location='http://*IPADDR*/display'">Reset</button>&nbsp&nbsp;</td>
          <td><button type="submit" id="btnsubmit" title="Save current changes to config and reboot controller" 
               style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#FAADB7;">
               Save & Reboot</button>&nbsp&nbsp;</td>
        </tr>
      </table>
      <!-- Hidden fields for checkboxes -->
      <input type="hidden" id="countbuzzerval" name="countbuzzerval" value="0">
      <input type="hidden" id="scoredirdownval" name="scoredirdownval" value="0">
    </form>
    <script>
      function fetchData() {
        fetch("/displayjson")
          .then(response => response.json())
          .then(data => {
            const countBuzzerChk = Number(data.count_buzzer);
            const scoreDownChk = Number(data.score_dir_down);
            const textInterval = Number(data.text_row_interval);
            document.getElementById("brightness").value = Number(data.brightness);
            if (Number(data.brightness) < 3) {
              document.getElementById("brightnessval").textContent = data.brightness + " (Warning: LEDs may not illuminate)";
            } else {
              document.getElementById("brightnessval").textContent = Number(data.brightness);
            }
            document.getElementById("primmodetime").value = Number(data.prim_mode_time);
            document.getElementById("altmodetime").value = Number(data.alt_mode_time);
            document.getElementById("textone").value = data.text_one;
            document.getElementById("texttwo").value = data.text_two;
            document.getElementById("textrowint").value = textInterval;
            document.getElementById("textrowintval").textContent = ((textInterval < 2) ? textInterval + " second" : textInterval + " seconds");
            document.getElementById("textspeed").value = Number(data.text_speed);
            document.getElementById("textspeedval").textContent = Number(data.text_speed);
            document.getElementById("clockcolor").value = data.clock_color;
            document.getElementById("pmdotcolor").value = data.pm_dot_color;
            document.getElementById("datemocolor").value = data.date_mo_color;
            document.getElementById("datedaycolor").value = data.date_day_color;
            document.getElementById("tempintcolor").value = data.temp_int_color;
            document.getElementById("tempextcolor").value = data.temp_ext_color;
            document.getElementById("countcolor").value = data.count_color;
            document.getElementById("countpausedcolor").value = data.count_paused_color;
            document.getElementById("countfinalmincolor").value = data.count_finalmin_color;
            document.getElementById("scoreleftcolor").value = data.score_left_color;
            document.getElementById("scorerightcolor").value = data.score_right_color;
            document.getElementById("textonecolor").value = data.text_one_color;
            document.getElementById("texttwocolor").value = data.text_two_color;
            document.getElementById("countmin").value = Number(data.count_min);
            document.getElementById("countsec").value = Number(data.count_sec);
            document.getElementById("scoreleft").value = Number(data.score_left);
            document.getElementById("scoreright").value = Number(data.score_right);
            //Checkboxes
            document.getElementById("countbuzzer").checked = (countBuzzerChk == 1);
            document.getElementById("scoredirdown").checked = (scoreDownChk == 1);
            document.getElementById("countbuzzerval").value = countBuzzerChk;
            document.getElementById("scoredirdownval").value = scoreDownChk;
            //Populate dropdowns
            const modeSelect = document.getElementById("clockmode")
            const effectSelect = document.getElementById("texteffect");
            modeSelect.innerHTML = "";
            if (data.modes) {
              data.modes.forEach(mode => {
                const option = document.createElement("option");
                option.value = mode.indexnum;
                option.textContent = mode.modename;
                modeSelect.appendChild(option);
              });
              modeSelect.value = data.clock_mode;
            }
            effectSelect.innerHTML = "";
            if (data.effects) {
              data.effects.forEach(effect => {
                const option = document.createElement("option");
                option.value = effect.indexnum;
                option.textContent = effect.effectname;
                effectSelect.appendChild(option);
              });
              effectSelect.value = data.text_effect;
            }
            const buzzerEnabled = Number(data.use_buzzer);
            const buzzerSlider = document.getElementById("countbuzzer");
            if (buzzerEnabled == 1) {
              updateToggleVisual(buzzerSlider);
              document.getElementById("countbuzzermsg").textContent = "";
            } else {
              buzzerSlider.checked = false;
              buzzerSlider.disabled = true;
              document.getElementById("countbuzzerval").value = 0;
              document.getElementById("countbuzzermsg").textContent = "Buzzer disabled under Hardware Settings";
            }
            updateToggleVisual(document.getElementById("scoredirdown"));
            formatTimeField(document.getElementById("countmin"));
            formatTimeField(document.getElementById("countsec"));
          })
          .catch(error => console.error("Error fetching data:", error));
      }
      function updateToggleVisual(ctrl) {
        // Swaps the radial gradient background depending on the .checked state
        const isChecked = (ctrl.checked);
        ctrl.style.background = isChecked 
          ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' 
          : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
        if (ctrl.id === "countbuzzer") {
           document.getElementById("countbuzzerval").value = (isChecked ? 1 : 0);
        } else if (ctrl.id === "scoredirdown") {
          document.getElementById("scoredirdownval").value = (isChecked ? 1 : 0);
        } 
      }
      function filterAsciiText(inputField) {
        inputField.value = inputField.value.replace(/[^\x20-\x5F\x61-\x7A]/g, '');
      }
      function formatTimeField(input, min, max) {
        let val = input.value.replace(/\D/g, '');  //Remove non-numeric
        if (val === '') val = '0';
        let num = parseInt(val, 10);
        if (num < min) num = min;
        if (num > max) num = max;
        input.value = ((input.id == "countsec") ? String(num).padStart(2, '0') : String(num));
      }
      document.addEventListener("DOMContentLoaded", function() {
        fetchData();
        const toggleIds = ["countbuzzer", "scoredirdown"];
        toggleIds.forEach(id => {
          const toggle = document.getElementById(id);
          if (toggle) {
            updateToggleVisual(toggle);
            toggle.addEventListener("change", function() {
              updateToggleVisual(this);
            });
          }
        });
       });
      document.getElementById("frmdisplay").addEventListener("submit", async function (event) {
        event.preventDefault();
        var okToSave = confirm("Save all settings?  Controller will reboot!");
        if (okToSave) {
          this.action = "/displayapply";
          this.method = "POST";
          this.submit();
          return;
        }
      });
    </script>
)literal";

// ------------------------
//   DISPLAY UPDATED PAGE
// ------------------------
const char *postdisplay = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Hardware Settings Submitted</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1 id="topheading" style="color: #1e5c14;">*VAR_APP_NAME* Default System Startup Settings Updated</h1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <h2 id="subheading" style="color: #0d4d08;">System Startup changes saved to configuration file.</h2><br>
    The device will automatically reboot.<br><br> 
    After the boot(s) completes, you may:<br><br>
    <button type="button" id="btnmain" style="text-align: center; font-size: 16px; border-radius: 8px; width: 160px; height: 45px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">Return to Main Page</button><br><br>
    <i>Do not use the browser back button as the page may not reflect most recent data.</i><br>
)literal";

// ===========================
//   REMINDER SETUP & CONFIG
// ===========================
const char *reminderpage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Reminders</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Reminder Setup</H1>
    Firmware Version: *VAR_CURRENT_VER*<br><br>
    <button type="button" id="btnmain" style="text-align: center; background-color:#ADC6C7; font-size: 14px; border-radius: 8px; width: 150px; height: 35px;"
             onclick="location.href = '/';"><< Return to Main</button><br><br>   
    
    <h2 style="color: #640494;">Current Reminders</h2>
    <table border="1" cellpadding="5" style="border-collapse: collapse; text-align: center; width: 100%; max-width: 650px; background-color: #f4f4f4;">
      <thead>
        <tr style="background-color: #ADC6C7;">
          <th>Enabled</th>
          <th>Name</th>
          <th>Repeats</th>
          <th>Text 1</th>
          <th>Text 2</th>
          <th>Action</th>
        </tr>
      </thead>
      <tbody id="rem_tbody">
        <tr><td colspan="6">Loading reminders...</td></tr>
      </tbody>
    </table>

    <div id="edit_section" style="display: none; margin-top: 20px; padding: 15px; border: 2px solid #640494; border-radius: 8px; max-width: 500px; background-color: #e6e6e6;">
      <h2 style="margin-top: 0; margin-bottom: 5px;" color: #640494;">Edit Slot <span id="lbl_editing"></span></h2>
      <i>See the <a href="https://resinchem.github.io/Mini-Clock-32/remindermain.html" target="_blank">Reminder Documentation</a> for setup details and options.</i><br><br>
      <form id="frmreminder">
        <table border="0">
          <tr>
            <td>Enable Reminder:</td>
            <td><input type="checkbox" id="rem_en" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                  #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;" onchange="updateToggleVisual(this)"></td>
          </tr><tr>
            <td>Override Power Off:</td>
            <td><input type="checkbox" id="rem_fw" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), 
                  #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;" onchange="updateToggleVisual(this)"></td>
          </tr><tr>
            <td>Reference Name:</td>
            <td colspan="2"><input type="text" id="rem_name" maxlength="15" style="width: 150px;" placeholder="e.g. Trash Day"></td>
          </tr>
        </table>

        <h3 style="text-decoration: underline; margin-bottom: 8px; margin-top: 15px;">Message and Color</h3>
        <table border="0">
          <tr>
            <td style="text-align: center;">Line 1</td>
            <td><input type="text" id="rem_t1" maxlength="4" style="width: 50px;" oninput="filterAsciiText(this)"></td>
            <td>Color: <input type="color" id="rem_c1" style="width: 80px;" value="#ff0000"></td>
          </tr><tr>
            <td style="text-align: center;">Line 2</td>
            <td><input type="text" id="rem_t2" maxlength="4" style="width: 50px;" oninput="filterAsciiText(this)" placeholder="(opt)"></td>
            <td>Color: <input type="color" id="rem_c2" style="width: 80px;" value="#0000ff"></td>
          </tr>
        </table>

        <h3 style="text-decoration: underline; margin-bottom: 8px; margin-top: 15px;">Schedule & Repeat</h3>
        <table border="0">
          <tr>
            <td>Repeat Rule:</td>
            <td>
              <select id="rem_rtype" onchange="updateUI()">
                <option value="0">One-Time Event</option>
                <option value="1">Weekly</option>
                <option value="2">Monthly (Specific Day)</option>
                <option value="3">Monthly (Nth Weekday)</option>
                <option value="4">Annual Event</option>
                <option value="5">Set Day Interval</option>
              </select>
            </td>
          </tr>
        </table>

        <div id="div_date" style="display: none; margin-top: 8px;">
          <span id="lbl_date">Target Date (Y-M-D):</span> 
          <span id="span_yr"><input type="number" id="rem_yr" min="2024" max="2099" style="width: 55px;" placeholder="YYYY"> - </span>
          <span id="span_mo"><input type="number" id="rem_mo" min="1" max="12" style="width: 40px;" placeholder="MM"></span>
          <span id="span_sep"> - </span>
          <span id="span_da"><input type="number" id="rem_da" min="1" max="99" style="width: 40px;" placeholder="DD"></span><br>
          <span id="date_hint" style="color: #000088; font-size: 14px;">&nbsp;</span>
        </div>

        <div id="div_weekdays" style="display: none; margin-top: 8px; background-color: #f4f4f4; padding: 5px; border-radius: 5px;">
          <label><input type="checkbox" id="chk_d0" value="0">S</label>&nbsp;
          <label><input type="checkbox" id="chk_d1" value="1">M</label>&nbsp;
          <label><input type="checkbox" id="chk_d2" value="2">T</label>&nbsp;
          <label><input type="checkbox" id="chk_d3" value="3">W</label>&nbsp;
          <label><input type="checkbox" id="chk_d4" value="4">T</label>&nbsp;
          <label><input type="checkbox" id="chk_d5" value="5">F</label>&nbsp;
          <label><input type="checkbox" id="chk_d6" value="6">S</label>
        </div>

        <div id="div_wom" style="display: none; margin-top: 8px;">
          Occurrence: 
          <select id="rem_wom">
            <option value="1">1st</option>
            <option value="2">2nd</option>
            <option value="3">3rd</option>
            <option value="4">4th</option>
            <option value="5">5th</option>
            <option value="99">Last</option>
          </select>
        </div>

        <div id="div_interval" style="display: none; margin-top: 8px;">
          Trigger Every: <input type="number" id="rem_int" min="1" max="999" style="width: 50px;"> days
        </div>

        <h3 style="text-decoration: underline; margin-bottom: 8px; margin-top: 15px;">Active Time Window</h3>
        <table border="0">
          <tr>
            <td>Start Time:</td>
            <td>
              <input type="text" id="sh" inputmode="numeric" maxlength="2" style="width: 25px; text-align: center;" onblur="formatTimeField(this,0,23)"> : 
              <input type="text" id="sm" inputmode="numeric" maxlength="2" style="width: 25px; text-align: center;" onblur="formatTimeField(this,0,59)">
            </td>
          </tr><tr>
            <td>End Time:</td>
            <td>
              <input type="text" id="eh" inputmode="numeric" maxlength="2" style="width: 25px; text-align: center;" onblur="formatTimeField(this,0,23)"> : 
              <input type="text" id="em" inputmode="numeric" maxlength="2" style="width: 25px; text-align: center;" onblur="formatTimeField(this,0,59)">
            </td>
          </tr>
        </table>
        <span style="color: #000088; font-size: 14px;">*Use 24-hour format. End Time must be later than Start (or 00:00 for no end).</span>

        <div id="audio_section">
          <h3 style="text-decoration: underline; margin-bottom: 8px; margin-top: 15px;">Audio Alerts</h3>
          <table border="0">
            <tr>
              <td>Buzzer Duration:</td>
              <td><input type="number" id="rem_bdur" min="0" max="5" style="width: 30px;"> sec <i>(0 to disable, max 5)</i></td>
            </tr>
            <tr>
              <td>Repeat Buzzer Every:</td>
              <td>
                <input type="number" id="rem_bmin" min="0" max="60" style="width: 30px;" onblur="formatTimeField(this,0,60)">&nbsp;<b>:</b>
                <input type="number" id="rem_bsec" min="0" max="59" style="width: 30px;" onblur="formatTimeField(this,0,59)"> min:sec <i>(0:00 to disable)</i>
              </td>
            </tr>
          </table>
          <span id="audio_hint" style="color: #856404; font-size: 14px; display: none;">*Buzzer is disabled globally in Hardware Settings.</span>
        </div>
        <br>
        <button type="button" id="btn_save" title="Apply changes and save to controller" 
                style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#FAADB7;" 
                onclick="saveSlot()">Save Reminder</button>
        <button type="button" id="btn_cancel" title="Discard changes and close" 
                style="text-align: center; font-size: 16px; border-radius: 8px; width: 100px; height: 40px; background-color:#bbbbbb;" 
                onclick="closeEditor()">Cancel</button>
        <button type="button" id="btn_clear" title="Clear this slot entirely" 
                style="text-align: center; font-size: 16px; border-radius: 8px; width: 100px; height: 40px; background-color:#fa0f2e; color: #fff; float: right;" 
                onclick="clearSlot()">Clear Slot</button>
      </form>
    </div>
    <br><span id="rem_msg" style="color: green; font-weight: bold; font-size: 16px;"></span>
    <script>
      let remData = [];
      let globalBuzzer = 0;
      let currentEditIndex = -1;
      let userDateFormat = 0; // 0 = MMDD, 1 = DDMM
      // Fetch JSON Payload on Load
      document.addEventListener("DOMContentLoaded", () => {
        fetch('/reminderjson')
          .then(response => response.json())
          .then(data => {
            remData = data.reminders;
            globalBuzzer = data.global_buzzer;
            userDateFormat = data.date_format;
            // Reorder Date Fields for International Format (DDMM)
            if (userDateFormat === 1) {
              let moSpan = document.getElementById("span_mo");
              let daSpan = document.getElementById("span_da");
              // Move the Day span to be immediately before the Month span
              moSpan.parentNode.insertBefore(daSpan, moSpan);
            }
            renderTable();
            if (globalBuzzer === 0) document.getElementById('audio_hint').style.display = 'block';
          })
          .catch(error => console.error("Error loading reminders:", error));
      });

      // Build the Summary Table
      function renderTable() {
        const tbody = document.getElementById("rem_tbody");
        tbody.innerHTML = "";
        const repLabels = ["One-Time", "Weekly", "Monthly Date", "Monthly WkDay", "Annual", "Interval"];
        for (let i = 0; i < 10; i++) {
          let r = remData[i];
          let hasData = (r.nm !== "");
          let tr = document.createElement("tr");
          // Enabled Toggle
          let tdEn = document.createElement("td");
          if (hasData) {
            let bg = (r.en == 1) ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
            tdEn.innerHTML = `<input type="checkbox" onchange="tableToggleEnable(${i}, this)" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: ${bg}; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;" ${r.en == 1 ? 'checked' : ''}>`;
          }
          tr.appendChild(tdEn);
          // Name
          let tdNm = document.createElement("td");
          tdNm.textContent = hasData ? r.nm : "Empty Slot";
          if (!hasData) tdNm.style.color = "#888";
          tr.appendChild(tdNm);
          // Repeats
          let tdRep = document.createElement("td");
          tdRep.textContent = hasData ? repLabels[r.rT] : "-";
          tr.appendChild(tdRep);
          // Text 1 & 2
          let tdT1 = document.createElement("td");
          tdT1.textContent = hasData ? r.t1 : "-";
          if (hasData) { tdT1.style.fontWeight = "bold"; }
          tr.appendChild(tdT1);
          let tdT2 = document.createElement("td");
          tdT2.textContent = hasData ? r.t2 : "-";
          if (hasData) { tdT2.style.fontWeight = "bold"; }
          tr.appendChild(tdT2);
          // Actions
          let tdAct = document.createElement("td");
          let btnEdit = `<button type="button" onclick="openEditor(${i})" style="font-size:14px; border-radius:4px; cursor:pointer;">Edit</button>`;
          let btnUp = `<button type="button" onclick="moveUp(${i})" style="font-size:14px; border-radius:4px; cursor:pointer;" ${i === 0 ? 'disabled' : ''}>&#9650;</button>`;
          let btnDown = `<button type="button" onclick="moveDown(${i})" style="font-size:14px; border-radius:4px; cursor:pointer;" ${i === 9 ? 'disabled' : ''}>&#9660;</button>`;
          tdAct.innerHTML = `${btnEdit} ${btnUp} ${btnDown}`;
          tr.appendChild(tdAct);
          tbody.appendChild(tr);
        }
      }
      // Action Handlers (Auto-Commit)
      function showMessage(msg) {
        let el = document.getElementById("rem_msg");
        el.textContent = msg;
        setTimeout(() => el.textContent = "", 3000);
      }

      function submitAllReminders() {
        fetch('/reminderapply', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ reminders: remData })
        })
        .then(res => { if (res.ok) showMessage("Changes saved to config."); })
        .catch(err => console.error("Save failed", err));
      }

      function tableToggleEnable(idx, ctrl) {
        remData[idx].en = ctrl.checked ? 1 : 0;
        updateToggleVisual(ctrl);
        if (currentEditIndex === idx) {
          document.getElementById("rem_en").checked = ctrl.checked;
          updateToggleVisual(document.getElementById("rem_en"));
        }
        submitAllReminders();
      }

      function moveUp(idx) {
        if (idx > 0) {
          let temp = remData[idx];
          remData[idx] = remData[idx - 1];
          remData[idx - 1] = temp;
          renderTable();
          submitAllReminders();
        }
      }

      function moveDown(idx) {
        if (idx < 9) {
          let temp = remData[idx];
          remData[idx] = remData[idx + 1];
          remData[idx + 1] = temp;
          renderTable();
          submitAllReminders();
        }
      }

      // Form Editor Logic
      function openEditor(idx) {
        currentEditIndex = idx;
        document.getElementById("lbl_editing").textContent = (idx + 1);
        let r = remData[idx];
        let isNew = (r.nm === "");
        document.getElementById("rem_en").checked = isNew ? true : (r.en === 1);
        updateToggleVisual(document.getElementById("rem_en"));
        document.getElementById("rem_fw").checked = (r.fw === 1);
        updateToggleVisual(document.getElementById("rem_fw"));
        document.getElementById("rem_name").value = r.nm;
        document.getElementById("rem_t1").value = r.t1;
        document.getElementById("rem_t2").value = r.t2;
        document.getElementById("rem_c1").value = r.c1;
        document.getElementById("rem_c2").value = r.c2;
        document.getElementById("rem_rtype").value = r.rT;
        let today = new Date();
        document.getElementById("rem_yr").value = (r.sYr > 0) ? r.sYr : (isNew ? today.getFullYear() : "");
        document.getElementById("rem_mo").value = isNew ? (today.getMonth() + 1) : r.sMo;
        document.getElementById("rem_da").value = (r.sDa === 99) ? "" : (isNew ? today.getDate() : r.sDa);        
        for (let i = 0; i < 7; i++) {
          document.getElementById("chk_d" + i).checked = ((r.rD & (1 << i)) !== 0);
        }
        document.getElementById("rem_wom").value = r.wom;
        document.getElementById("rem_int").value = (r.intD > 0) ? r.intD : "";
        document.getElementById("sh").value = String(r.sHr).padStart(2, '0');
        document.getElementById("sm").value = String(r.sMi).padStart(2, '0');
        document.getElementById("eh").value = String(r.eHr).padStart(2, '0');
        document.getElementById("em").value = String(r.eMi).padStart(2, '0');
        document.getElementById("rem_bdur").value = r.bDur;
        document.getElementById("rem_bmin").value = Math.floor((r.bInt || 0) / 60);
        document.getElementById("rem_bsec").value = String((r.bInt || 0) % 60).padStart(2, '0');
        updateUI();
        document.getElementById("edit_section").style.display = "block";
        document.getElementById("edit_section").scrollIntoView({ behavior: 'smooth' });
      }

      function closeEditor() {
        document.getElementById("edit_section").style.display = "none";
        currentEditIndex = -1;
      }

      function clearSlot() {
        if (confirm("Are you sure you want to clear this slot completely?")) {
          remData[currentEditIndex] = { en: 0, fw: 0, nm: "", t1: "", t2: "", c1: "#FF0000", c2: "#FF0000", rT: 0, rD: 0, wom: 0, intD: 0, sYr: 0, sMo: 1, sDa: 1, sHr: 0, sMi: 0, eHr: 0, eMi: 0, bDur: 0, bInt: 0, ld: 0 };
          closeEditor();
          renderTable();
          submitAllReminders();
        }
      }

      function saveSlot() {
        if (currentEditIndex === -1) return;
        let isEnabled = document.getElementById("rem_en").checked;
        let isForceWake = document.getElementById("rem_fw").checked;
        let nName = document.getElementById("rem_name").value.trim();
        let rType = parseInt(document.getElementById("rem_rtype").value);
         // Grab raw date strings to check if they are completely empty
        let sYrStr = document.getElementById("rem_yr").value;
        let sMoStr = document.getElementById("rem_mo").value;
        let sDaStr = document.getElementById("rem_da").value;
        let sYr = parseInt(sYrStr) || 0;
        let sMo = parseInt(sMoStr) || 0;
        let sDa = parseInt(sDaStr) || 0;
        let intD = parseInt(document.getElementById("rem_int").value) || 0;
        let bitmask = 0;
        for (let i = 0; i < 7; i++) {
          if (document.getElementById("chk_d" + i).checked) bitmask |= (1 << i);
        }
        let sH = parseInt(document.getElementById("sh").value) || 0;
        let sM = parseInt(document.getElementById("sm").value) || 0;
        let eH = parseInt(document.getElementById("eh").value) || 0;
        let eM = parseInt(document.getElementById("em").value) || 0;
        // ==========================================
        //  STRICT FORM VALIDATION (Applies to all saves)
        // ==========================================
        if (nName === "") {
          alert("A reminder must have a Reference Name to be saved.\nUse the 'Clear Slot' button if you wish to empty this slot completely.");
          return;
        }
        // Date validation based on Repeat Rule
        if (rType === 0 || rType === 5) { // Once or Interval
          if (sYr < 2024 || sMo < 1 || sMo > 12 || sDa < 1 || sDa > 31) {
            alert("Please enter a valid Year, Month, and Day.");
            return;
          }
          if (rType === 5 && intD < 1) {
            alert("Please enter a valid number of days for 'Trigger Every'.");
            return;
          }
        } else if (rType === 1 || rType === 3) { // Weekly or Nth Weekday
          if (bitmask === 0) {
            alert("Please select at least one day of the week.");
            return;
          }
        } else if (rType === 2) { // Monthly Date
           if (sDaStr !== "" && (sDa < 1 || sDa > 31)) {
              alert("Please enter a valid Day (1-31) or leave blank for the last day.");
              return;
           }
        } else if (rType === 4) { // Annual
          if (sMo < 1 || sMo > 12 || sDa < 1 || sDa > 31) {
            alert("Please enter a valid Month and Day.");
            return;
          }
        }
        // Time Window validation
        if (!((eH === 0 && eM === 0) || ((sH * 60 + sM) < (eH * 60 + eM)))) {
          alert("Active Time Window: End Time must be later than Start Time (or 00:00 for infinite duration).");
          return;
        }
        // ==========================================
        // Validation passed, proceed to save
        // ==========================================
        let r = remData[currentEditIndex];
        r.en = isEnabled ? 1 : 0;
        r.fw = isForceWake ? 1 : 0;
        r.nm = nName;
        r.t1 = document.getElementById("rem_t1").value;
        r.t2 = document.getElementById("rem_t2").value;
        r.c1 = document.getElementById("rem_c1").value;
        r.c2 = document.getElementById("rem_c2").value;
        r.rT = rType;
        r.sYr = sYr;
        r.sMo = (sMo === 0) ? 1 : sMo; // Prevent 0 month fallback
        if (r.rT === 2 && sDaStr === "") {
          r.sDa = 99; // Treat blank day as "Last day of month"
        } else {
          r.sDa = (sDa === 0) ? 1 : sDa; 
        }
        r.rD = bitmask;
        r.wom = parseInt(document.getElementById("rem_wom").value) || 0;
        r.intD = intD;
        r.sHr = sH;
        r.sMi = sM;
        r.eHr = eH;
        r.eMi = eM;
        let bDur = Math.min(5, Math.max(0, parseInt(document.getElementById("rem_bdur").value) || 0));
        let bMin = parseInt(document.getElementById("rem_bmin").value) || 0;
        let bSec = parseInt(document.getElementById("rem_bsec").value) || 0;
        let bInt = Math.min(3600, Math.max(0, (bMin * 60) + bSec));
        if (bDur > 0 && bInt > 0 && bInt < bDur) {
          alert("Repeat interval (" + bInt + "s) cannot be shorter than the Buzzer Duration (" + bDur + "s)!\n\nSet Repeat to at least " + bDur + " sec, or 0:00 to disable repeating.");
          return;
        }
        r.bDur = bDur;
        r.bInt = bInt;
        r.ld = 0;
        closeEditor();
        renderTable();
        submitAllReminders();
      }

      // Visual/UI Helpers
      function updateUI() {
        let type = parseInt(document.getElementById("rem_rtype").value);
        let dateLabel = document.getElementById("lbl_date");
        // Define format strings based on user preference
        let fullDateFmt = (userDateFormat === 1) ? " (Y-D-M):" : " (Y-M-D):";
        let partDateFmt = (userDateFormat === 1) ? " (D-M):" : " (M-D):";
        document.getElementById("div_date").style.display = "none";
        document.getElementById("div_weekdays").style.display = "none";
        document.getElementById("div_wom").style.display = "none";
        document.getElementById("div_interval").style.display = "none";
        document.getElementById("date_hint").innerHTML = "&nbsp;";
        // Reset individual date fields to visible
        document.getElementById("span_yr").style.display = "inline-block";
        document.getElementById("span_mo").style.display = "inline-block";
        document.getElementById("span_sep").style.display = "inline-block";
        document.getElementById("span_da").style.display = "inline-block";

        if (type === 0) { // Once
          dateLabel.textContent = "Target Date" + fullDateFmt;
          document.getElementById("div_date").style.display = "block";
        } else if (type === 1) { // Weekly
          document.getElementById("div_weekdays").style.display = "inline-block";
        } else if (type === 2) { // Monthly Date
          dateLabel.textContent = "Day of Month:";
          document.getElementById("div_date").style.display = "block";
          document.getElementById("span_yr").style.display = "none"; 
          document.getElementById("span_mo").style.display = "none";
          document.getElementById("span_sep").style.display = "none"; 
          document.getElementById("date_hint").textContent = "Leave blank for last day of month.";
        } else if (type === 3) { // Monthly Nth Weekday
          document.getElementById("div_wom").style.display = "inline-block";
          document.getElementById("div_weekdays").style.display = "inline-block";
        } else if (type === 4) { // Annual
          dateLabel.textContent = "Annual Date" + partDateFmt;
          document.getElementById("div_date").style.display = "block";
          document.getElementById("span_yr").style.display = "none"; 
        } else if (type === 5) { // Interval
          dateLabel.textContent = "Anchor Date" + fullDateFmt;
          document.getElementById("div_interval").style.display = "block";
          document.getElementById("div_date").style.display = "block";
          document.getElementById("date_hint").textContent = "Select anchor date (first occurrence).";
        }
      }

      function updateToggleVisual(ctrl) {
        ctrl.style.background = ctrl.checked 
          ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' 
          : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
      }

      function formatTimeField(input, min, max) {
        let val = input.value.replace(/\D/g, ''); 
        if (val === '') val = '0';
        let num = parseInt(val, 10);
        if (num < min) num = min;
        if (num > max) num = max;
        input.value = String(num).padStart(2, '0');
      }
      
      function filterAsciiText(inputField) {
        inputField.value = inputField.value.replace(/[^\x20-\x5F\x61-\x7A]/g, '');
      }
    </script>
)literal";

// ============================
//   INTEGRATIONS & DISCOVERY
// ============================
const char *integratepage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: System Integrations</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Optional System Integrations</H1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <button type="button" id="btnreturn" style="text-align: center; background-color:#ADC6C7; font-size: 14px; border-radius: 8px; width: 140px; height: 35px;"
             onclick="location.href = '/';"><< Return to Main</button><br>       
    <form id="frmmqtt" data-lpignore="true" action="/integrateapply" method="post">
      <H2 style="text-decoration: underline;">MQTT Integration</H2>
      <ul style="color: #000088;">
        <li>ONLY enter this information if you already have an MQTT broker configured.</li>
        <li><i>When disabled, the IP address will be set to 0.0.0.0</i></li>
        <li><font color=red>Setting the IP address to "0.0.0.0" will also disable MQTT.</font></li>
      </ul>
      <table border="0">
        <tr>
          <td>Enable MQTT:</td>
          <td><input type="checkbox" id="enablemqtt" name="enablemqtt" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px),
           #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"
           onchange="updateToggleVisual(this)"></td>
          <td>&emsp;<span id="enablemqttmsg" style="color: #660d70; font-size: 16px; font-weight: bold; font-style: italic;">&nbsp;</span></td>
        </tr>
      </table><br>
      <input type="hidden" id="enablemqttval" name="enablemqttval" value="0">
      <table>
        <tr>
          <td><label for="mqttaddr1">Broker IP Address:</label></td>
          <td colspan="2"><input type="number" min="0" max="255" step="1" id="mqttaddr1" name="mqttaddr1" 
               style="width: 40px;" value="0" disabled>.
              <input type="number" min="0" max="255" step="1" id="mqttaddr2" name="mqttaddr2" style="width: 40px;" value="0" disabled>. 
              <input type="number" min="0" max="255" step="1" id="mqttaddr3" name="mqttaddr3" style="width: 40px;" value="0" disabled>.
              <input type="number" min="0" max="255" step="1" id="mqttaddr4" name="mqttaddr4" style="width: 40px;" value="0" disabled>
              <input type="text" id="mqttdisabled" name="mqttdisabled" style="color: #660d70; font-size: 16px; font-weight: bold; font-style: italic; border:none; background-color: #cccccc; 
                     user-select: none; pointer-events: none" tabindex="-1" value="Loading. Please wait..." readonly></td>
        </tr><tr>
          <td><label for="mqttport">MQTT Broker Port:</label></td>
          <td><input type="number" min="0" max="65535" step="1" id="mqttport" name="mqttport" style="width: 50px;" title="MQTT Port" value="1883" disabled></td>
          <td><span id="errmqttport" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>MQTT User Name:</label></td>
          <td><input type="text" id="cfg_u" name="cfg_u" maxlength="64" title="MQTT Account" 
                autocomplete="off" data-lpignore="true" value="" disabled></td>
          <td><span id="errmqttuser" style="color: red;">&nbsp;</span></td>
        </tr><tr>
          <td>MQTT Password:</label></td>
          <td><input type="text" id="cfg_p" name="cfg_p" maxlength="64" title="Password for MQTT" autocomplete="off"  
                style="-webkit-text-security: disc; -moz-text-security: disc;" value="" disabled></td>
          <td>&nbsp;</td>
        </tr><tr>
          <td><label for="mqtttopicsub">MQTT Subscribe Topic:&nbsp;cmnd/</label></td>
          <td><input type="text" id="mqtttopicsub" name="mqtttopicsub" maxlength="16" value="" title="The system will subscribe to this topic to receive commands" disabled></td>
          <td><span id="errmqttsub">&ensp;(16 alphanumeric chars max - no spaces, no symbols)</span></td>
        </tr><tr>
          <td><label for="mqtttopicpub">MQTT Publish Topic:&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;stat/</label></td>
          <td><input type="text" id="mqtttopicpub" name="mqtttopicpub" maxlength="16" value="" title="The system will publish state changes to this topic" disabled></td>
          <td><span id="errmqttpub">&ensp;(16 alphanumeric chars max - no spaces, no symbols)</span></td>
        </tr><tr>
            <td>MQTT Auto-Refresh:</td>
            <td colspan="2"><input type="checkbox" id="mqttautorefresh" name="mqttautorefresh" style="appearance: none; -webkit-appearance: none; width: 40px; height: 20px; background: radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px),
               #a1a1a1; border-radius: 20px; cursor: pointer; outline: none; transition: background 0.15s ease-in-out; vertical-align: middle; margin: 0;"
               onchange="updateToggleVisual(this)" disabled>
               <span id="mqttautorefreshmsg">&ensp;<i>Normally disabled - See documentation</i></span></td>
        </tr><tr id="telemetry">
          <td><label for="mqttperiod">Idle Telemetry Period:</label></td>
          <td><input type="number" min="60" max="1440" step="1" id="mqttperiod" name="mqttperiod" 
               style="width: 40px;" value="" title="How often to refresh states when idle. Actual state changes will always be published immediately">
               &nbsp;minutes</td>
          <td><span id="errtele">&ensp;(60 - 1440 minutes)</td>
        </tr>
      </table><br>
      <input type="hidden" id="mqttautorefreshval" name="mqttautorefreshval" value="0">
      <table>
        <tr>
          <td><button type="button" id="btnreset" name="btnreset" title="Reset to previously saved values" 
               style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#e0df80;"
               onclick="fetchData('mqtt')">Reset</button>&nbsp&nbsp;</td>
          <td><button type="submit" id="btnsubmit" title="Save current MQTT settings and reboot controller" 
               style="text-align: center; font-size: 16px; border-radius: 8px; width: 140px; height: 40px; background-color:#FAADB7;" value="mqtt_save">
               Save & Reboot</button>&nbsp&nbsp;</td>
        </tr>
      </table>
    </form><br>
    <H2 style="text-decoration: underline;">Home Assistant Discovery</H2>
    <form id="frmdiscover" action="/savediscovery" method="post">
      <div id="discblock">
        This will automatically create a device and desired entities in Home Assistant.<br>
        &emsp;- <i>Certain prerequisites must be met</i> (See documentation for full details).<br>
        &emsp;- <font color="red"><i>You should configure all hardware settings (number of LEDs, sensor config, etc.) BEFORE enabling.</i></font><br>
        &emsp;- <i><b>Disabled hardware will not be included in the discovered device.</b></i><br><br>
        The device name can be up to <i>32 alphanumeric characters and spaces</i>:
        <ul style="margin-top: 5px;">
          <li>Can be the same or different than the system Device Name</li>
          <li>It will become the device name in Home Assistant</li>
          <li>It will also be prepended to all entity names</li>
        </ul>
        <input type="hidden" id="discexists" name="discexists" value="0">
        <table border="0">
          <tr>
            <td>Device Name:</td>
            <td><input type="text" id="devicename" name="devicename" maxlength="32" pattern="[a-zA-Z0-9\s]+" title="Up to 32 Alphanumeric characters and spaces"></td>
          </tr>          
        </table><br>
        <font style="color: #126e22">Select the entities you wish to include in Home Assistant.  Omitted entities can still be used via YAML/MQTT.</font><br><br>
        <table border="0">
          <tr>
            <td style="vertical-align: top;"><input type="checkbox" id="controls" name="controls" value="controls" style="vertical-align: top;"></td>
            <td style="vertical-align: top;"><label for="controls"><u>Controls</u></label><br>
                &ensp;- Light (LED state, color, brightness)&emsp;<br>
                &ensp;- Display Mode Selector&emsp;<br>
                &ensp;- Reminder Dismiss &amp; Mute Buttons<br>
                &ensp;- System Override Switch<br>&nbsp;
            </td>  
            <td style="vertical-align: top;"><input type="checkbox" id="sensors" name="sensors" value="sensors"></td>
            <td style="vertical-align: top;"><label for="Sensors"><u>Sensors</u></label><br>
                &ensp;- Pushbuttons A, B, C state<br>
                &ensp;- Active Reminder State &amp; Name<br>
                &ensp;- Indoor Temperature (if enabled)<br>
                &ensp;- Outdoor Temperature (if enabled)&nbsp;
            </td>
          </tr><tr>
            <td style="vertical-align: top;"><input type="checkbox" id="config" name="config" value="config"></td>
            <td style="vertical-align: top;"><label for="config"><u>Configuration</u></label><br>
                &ensp;- Buzzer Enable &amp; Duration<br>
                &ensp;- Scoreboard Left, Right &amp; Reset<br>
                &ensp;- Text Line 1 &amp; Line 2<br>
                &ensp;- Timer Start Time, Start, Stop &amp; Reset
            </td>
            <td style="vertical-align: top;"><input type="checkbox" id="diagnostics" name="diagnostics" value="diagnostics"></td>
            <td style="vertical-align: top;"><label for="Diagnostic"><u>Diagnostics</u></label><br>
                &ensp;- Boot Time<br>
                &ensp;- IP Address<br>
                &ensp;- MAC Address<br>
                &ensp;- Restart Button<br>
            </td>
          </tr>
        </table><br>
        <input type="hidden" id="discaction" name="discaction" value="">
        <button type="submit" id="btneanble" name="btnenable" value="save" title="Enable or update Discovery"
          style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 45px; background-color:#99f2a9;" 
          >Enable Discovery
        </button>&ensp;
        <button type="submit" id="btndisable" name="btndisable" value="delete" title="Disable Discovery and remove device"
          style="text-align: center; font-size: 16px; border-radius: 10px; width: 128px; height: 45px; background-color:#f2a2a5;" 
          >Disable Discovery
        </button>&ensp;


      </div>
      <span id="discdisabled" style="color: #660d70; font-size: 16px; font-weight: bold; font-style: italic;"></span> 
    </form>
  <script>
    let mqttEnabled = 0;
    let discoveryExists = 0;
    let mqttReadyOnLoad = false;
    function fetchData(whichData) {
      fetch("/integratejson")
        .then(response => response.json())
        .then(data => {
          mqttEnabled = Number(data.enablemqtt);
          discoveryExists = Number(data.disc_exists);
          if ((whichData == "all") || (whichData == "mqtt")) {
            const mqttMsg = document.getElementById("mqttdisabled");
            document.getElementById("enablemqtt").disabled = false;
            document.getElementById("enablemqtt").checked = (mqttEnabled == 1);
            //MQTT
            document.getElementById("mqttaddr1").value = data.mqttaddr1;
            document.getElementById("mqttaddr2").value = data.mqttaddr2;
            document.getElementById("mqttaddr3").value = data.mqttaddr3;
            document.getElementById("mqttaddr4").value = data.mqttaddr4;
            document.getElementById("mqttport").value = data.mqttport;
            document.getElementById("cfg_u").value = data.mqttuser;
            document.getElementById("cfg_p").value = data.mqttpw;
            document.getElementById("mqtttopicsub").value = data.mqtttopicsub;
            document.getElementById("mqtttopicpub").value = data.mqtttopicpub;
            document.getElementById("mqttautorefresh").checked = (data.mqttautorefresh == 1);
            document.getElementById("mqttperiod").value = data.mqttperiod;
            if (data.enablemqtt) {
              if (data.mqtt_connected) {
                mqttMsg.value = "Enabled & Connected";
                mqttMsg.style.color = "#1e5c14";
              } else {
                mqttMsg.value = "Enabled - Not Connected!";
                mqttMsg.style.color = "#a67307";
              }
            } else {
              mqttMsg.value = "";
            }
            updateToggleVisual(document.getElementById("enablemqtt"));
            updateToggleVisual(document.getElementById("mqttautorefresh"));
          } 
          if ((whichData == "all") || (whichData == "discovery")) {
            document.getElementById("devicename").value = data.disc_devname;   
            document.getElementById("controls").checked = data.disc_controls;
            document.getElementById("sensors").checked = data.disc_sensors;
            document.getElementById("config").checked = data.disc_config;
            document.getElementById("diagnostics").checked = data.disc_diag;
            if (data.disc_exists) {
              document.getElementById("devicename").disabled = true;
              document.getElementById("btneanble").innerHTML = "Update Discovery";
              document.getElementById("btndisable").innerHTML = "Remove Discovery";
              document.getElementById("btndisable").hidden = false;
              document.getElementById("discexists").value = "1";
            } else {
              document.getElementById("discexists").value = "0";
              document.getElementById("btndisable").hidden = true;
            }
          }
          //Show or hide Discovery based on MQTT status
          if (data.enablemqtt == 1 && data.mqtt_connected == 1) {
            mqttReadyOnLoad = true;
            document.getElementById("discblock").style.display = "block";
            document.getElementById("discdisabled").textContent = "";
          } else {
            mqttReadyOnLoad = false;
            document.getElementById("discblock").style.display = "none";
            document.getElementById("discdisabled").textContent = "MQTT must be enabled and connected before Discovery can be configured!";
          }
        })
        .catch(error => console.error("Error fetching data:", error));
    }
    function updateToggleVisual(ctrl) {
      // Prevent disabling MQTT if Discovery is active
      if (ctrl.id === "enablemqtt" && !ctrl.checked && discoveryExists === 1) {
        ctrl.checked = true;
        const msgSpan = document.getElementById("enablemqttmsg");
        if (msgSpan) {
          msgSpan.textContent = "Cannot disable MQTT while Discovery is active! Remove Discovery first.";
          if (msgSpan.hideTimer) clearTimeout(msgSpan.hideTimer);
          msgSpan.hideTimer = setTimeout(() => { msgSpan.innerHTML = "&nbsp;"; }, 5000);
        }
      }
      // Swaps the radial gradient background depending on the .checked state
      ctrl.style.background = ctrl.checked
        ? 'radial-gradient(circle at 30px 10px, #ffffff 6px, transparent 7px), #2196F3' 
        : 'radial-gradient(circle at 10px 10px, #ffffff 6px, transparent 7px), #a1a1a1';
      if (ctrl.id === "enablemqtt") {
        document.getElementById("enablemqttval").value = (ctrl.checked ? 1 : 0);
        setFieldAccess(ctrl.checked);
        if (!ctrl.checked) {
          document.getElementById("discblock").style.display = "none";
          document.getElementById("discdisabled").textContent = "MQTT must be enabled and connected before Discovery can be configured!";
        } else if (mqttReadyOnLoad) {
          document.getElementById("discblock").style.display = "block";
          document.getElementById("discdisabled").textContent = "";
        }
      } else if (ctrl.id === "mqttautorefresh") {
        document.getElementById("mqttautorefreshval").value = ((ctrl.checked) ? 1 : 0);
        if (ctrl.checked) {
          document.getElementById("telemetry").style.display = "";
        } else {
          document.getElementById("telemetry").style.display = "none";
        }
      }
    }
    function setFieldAccess(enable) {
      const controls = document.querySelectorAll("#frmmqtt input");
      const enableToggle = document.getElementById("enablemqtt");
      controls.forEach(control => {
        if (control.id !== "enablemqtt") {
          control.disabled = !enable;
        }
      });
    }
    function checkMqttFields() {
      let retVal = true;
      const chkEnabled = document.getElementById("enablemqtt").checked;
      const addr1 = Number(document.getElementById("mqttaddr1").value);
      const addr2 = Number(document.getElementById("mqttaddr2").value);
      const addr3 = Number(document.getElementById("mqttaddr3").value);
      const addr4 = Number(document.getElementById("mqttaddr4").value);
      if ((chkEnabled) && (addr1 === 0) && (addr2 === 0) && (addr3 === 0) && (addr4 === 0)) {
        if (discoveryExists === 1) {
          alert("Setting IP address to 0.0.0.0 disables MQTT, which is not allowed while Home Assistant Discovery is active.\n\nPlease click 'Remove Discovery' first!");
          return false;
        }
        retVal = confirm("Setting IP address to 0.0.0.0 will disable MQTT!\n\n Continue anyway?");
      } else if ((!chkEnabled) && ((addr1 > 0) || (addr2 > 0) || (addr3 > 0) || (addr4 > 0))) {
        retVal = confirm("Disabling MQTT will also set the default address back to 0.0.0.0!\n\n Continue anyway?");
      }      
      return retVal;
    }
    document.addEventListener("DOMContentLoaded", () => {
      fetchData("all");
    });
    document.getElementById("frmmqtt").addEventListener("submit", async function (event) {
      event.preventDefault();
      const frm = document.getElementById("frmmqtt");
      const btnVal = event.submitter.value;
      if (btnVal == "mqtt_save") {
        if (!checkMqttFields()) {
          return;
        }
        var okToReboot = confirm("MQTT options will be saved and controller will REBOOT.\n\n Continue?");
        if (okToReboot) {
          this.action = "/integrateapply";
          this.submit();
        }
        return;
      }
    });
    document.getElementById("frmdiscover").addEventListener("submit", function (event) {
      event.preventDefault();
      const btnVal = event.submitter.value;
      document.getElementById("discaction").value = btnVal;

      if (btnVal === "save") {
        const devName = document.getElementById("devicename").value.trim();
        if (devName === "") {
          alert("Please enter a Device Name for Home Assistant.");
          document.getElementById("devicename").focus();
          return;
        }
        const hasCategory = document.getElementById("controls").checked ||
                            document.getElementById("sensors").checked ||
                            document.getElementById("config").checked ||
                            document.getElementById("diagnostics").checked;
        if (!hasCategory) {
          alert("Please select at least one entity category (Controls, Sensors, Configuration, or Diagnostics).");
          return;
        }
        if (confirm("Publish Discovery configuration?\n\n The device will IMMEDIATELY be created or updated in Home Assistant!")) {
          document.getElementById("devicename").disabled = false; // Enable so value is included in POST
          this.action = "/savediscovery";
          this.submit();
        }
      } else if (btnVal === "delete") {
        if (confirm("Remove device and all discovered entities?\n\n The device will IMMEDIATELY be removed from Home Assistant!")) {
          this.action = "/savediscovery";
          this.submit();
        }
      }
    });
  </script> 
)literal";
// ------------------------
//   MQTT UPDATED PAGE
// ------------------------
const char *postintegrate = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: MQTT Settings Submitted</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1 id="topheading" style="color: #1e5c14;">*VAR_APP_NAME* MQTT Settings Updated</h1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <h2 id="subheading" style="color: #0d4d08;">MQTT changes saved to configuration file.</h2><br>
    The device will automatically reboot.<br><br> 
    After the boot(s) completes, you may:<br><br>
    <button type="button" id="btnmain" style="text-align: center; font-size: 16px; border-radius: 8px; width: 160px; height: 45px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">Return to Main Page</button><br><br>
    <i>Do not use the browser back button as the page may not reflect most recent data.</i><br>
)literal";
// -------------------------
//   DISCOVERY UPDATED PAGE
// -------------------------
const char *postdiscovery = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Discovery Updated</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1 id="topheading" style="color: #1e5c14;">*VAR_APP_NAME* Home Assistant Discovery</h1>
    Firmware Version: *VAR_CURRENT_VER*<br>
    Device Name: *DEVICENAME*<br><br>
    <h2 id="subheading" style="color: #0d4d08;">*DISCSUBHEAD*</h2><br>
    *DISCMSG*<br><br>
    <button type="button" id="btnint" style="text-align: center; font-size: 16px; border-radius: 8px; width: 180px; height: 45px; background-color:#ADC6C7;"
               onclick="document.location='http://*IPADDR*/integrations'">Return to Integrations</button>&ensp;
    <button type="button" id="btnmain" style="text-align: center; font-size: 16px; border-radius: 8px; width: 180px; height: 45px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">Return to Main Page</button><br><br>
    <i>Do not use the browser back button as the page may not reflect most recent data.</i><br>
)literal";
// =========================
//    CONTROLLER COMMANDS
// =========================
// ------------------------
//  CONTROLLER REBOOT PAGE
// ------------------------
const char *restart = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Reboot</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Controller restarting...</H1><br>
      <H3>Please wait</H3><br>
      After the controller completes the boot process, you may use the following to return to the main page:<br><br>
      <a href="http://*IPADDR*">Return to settings</a><br><br>
)literal";
// -----------------------------
//  CONTROLLER FULL RESET PAGE
// -----------------------------
const char *reset = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Full Reset</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
      <H1>*VAR_APP_NAME* Controller Resetting...</H1><br>
      <H3>After this process is complete, you <b>must</b> setup your display controller again:</H3>
      <ul>
        <li>Connect a device to the controller's local access point: *VAR_APP_NAME*_AP</li>
        <li>Open a browser and go to: 192.168.4.1</li>
        <li>Enter your WiFi information and set other default settings values</li>
        <li>Click Save. The controller will reboot and join your WiFi</li>
      </ul><br>
      Once the above process is complete, you can return to the main settings page by rejoining your WiFi and entering the IP address assigned by your router in a browser.<br>
      You will need to reenter all of your settings for the system as all values will be reset to original defaults<br><br>
      <b>This page will NOT automatically reload or refresh</b><br>
)literal";
// -----------------------
//  FIRMWARE UPDATE PAGE
// -----------------------
const char *updateFirmware = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Firmware Update</title>
    <style>
      body { background-color:#cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <h1>*VAR_APP_NAME* Firmware Update</h1><br>
    <b>IMPORTANT:</b> Please read the release notes for the firmware before upgrading!<br>
    Some upgrades may require onboarding and configuring your device again.<br><br>
    <button type="button" id="btnback" style="font-size: 16px; border-radius: 8px; width: 100px; height: 30px;" onclick="location.href = './'"><< Back</button>
    <br><br>
    <b>Current Firmware Version:</b> *VAR_CURRENT_VER* <br><br>
    <span style="color: red; font-weight: bold;">Verify that file selected is firmware for the <u>*DEVICENAME*</u> controller</span><br><br>
    <form method='POST' enctype='multipart/form-data' id='upload-form'>
      <table style="border: 1px solid black;"><tr>
      <td><input type='file' id='file' name='update'></td>
      <td><input type='submit' value='Update'></td>
      </tr></table>
    </form>
    <br>
    <table style="width:25%">
    <tr><td>
    <div id='prg' style='width:0;color:#d0d1a9;text-align:center'>0%</div>
    </td></tr></table>
    <br>
    If the upload is successful, the controller will automatically reboot. Once complete, the system will reload the main page or you can use the link below.<br>
    Check the version on the main page to assure a successful update.<br<br>
    <a href="./">Return to settings</a><br><br>
    <h3>Basic Troubleshooting</h3>
    Here are a few items of note:<br>
    <ul>
    <li>Depending on the issue, an error message may be displayed that will point to the issue</li>
    <li>If version number does not change, the update failed and the firmware rolled back to prior version.</li>
      <ul>
      <li>Try flashing the firmware again</li>
      <li>Verify you are using a valid .bin firmware file for your ESP board</li>
      <li>Check the firmware version's release notes.
      </ul>
    <li>The controller appeared to reboot, but you can no longer access the web app</li>
      <ul>
      <li>Check to see if the *VAR_APP_NAME*_AP hotspot is broadcasting (you may need to onboard again)</li>
      <li>Assure a new IP address wasn't assigned by your router.  If possible, assign a static/reserved IP for the controller</li>
      </ul>
    <li>If the update continues to fail over-the-air, try flashing via USB if possible (may require onboarding again)</li>
    </ul>
    <script>
      var prg = document.getElementById('prg');
      var form = document.getElementById('upload-form');
      form.addEventListener('submit', el=>{
        prg.style.backgroundColor = 'blue';
        el.preventDefault();
        var data = new FormData(form);
        var req = new XMLHttpRequest();
        var fsize = document.getElementById('file').files[0].size;
        req.open('POST', '/update?size=' + fsize);
        req.upload.addEventListener('progress', p=>{
          let w = Math.round(p.loaded/p.total*100) + '%';
            if(p.lengthComputable){
              prg.innerHTML = w;
              prg.style.width = w;
            }
            if(w == '100%') {
              prg.innerHTML = "Verifying firmware integrity...";
              prg.style.backgroundColor = 'black';
            }
        });
        req.addEventListener('load', ()=>{
          if (req.status == 200 && req.responseText.trim() === "OK") {
            prg.innerHTML = "Success! Rebooting...";
            prg.style.backgroundColor = 'green';
            prg.style.width = '100%';
            // Redirects browser back to home page after 10 seconds
            setTimeout(()=>{ location.href = './'; }, 10000); 
          } else {
            prg.innerHTML = "Update Failed! Aborted by controller.";
            prg.style.backgroundColor = 'red';
            prg.style.width = '100%';
          }
        });
        req.addEventListener('error', ()=>{
          prg.innerHTML = "Network connection lost during transfer!";
          prg.style.backgroundColor = 'red';
          prg.style.width = '100%';
        });
        req.send(data);
      });
    </script>
)literal";
// -----------------------
//  CONFIG FILE DUMP PAGE
// -----------------------
const char *configpage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: Config File Dump</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Configuration Files</H1>
    <button type="button" id="btncancel" style="text-align: center; font-size: 16px; border-radius: 8px; width: 100px; height: 30px; background-color:#bbbbbb;"
               onclick="document.location='http://*IPADDR*'">&lt;&lt; Back</button><br><br>
    <h3> Main Config File</h3>
    The following is the raw JSON configuration file (config.json) loaded <b><u>at last boot</u></b>.<br>
    It does <i>not</i> list current settings or any default settings changed but not yet saved.<br>
    <textarea id="filedump" rows="90" cols="50" readonly>*CONFIGJSON*</textarea><br>
    <h3>Reminders File</h3>
    This is the saved reminders file (reminders.json). You must save reminders at least once before this file populates.<br>
    <i>System time is not part of the saved file, but is included here only for reference.</i><br>
    <textarea id="reminddump" rows="30" cols="50" readonly>*REMINDJSON*</textarea><br>
    <h3>Discovery File</h3>
    <i>Only present if Discovery is enabled.</i><br>
    <textarea id="discdump" rows="10" cols="50">*DISCJSON*</textarea>
  </body>
  </html>
)literal";
// ----------------------------
//  PLAIN TEXT INFO DUMP (API)
// ----------------------------
const char *infodump = R"literal(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>System Information</title>
    <style>
        .ascii-table {
            font-family: "Courier New", Courier, monospace;
            background-color: #f4f4f4;
            color: #333;
            padding: 15px;
            border-radius: 5px;
            overflow-x: auto;
            line-height: 1.2;
        }
    </style>
</head>
<body>
<pre class="ascii-table">
Device Name: *DEVICENAME*
IP Address:  *IPADDR*
MAC Address: *MACADDR*
WiFi SSID:   *SSID*
</pre>
<pre class="ascii-table" id="api-info-display">Loading system info...</pre>
</body>
<script>
  function fetchData() {
    fetch("/infojson")
      .then(response => response.json())
      .then (data => {
        let asciiOut = "Hardware & Integration Settings:\n\n";
        asciiOut += "| Setting              | Value         |\n";
        asciiOut += "|----------------------+---------------|\n";
        for (const [key, value] of Object.entries(data.system_settings)) {
          // Convert to string and pad directly (no quotes)
          const paddedKey = String(key).padEnd(20, ' ');
          const paddedVal = String(value).padEnd(13, ' ');
          asciiOut += `| ${paddedKey} | ${paddedVal} |\n`;
        }
        asciiOut += "|----------------------+---------------|\n\n";
        asciiOut += "Configuration Variables:\n\n";
        asciiOut += "| Variable                  | Default Value       | Active Value        |\n";
        asciiOut += "|---------------------------+---------------------+---------------------|\n";   
        data.config_vars.forEach(item => {
          // Pad directly based on the exact width of the column headers
          const paddedVar = String(item.name).padEnd(25, ' ');
          const paddedDef = String(item.default).padEnd(19, ' ');
          const paddedAct = String(item.active).padEnd(19, ' ');

          asciiOut += `| ${paddedVar} | ${paddedDef} | ${paddedAct} |\n`;
        });    
    asciiOut += "|---------------------------+---------------------+---------------------|\n";
    // Inject the final string into the <pre> block
    document.getElementById('api-info-display').textContent = asciiOut;
    })
    .catch(error => {
      document.getElementById('api-info-display').textContent = "Error loading info.";
      console.error('Fetch error:', error);    
    });
  }
  document.addEventListener("DOMContentLoaded", fetchData);
</script>
</html>
)literal";
// -----------------------------
//  ARDUINO IDE OTA UPDATE PAGE
// -----------------------------
const char *otapage = R"literal(
  <!DOCTYPE html>
  <html lang="en">
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>*DEVICENAME*: OTA Update</title>
    <style>
      body { background-color: #cccccc; font-family: Arial, Helvetica, Sans-Serif; Color: #000000; }
    </style>
  </head>
  <body>
    <H1>*VAR_APP_NAME* Arduino OTA Upload...</H1>
    <table border=1 cellpadding="5">
    <tr><td><b>Device Name:</b></td><td>*DEVICENAME*</td></tr>
    <tr><td><b>Firmware Ver:</b></td><td>*VAR_CURRENT_VER*</td></tr>
    </table><br>
    <H2>Start upload from Arduino IDE now</H2>
    <ul>
      <li>LEDs (if connected) should show '<font color="red"><b>UPLD</b></font>'.</li>
      <li>If code not is received after approx. 20 seconds, OTA mode will exit and system will return to normal operation.</li>
      <li>If upload is successful, the controller will automatically restart.</li>
      <li>This page will not refresh on its own.</li>
    </ul>
    <br>
    After upload/reboot is complete, you may <a href='./'>Return to Main Settings</a><br>
)literal";
