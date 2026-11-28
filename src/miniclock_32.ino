/*
 * ESP32 Mini Matrix Clock
 * Includes captive portal and OTA Updates
 * This provides code for an ESP32 controller and a WS2812b (5 x 15) LED Matrix
 * Last Updated: November, 2026
 * ResinChem Tech - Released under GNU General Public License v3.0.  There is no guarantee or warranty, either expressed or implied, as to the
 * suitability or utilization of this project, or as to the condition of this project, or whether it will be suitable to the users purposes or needs.
 * Use is solely at the end user's risk.
 */
#pragma once

#define VERSION "v0.40"
#define FASTLED_INTERNAL        //Suppress FastLED SPI/bitbanged compiler warnings (only applies after first compile)
#include <FastLED.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <DNSServer.h>          //Captive portal DNS server (for auto-launching: only works on some devices/operating systems)
#include <LittleFS.h>
#include "time.h"
#include <HTTPClient.h>         //For syncing weather from OpenWeatherMap (HTTP Get command)
#include "esp_sntp.h"
#include <ESP32Time.h>          //For setting and getting RTC time from ESP32: https://github.com/fbiego/ESP32Time (v2.0.6)
#include <PubSubClient.h>       //https://github.com/knolleary/pubsubclient  Provides MQTT functions (v2.8)
#include <ArduinoJson.h>        //Needed for saved config file: https://arduinojson.org/ (v7.2.0)
#include <Wire.h>
#include <WiFiUdp.h>
#include <math.h>
#include <DFRobot_AHT20.h>      //AHT20 temp/humidity sensor: https://github.com/DFRobot/DFRobot_AHT20 (v1.0.0)
#include <ArduinoOTA.h>         //OTA Updates via Arduino IDE
#include <Update.h>             //OTA Updates via web page
#include "html.h"               //html code for the firmware update page

// =======================
//  GPIO PINS
// =======================
// These are just defaults.  If using different GPIO pins, you can set these via the embedded web app.
// It is not necessary to change any pins here.
#define LED_DATA_PIN  26               // Pin connected to LED strip Data IN
#define AHT_SDA_PIN   21               // AHT20 Data (SDA) Pin
#define AHT_SCL_PIN   22               // AHT20 Clock (SCL) Pin
#define BUZZER_PIN    17               // Buzzer Pin
#define BUTTON_A_PIN  23               // Pushbutton A Pin (green)
#define BUTTON_B_PIN  19               // Pushbutton B Pin (yellow)
#define BUTTON_C_PIN  18               // Pushbutton C Pin (red)
#define ESP_LED_PIN    2               // ESP32 Integrated LED GPIO
// =========================
//  GLOBAL SYSTEM SETTTINGS
// =========================
// These values can be update via the web app so they do not need to be modified here
#define NUM_LEDS 75                        // Total of 75 LED's if matrix built as shown - actual count
#define MILLI_AMPS 5000                    // Update to match <80% max milliamp output of your power suppy (e.g. 5A supply = 4000 max milliamps). Do not set above 5000.
#define TIMEZONE "CST6CDT,M3.2.0,M11.1.0"  // Set your custom time zone from this list: https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
#define SYNC_INTERVAL 60                   // How often, in minutes, to sync to NTP server (15-60 minutes recommended) - can be changed via web app

// Changing any of these values require a recompiliation and manual USB upload
#define APPNAME "MiniClock 32"
#define NUM_LEDS_MAX 100                        // For initialization only - do not change unless your build uses more than 100 LEDs
#define WIFIMODE 2                              // 0 = Only Soft Access Point, 1 = Only connect to local WiFi network with UN/PW, 2 = Both
#define MQTTMODE 1                              // 0 = Disable MQTT, 1 = Enable (will only be enabled if WiFi mode = 1 or 2 - broker must be on same network)
#define SERIAL_DEBUG 0                          // 0 = Disable (must be disabled if using RX/TX pins for another purpose), 1 = enable
#define DNS_PORT 53                             // Standard DNS port of auto-launching captive portal or web app when running in AP Mode
#define FORMAT_LITTLEFS_IF_FAILED true                // DO NOT CHANGE!!!
#define NUMELEMENTS(x) (sizeof(x) / sizeof(x[0]))     // DO NOT CHANGE - number of elements in array
// ========================
//  Config variables
// ========================
// These variables set via onboarding/web app and are stored in the saved configuration.
// YOU DO NOT NEED TO CHANGE ANY VALUES HERE!
String deviceName = "MiniClock01";      // Device name for this particular instance (each separate clock device must have unique name)
int milliamps = MILLI_AMPS;
int numLEDs = 75;
byte ledDataPin = LED_DATA_PIN;         // Default GPIO Pins
byte ahtDatPin = AHT_SDA_PIN;
byte ahtClkPin = AHT_SCL_PIN;
byte buzzerPin = BUZZER_PIN;
byte buttonAPin = BUTTON_A_PIN;
byte buttonBPin = BUTTON_B_PIN;
byte buttonCPin = BUTTON_C_PIN;
byte onboardLEDPin = ESP_LED_PIN;
bool useTempSensor = false;             // TRUE if AHT20 sensor is used
bool useBuzzer = false;                 // TRUE if Buzzer attached and used
bool useButtonA = false;                // TRUE if Button A (first button) is attached
bool useButtonB = false;                // TRUE if Button B (second button) is attached
bool useButtonC = false;                // TRUE if Button C (third button) is attached
bool useOnboardLED = true;              // Show WiFi Connection using ESP32 integrated LED (normally blue)
bool showBootLEDs = true;               // Show boot process on LED matrix
// Display
byte primModeCycleTime = 10;            //Time to show primary mode before showing alt mode. In seconds.
byte altModeCycleTime = 2;              //When in alternating mode (Time/Date, Time/Temp, Reminders), how long to display each mode. In seconds.
// Temperatures
byte tempExtSource = 0;                 // 0 = None, 1 = MQTT, 2 = API
byte tempIntSource = 0;                 // 0 = None, 1 = MQTT, 2 = API, 3 = AHT20 sensor
String owmKey = "NA";                   // OpenWeatherMap API key (can be entered after onboarding via web app)
String owmLat = "39.8083";              // Your Latitude for OpenWeatherMap (can be entered via app after onboarding)
String owmLong = "-98.555";             // Your Longitude for OpenWeatherMap (can be entered via app after onboarding)
byte owmUpdatePer = 15;                 // How often, in minutes, to poll OWM for current outdoor temperature (10-60 minutes)
byte ahtUpdatePer = 5;                  // How often, in minutes, to poll AHT20 sensor for current indoor temp (5-60 minutes)
// Time and Time Zone
byte timeSource = 0;                    // 0 = Manual, 1 = MQTT, 2 = API, 3 = NTP
String ntpServer = "pool.ntp.org";      // Default server for syncing time
String timeZone = TIMEZONE;             // Loaded from #define above.  Change #define if you wish to change this default value.
bool autoSync = true;                   // Auto-Sync to NTP server (ignored if source is other than NTP)
int autoSyncInterval = 60;              // How often, in minutes, to sync the time.  Ignored if auto-sync = FALSE.
//Auto On/Off
bool autoOnOff = false;                 // Automatically turn clock display on/off (or alter brightness) at given times
byte autoOffHr = 0;
byte autoOffMin = 0;
byte autoOffBrightness = 0;
byte autoOnHr = 0;
byte autoOnMin = 0;
byte autoOnBrightness = 0;
// Misc
CRGB alternateColor = CRGB::Black;      // Leave as BLACK

// ------------
//  MQTT VARS
// ------------
byte mqttAddr_1 = 0;
byte mqttAddr_2 = 0;
byte mqttAddr_3 = 0;
byte mqttAddr_4 = 0;
int mqttPort = 0;

String mqttUser = "mqttname";
String mqttPW = "mypassword";
bool mqttAutoRefresh = false;
uint16_t mqttTelePeriod = 60;
String mqttTopicSub ="miniclock";  
String mqttTopicPub = "miniclock";
String mqttTimeTopic = "cmnd/time";    // Topic to receive time updates (only for timeSource = 1)
bool mqttLiveTime = false;             // Whether to use MQTT for live time (false means sync only)
bool apiLiveTime = false;              // Whether to use API for live time (false means sync only)

// Default (boot) Values: 
// these have a corresponding "active" variable that can be set via web app after booting.
byte clockMode_dflt = 0;                // Default mode at boot: 0=Clock, 1=Temperature, 2=Countdown, 3=Scoreboard, 4=Text
byte brightness_dflt = 32;              // Default starting brightness at boot. 255=max brightness (based on milliamp rating of power supply)
byte tempSymbol_dflt = 13;              // Default temp display: 12=Celcius, 13=Fahrenheit
byte tempDisplay_dflt = 0;              // 0 Dual inside/outside temp, 1 Exterior temp only, 2 Internal only
float tempCorrect_dflt = 0;             // Temp correction for AHT20 module.  Generally runs slightly "hot" due to heat from chip.  Adjust as needed via settings.
byte hourFormat_dflt = 12;              // 24 = Use miliary format (24hour); 12 = Use 12 hour am/pm format
byte dateFormat_dflt = 0;               // 0 = MM-DD (month/day), 1 = DD-MM (day/month)
bool amPmLED_dflt = false;              // Use LED to indicate if time is AM (off) or PM (on).  Ignored if hourFormat = 24.
byte countdownMin_dflt = 0;             // Starting default countdown minutes (0-99)
byte countdownSec_dflt = 0;             // Starting default countdown seconds (0-59)
bool countBuzzer_dflt = false;          // Sound buzzer at end of countdown
byte buzzerDur_dflt = 2;                // Length of buzzer sound, in seconds. 0 will disable buzzer.  Otherwise 1 - 5 seconds.
byte scoreLeft_dflt = 0;                // Starting score for left player/team
byte scoreRight_dflt = 0;               // Starting score for right player/team
bool scoreDirDown_dflt = false;         // Scores should decrease (count down) instead of increasing
String textOne_dflt = "ONE";            // Text string one (4 chars max)
String textTwo_dflt = "TWO";            // Text string two (4 chars max)
int textRowInterval_dflt = 1;           // Interval to display each row of text, if two rows defined. 1-10 seconds
byte textEffect_dflt = 0;               // Text effect to apply (0 = none, see documentation for others)
byte textSpeed_dflt = 1;                // 1 = slow (1 sec.) to max of 10 (.1 second)
CRGB clockColor_dflt = CRGB::Blue;      // Clock color
CRGB pmDotColor_dflt = CRGB::Blue;      // AM/PM Indicator Color
CRGB dateMoColor_dflt = CRGB::Cyan;     // Date Month Color
CRGB dateDayColor_dflt = CRGB::Magenta; // Date Day Color
CRGB tempIntColor_dflt = CRGB::Red;     // Indoor Temperature color
CRGB tempExtColor_dflt = CRGB::Lime;    // Exterior Temperature color (Lime = standard "green": #00ff00)
CRGB countColor_dflt = CRGB::Lime;      // Active countdown timer color
CRGB countPausedColor_dflt = CRGB::Orange;  // Paused timer color
CRGB countFinalMinColor_dflt = CRGB::Red;   // Final minute timer color
CRGB scoreLeftColor_dflt = CRGB::Red;   // Left score color
CRGB scoreRightColor_dflt = CRGB::Lime; // Right score color
CRGB textOneColor_dflt = CRGB::Red;     // Text line one color
CRGB textTwoColor_dflt = CRGB::Red;     // Text line two color

// =====================
//  Active & Local Vars (internal use only - do not change here)
// =====================
// Wifi/Onboarding
bool isBooting = false;
String wifiHostName = deviceName;
String wifiSSID = "";
String wifiPW = "";
byte macAddr[6];
String strMacAddr;
String baseIPAddress;
bool onboarding = false; 
bool onboardConnecting = false;
bool triggerWiFiBegin = false;
unsigned long onboardStartMilli = 0;
unsigned long onboardSuccessMilli = 0;
bool onboardRebootReady = false;
unsigned long onboardRebootMilli = 0;
bool wifiConnected = false;

//MQTT
String mqttClient = deviceName;
uint32_t mqttLastUpdate = 0;
bool mqttEnabled = false;              //Will be enabled/disabled depending on whether a valid IP address is defined in Settings (0.0.0.0 disables MQTT)
bool mqttConnected = false;            //Will be enabled if defined and successful connnection made.  This var should be checked upon any MQTT action.
bool initialSyncRequired = false;      //Flag for initial publish of MQTT data after boot
const int MQTT_RETRY_DELAY = 5000;     //Delay (ms) between reconnect attempts
uint32_t lastMqttRetryAttempt = 0;     //Non-blocking handler for MQTT reconnection
int syncStep = 0;
unsigned long lastSyncStepTime = 0;
const int INIT_SYNC_INTERVAL = 100;   
bool isMqttJsonProcessing = false;     //Needed to handle special light JSON payload from Home Assistant (Discovery)
// MQTT Bitmask Flags
#define BIT_POWER        0             //00000000
#define BIT_MODE         1             //00000001
#define BIT_BRIGHTNESS   2             //00000010
#define BIT_SYSOVERRIDE  3             //00000011
#define BIT_BUZZER_CFG   4             //00000100
#define BIT_TIMER        5             //00000101
#define BIT_SCORES       6             //00000110
#define BIT_TEXT         7             //00000111 
#define BIT_BUTTONS      8             //00001000
#define BIT_TEMPS        9             //00001001
#define BIT_COLOR_CLOCK  10            //00001010
#define BIT_COLOR_DATE   11            //00001011
#define BIT_COLOR_TEMP   12            //00001100
#define BIT_COLOR_COUNT  13            //00001101
#define BIT_COLOR_SCORE  14            //00001110
#define BIT_COLOR_TEXT   15            //00001111
#define BIT_DATE_FMT     16            //00010000
#define BIT_AMPM_LED     17            //00010001
#define BIT_HOUR_FMT     18            //00010010
#define BIT_TEMP_SYM     19            //00010011
#define BIT_TEMP_DISP    20            //00010100
#define BIT_TIMER_RUN    21            //00010101
#define BIT_TEXT_ROW_INT 22            //00010110
#define BIT_TEXT_SPEED   23            //00010111
#define BIT_REMINDER_STATE 24          //00011000
#define BIT_OVER_LIGHT   25            //00011001
volatile uint64_t mqttUpdateMask = 0;  //Volatile so it can be updated by out-of-thread background tasks

//Date & Time
byte curDay = 1;                       //Holding var for current numeric day of month
byte curMonth = 1;                     //Holding var for current numeric month (RTC is zero-based, so must add 1 to returned values)
bool externalTimeSynced = false;       //Tracks whether Boot Sync Only has completed for MQTT/API time
//Temperatures
unsigned long tempExtUpdatePer = 600;  //Seconds to elapse before external temperature polled (OWM only)
unsigned long tempIntUpdatePer = 60;   //Seconds to elapse before internal temperature polled (AHT20 only) 
unsigned long tempExtUpdateCount = 0;  //Internal count (main loop)
unsigned long tempIntUpdateCount = 0;
int extTemperature = 0;
int intTemperature = 0;

//Countdown Timers and vars
unsigned long countdownMilliSeconds;
unsigned long endCountDownMillis;
bool timerRunning = false;
unsigned long remCountdownMillis = 0;   // Stores value on pause/resume
unsigned long initCountdownMillis = 0;  // Stores initial last countdown value for reset

//Text
int textRowPeriod = 1000;               // How long to show each row of text, in millis (1000 - 10000) 
unsigned long textEffectPeriod = 1000;  // Speed Timer for text effects, in millis (min 250 max 2500)
unsigned long prevTextTime = 0;         // Loop timer for alternating textOne and textTwo
bool effectTextHide = false;            // For text Flash and FlashAlternate effects
int effectBrightness = 0;               // For text Fade In and Fade Out effects
byte oldTextEffect = 0;                 // For determining effect switch and to setup new effect
int appearCount = 99;                   // Counter for Appear and Appear Flash effects
byte textRowActive = 1;                 // Tracker for which text row is display (if more than one)
byte textRowCount = 1;                  // Tracks whether text is one row or two

//Dual Display Vars
byte dualModePrimCount = 0;
byte dualModeAltCount = 0;

//Reminders
#define MAX_REMIND 10          // Changing this requires substantial web and code mods 
enum RepeatType : uint8_t {
  REPEAT_ONCE = 0,
  REPEAT_WEEKLY_MASK = 1,
  REPEAT_MONTHLY_DAY = 2,
  REPEAT_MONTHLY_NTH_WEEKDAY = 3,
  REPEAT_ANNUAL = 4,
  REPEAT_INTERVAL = 5
};

struct Reminder {
  bool enabled;               // User toggle (disable without deleting)
  bool forceWake;             // Shows reminder even when power is off
  char name[16];              // Reference name for Web UI
  char textOne[5];            // Row 1 matrix text (max 4 chars + null)
  char textTwo[5];            // Row 2 matrix text (max 4 chars + null)
  
  // Custom text colors (stored as 7-char HEX strings, e.g., "#FF0000")
  char colorOne[8];
  char colorTwo[8];
  
  // Schedule Parameters
  RepeatType repeatType;      
  uint8_t repeatDays;         // Bitmask for days of the week (0bSMTWTFS)
  uint8_t weekOfMonth;        // 1=1st, 2=2nd, 3=3rd, 4=4th, 5=5th, 99=Last
  uint16_t intervalDays;      // Used for REPEAT_INTERVAL (Every X days)
  
  // Date Constraints (Used for ONCE, ANNUAL, and as an anchor for INTERVAL)
  uint16_t startYear;         
  uint8_t startMonth;         
  uint8_t startDay;           
  
  // Active Time Window (24-Hour Format)
  uint8_t startHour;          
  uint8_t startMinute;        
  uint8_t endHour;            
  uint8_t endMinute;          
  
  // Audio Alerts
  uint8_t buzzDurationSec;    // How long to beep (0 = visual only)
  uint16_t buzzIntervalSec;    // How often to repeat the beep while active

  uint32_t lastDismissed;     // Unix Epoch timestamp of last dismissal
};

// Global Configuration Array (Loaded from LittleFS)
Reminder reminders[MAX_REMIND];

// Global Runtime Tracking (NEVER saved to Flash)
bool reminderDismissed[MAX_REMIND] = {false};

// Global State Tracking for Main Loop
bool hasActiveReminder = false;
int activeReminderIndex = -1;
uint32_t lastBuzzTriggerTime = 0;
uint32_t lastBuzzStartTime = 0;
bool isShowingReminder = false;      // True when the matrix is currently painting the reminder overlay
byte overlayPrimCount = 0;           
byte overlayAltCount = 0;

//Local vars for reminder handling
bool currentReminderMuted = false;   // For muting a reminder's buzzer
bool reminderTextTwoActive = false;  // Tracks which text line is currently displayed during the overlay half-cycle
bool adHocAlertActive = false;       // For handling manual reminders via MQTT/API
String adHocTextOne = "";
String adHocTextTwo = "";
CRGB adHocColorOne = CRGB::Red;
CRGB adHocColorTwo = CRGB::Blue;
uint8_t adHocBuzzDur = 0;
uint16_t adHocBuzzInt = 0;

//Vars for Discovery
char uidPrefix[] = "miniclk";  //Prefix for unique ID generation
char devUniqueID[30];          //Generated Unique ID for this device (uidPrefix + last 6 MAC characters)

struct DiscoverySettings {     //Structure for HA MQTT Discovery 
  bool exists = false;
  String deviceName = "";
  bool controls = true;
  bool sensors = true;
  bool config = true;
  bool diagnostics = true;
};
DiscoverySettings currentDiscovery;

bool overLightState = false;
byte overLightBright = 64;
CRGB overLightColor = CRGB::Orange;
String prevDiscVersion = "";

//Arduino OTA Updates
// You should not change any of these
String otaHostName = deviceName + "_OTA";
bool ota_flag = true;                       // Must leave this as true for board to broadcast port to IDE upon boot
uint16_t ota_boot_time_window = 2500;       // minimum time on boot for IP address to show in IDE ports, in millisecs
uint16_t ota_time_window = 20000;           // time to start file upload when ota_flag set to true (after initial boot), in millsecs
uint16_t ota_time_elapsed = 0;              // Counter when OTA active
uint16_t ota_time = ota_boot_time_window;

// Active vars (overwrites defaults with "live" changes)
byte clockMode = 0;
byte oldMode = 0;
byte brightness = 64;
byte tempSource = 0;
byte tempSymbol = 13;
byte tempDisplay = 0; 
float tempCorrect = 0;
byte hourFormat = 12;
byte dateFormat = 0;
bool amPmLED = false;
byte countdownMin = 0;
byte countdownSec = 0;
bool countBuzzer = false;
byte buzzerDur = 2;
byte scoreLeft = 0;
byte scoreRight = 0;
bool scoreDirDown = false;
String textOne = "ONE";
String textTwo = "TWO";
int textRowInterval = 1;
byte textEffect = 0;
byte textSpeed = 1;
CRGB clockColor = CRGB::Blue;
CRGB pmDotColor = CRGB::Blue;
CRGB dateMoColor = CRGB::Cyan;
CRGB dateDayColor = CRGB::Magenta;
CRGB tempIntColor = CRGB::Red;
CRGB tempExtColor = CRGB::Lime;
CRGB countColor = CRGB::Lime;
CRGB countPausedColor = CRGB::Orange;
CRGB countFinalMinColor = CRGB::Red;
CRGB scoreLeftColor = CRGB::Red;
CRGB scoreRightColor = CRGB::Lime;
CRGB textOneColor = CRGB::Red;
CRGB textTwoColor = CRGB::Red;

unsigned long prevTime = 0;
unsigned long prevAutoTime = 0;           // For auto on/off feature

//Global LED Vars
bool powerOn = true;
bool ledState = false;
CRGB ledColorOff = alternateColor;
bool sysOverride = false;
bool dotsOn = true;
bool autoOnValid = false;
bool autoOffValid = false;

//Testing, Tracking and Misc vars
unsigned long lastButtonPress = 0;
unsigned long btnAClearTime = 0;
unsigned long btnBClearTime = 0;
unsigned long btnCClearTime = 0;
bool btnAActive = false;
unsigned long btnATimer = 0;
bool btnALongPressHandled = false;

// ===========================
//  MATRIX CHARACTER MAPPINGS
// ===========================
// These are specifically designed for a 5 row by 15 column matrix with the 
// incoming data located in the lower left corner of matrix.  Different
// dimensions or layouts will require that these mappings be updated.
// Define small letters (3 x 5) - 14 pixels total - for text display mode (right-to-left)
// Valid ascii values: 32-122 (both upper and lower case letters render the same)
// Must use & or $ for leading blanks - these will always render as blank
unsigned long letters[] = {
  0b000000000000000, // [0]  ' ' ascii 32 (space)
  0b000000011101000, // [1]  '!' ascii 33 (exclamation)
  0b000011011000000, // [2]  '"' ascii 34 (quote)
  0b111010101010101, // [3]  '#' ascii 35 (hashtag)
  0b000000000000000, // [4]  '$' ascii 36 (dollar - render as blank)
  0b001010010010010, // [5]  '%' ascii 37 (percent)
  0b000000000000000, // [6]  '&' ascii 38 (ampersand - render as blank)
  0b000000101000000, // [7]  ''' ascii 39 (apostrophe)
  0b111001000000010, // [8]  '(' ascii 40 (left paren)
  0b111000010001000, // [9]  ')' ascii 41 (right paren)
  0b010101010100000, // [10] '*' ascii 42 (asterisk)
  0b111100000100000, // [11] '+' ascii 43 (plus)
  0b100000000001000, // [12] ',' ascii 44 (comma)
  0b001100000100000, // [13] '-' ascii 45 (minus/dash)
  0b000000000001000, // [14] '.' ascii 46 (period)
  0b001010000010000, // [15] '/' ascii 47 (slash)
  0b000110101110101, // [16] '0' ascii 48  //numbers
  0b111000100000100, // [17] '1' ascii 49
  0b001111110111110, // [18] '2' ascii 50
  0b001111110001111, // [19] '3' ascii 51
  0b001111011100011, // [20] '4' ascii 52
  0b001101111101111, // [21] '5' ascii 53
  0b001101111111111, // [22] '6' ascii 54
  0b000111110000011, // [23] '7' ascii 55
  0b001111111111111, // [24] '8' ascii 56
  0b001111111100011, // [25] '9' ascii 57
  0b110000000000000, // [26] ':' ascii 58 (colon)
  0b110000000001000, // [27] ';' ascii 59 (semicolon)
  0b110001000100010, // [28] '<' ascii 60 (less than)
  0b110010001010001, // [29] '=' ascii 61 (equal)
  0b110100010001000, // [30] '>' ascii 62 (greater than)
  0b101111110000100, // [31] '?' ascii 63 (question)
  0b001111111110110, // [32] '@' ascii 64 (at)      
  0b001110101111011, // [33] 'A' ascii 65/96    //alphas
  0b001100011111111, // [34] 'B' ascii 66/98
  0b000001111111110, // [35] 'C' ascii 67/99
  0b000110111111101, // [36] 'D' ascii 68/100
  0b001001111111110, // [37] 'E' ascii 69/101
  0b001001111111000, // [38] 'F' ascii 70/102
  0b001101101111101, // [39] 'G' ascii 71/103
  0b001111011111011, // [40] 'H' ascii 72/104
  0b111000100000100, // [41] 'I' ascii 73/105
  0b000111000010101, // [42] 'J' ascii 74/106
  0b001011011111011, // [43] 'K' ascii 75/107
  0b000000011111110, // [44] 'L' ascii 76/108
  0b010111011111011, // [45] 'M' ascii 77/109
  0b010100011111011, // [46] 'N' ascii 78/110
  0b000111111111111, // [47] 'O' ascii 79/111
  0b001111111111000, // [48] 'P' ascii 80/112
  0b100110101110111, // [49] 'Q' ascii 81/113
  0b001010111111011, // [50] 'R' ascii 82/114
  0b001101111101111, // [51] 'S' ascii 83/115
  0b111001110000100, // [52] 'T' ascii 84/116
  0b000111011111111, // [53] 'U' ascii 85/117
  0b000111011110101, // [54] 'V' ascii 86/118
  0b100111011111011, // [55] 'W' ascii 87/119
  0b001011011011011, // [56] 'X' ascii 88/120
  0b101111011100100, // [57] 'Y' ascii 89/121
  0b001011110011110, // [58] 'Z' ascii 90/122
  0b111001100000110, // [59] '[' ascii 91 (left bracket)
  0b001000001000001, // [60] '\' ascii 92 (back slash)
  0b111000110001100, // [61] ']' ascii 93 (right bracket)
  0b000010101000000, // [62] '^' ascii 94 (carat)
  0b000000000001110, // [63] '_' ascii 95 (underscore)
  0b000010100000000, // [64] '`' ascii 96 (tick)
};

//Define numbers.
unsigned long numbers[] = {
  0b000110101110101, // [0] 0       
  0b111000100000100, // [1] 1
  0b001111110111110, // [2] 2
  0b001111110001111, // [3] 3
  0b001111011100011, // [4] 4
  0b001101111101111, // [5] 5
  0b001101111111111, // [6] 6
  0b000111110000011, // [7] 7
  0b001111111111111, // [8] 8
  0b001111111100011, // [9] 9
  0b000000000000000, // [10] Off  ' ' (blank space)
  0b001100000100000, // [11] '-' negative
  0b000001111111110, // [12] 'C'elcius
  0b001001111111000, // [13] 'F'ahrenheit
};

// Pixel locations for letters.  First index is segment position on miniclock (0-3, right to left)
// Second index is the pixel position within the segment (0-14)
unsigned int letterPixelPos[4][15] = {
  {16,15,14,13,18,43,48,73,74,75,46,45,44,47,17},    //[0]  rightmost segment
  {20,11,10,9,22,39,52,69,70,71,50,41,40,51,21},    //[1]  second from right
  {24,7,6,5,26,35,56,65,66,67,54,37,36,55,25},    //[2]  third from right
  {28,3,2,1,30,31,60,61,62,63,58,33,32,59,29},    //[3]  leftmost, fourth from right
};

// Display Modes
struct ClockModes {
  byte indexNum;
  String modeName;
};
ClockModes modes[8] = {
  {0, "Time"},
  {1, "Date"},
  {2, "Temperature"},
  {3, "Countdown"},
  {4, "Scoreboard"},
  {5, "Text"},
  {6, "Time and Date"},
  {7, "Time and Temp"}
};
int numModes = sizeof(modes) / sizeof(modes[0]);

// Text Effects
struct TextEffects {
  byte indexNum;
  String effectName;
};
TextEffects effects[8] = {
  {0, "None"},
  {1, "Flash"},
  {2, "Flash-Alternate"},
  {3, "Fade-In"},
  {4, "Fade-Out"},
  {5, "Appear"},
  {6, "Appear-Flash"},
  {7, "Rainbow"}
};
int numEffects = sizeof(effects) / sizeof(effects[0]);
// =====================
//  Instantiate objects
// =====================
time_t now;
tm timeinfo;
WiFiUDP ntpUDP;
HTTPClient http;
ESP32Time rtc(0);           // offset handled via NTP time server
TwoWire bus1 = TwoWire(0);  // I2C Bus 1
DFRobot_AHT20 aht(bus1);
WebServer server(80);
DNSServer dnsServer;
CRGB LEDs[NUM_LEDS_MAX];
#if defined(MQTTMODE) && (MQTTMODE == 1 && (WIFIMODE == 1 || WIFIMODE == 2))
  WiFiClient espClient;
  PubSubClient client(espClient);
#endif

// ==============================
//  Function Prototypes/Declares
// ==============================
//Config Files
void readConfigFile();
void writeConfigFile(bool restart_ESP);
String getCurrentConfig();
void loadReminderConfig();
bool saveReminderConfig();
String getReminderConfig();
void loadDiscoveryConfig();
bool saveDiscoveryConfig();
void deleteDiscoveryConfig();
String getDiscoveryConfig();

//WiFi and Onboarding
void setupSoftAP();
bool setupWiFi();
void runOnboardingProcesses();

//MQTT & API
bool setup_mqtt();
void reconnect();
bool reconnect_soft();
bool mqttIsConnected();
void handleMQTTUpdates();
void publishMqttState(byte bitFlag);
void callback(char* topic, byte* payload, unsigned int length);
void handleAPI();
bool processCommand(String key, String val); 
void handleOTAUpdateMqtt();
bool parseBoolValue(String val);
byte getModeFromName(String val);
void publishLastBoot();

//Time and Time Related
bool syncTime();
void manualTimeSet(int sec, int min, int hr, int day, int mon, int yr);
bool parseExternalTime(String val);

//Temperature and Related
String getTemperatureTest();
int getExtTemperature(bool getData);
int getIntTemperature(bool getData);
void convertTemperatures();

//Reminders and Related
int getDaysInMonth(int year, int month);
long getJulianDay(int year, int month, int day);
void checkActiveReminders();
void dismissCurrentReminder();

//Web Page and Handlers
void setupWebHandlers();
void handleRoot();
void handleOnboard();
void handleOnboardStatus();
void webMainPageJson();
void handleMainPage();
void handleMainSave();
void handleMainCommand();

void webSystemPage();
void webSystemPageJson();
void handleSystem();

void webTimeTempPage();
void webTimeTempPageJson();
void handleTimeTemp();
void handleTimeSet();
void handleTempTest();

void webReminderPage();
void webReminderPageJson();
void handleReminders();

void webIntegratePage();
void webIntegratePageJson();
void handleIntegrations();
void handleDiscoverySave();
void publishDiscovery(bool add);
void publishVersionUpdate();

void webRestartPage();
void webFirmwareUpdate();
void handleWebUpdate();
void handleWebUpdateEnd();
void handleOTAUpdate();
void webConfigDump();
void handleInfoDump();
void webResetPage();
void handleNotFound();
//API JSON config Dumps
void infoDumpJson();
void configDumpJson();
void reminderDumpJson();
void discoveryDumpJson();
//LEDs and Related
void setupFastLED(byte pin);
void allLEDsOff();
void defineEffects();

//Display and Related
void displayLetter(byte number, byte segment, CRGB color);
void displayNumber(byte number, byte segment, CRGB color);
void displayDots(CRGB color);
void hideDots();
void displayOTA();
void displayWiFi();
void displayMQTT();
void updateClock();
void showDate();
void showTemperature();
void updateCountdown();
void updateScoreboard();
void updateText(String text, CRGB textColor = CRGB::Red);
//Text Effects
void updateTextFlash(String text, CRGB textColor = CRGB::Red);
void updateTextFlashAlternate(String textVal, CRGB textColor = CRGB::Red);
void updateTextFadeIn(String textVal, CRGB textColor = CRGB::Red);
void updateTextFadeOut(String textVal, CRGB textColor = CRGB::Red);
void updateTextAppear(String textVal, CRGB textColor = CRGB::Red, bool flash=0);
void updateTextRainbow(String textVal);
//Auto On/Off
void setAutoStates();
void checkAutoOnOff();
//Color Conversions
bool isValidHex(String hex);
bool splitRGBString(String colorVal, byte &r, byte &g, byte &b);
CRGB hexToCRGB(String hexString);
void hexToRgb(String hexString, byte &r, byte &g, byte &b);
void crgbToRgb(CRGB color, byte &r, byte &g, byte &b);
String crgbToHex(CRGB color);
CRGB rgbToCRGB(byte red, byte green, byte blue);
String rgbToHex(byte red, byte green, byte blue);
CRGB stringToCRGB(String color);
byte getRandomColor();

// ==============================
// ------------------------------
//         MAIN SETUP
// ------------------------------
// ==============================
void setup() {
  isBooting = true;
  bool bootIssue = false;
  // Serial monitor
  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.begin(115200);
    Serial.println("Reading Config...");
  #endif
  esp_netif_init();
  setupWebHandlers();
  readConfigFile();
  loadReminderConfig();
  if (onboarding) {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("Entering Onboarding setup...");
    #endif
    setupSoftAP();
  } else {
    //Configure LED display first, so it can be used to show boot progress.
    setupFastLED(ledDataPin);  
    FastLED.setDither(false);
    FastLED.setCorrection(TypicalLEDStrip);
    FastLED.setMaxPowerInVoltsAndMilliamps(5, milliamps);
    if (brightness >= 5) {
      FastLED.setBrightness(brightness);
    } else {
      FastLED.setBrightness(32);
    }
    fill_solid(LEDs, NUM_LEDS_MAX, CRGB::Black);
    FastLED.show();  
    
    bool networkReady = setupWiFi();
    if (!networkReady) {
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
          Serial.println("Wifi connect failed. Reentering onboarding...");
      #endif
      setupSoftAP();
      onboarding = true;
      //Show WiFi on display - may not show if different GPIO pin in use
      displayWiFi();
    } else {
      // ---------------------
      //  Normal boot process
      // ---------------------
      if (useOnboardLED) {
        pinMode(onboardLEDPin, OUTPUT);
        digitalWrite(onboardLEDPin, HIGH);
      }

      //Briefly show last 3 of IP Address
      if (showBootLEDs) {
        allLEDsOff();
        int lastDotIndex = baseIPAddress.lastIndexOf(".");
        String lastThree = "";
        if (lastDotIndex != -1) {
          lastThree = baseIPAddress.substring(lastDotIndex);
          updateText(lastThree, CRGB::Yellow);
          FastLED.show();
          delay(1000);
          allLEDsOff();
        }
      }

      //MQTT
      if (mqttEnabled) {
        //Attempt to connect to MQTT broker - if fails, disable MQTT
        if (!setup_mqtt()) {
          mqttEnabled = false;
          mqttConnected = false;
          displayMQTT();
          delay(1000);
        } else {
          //Update all MQTT states
          initialSyncRequired = true;
          syncStep = 0;
        }
      }

      //Display progress on LED strip - green passes/red fails
      allLEDsOff();
      //Setup button and buzzer GPIO pins
      if (useButtonA) pinMode(buttonAPin, INPUT_PULLUP);
      if (useButtonB) pinMode(buttonBPin, INPUT_PULLUP);
      if (useButtonC) pinMode(buttonCPin, INPUT_PULLUP);
      if (useBuzzer) {pinMode(buzzerPin, OUTPUT); digitalWrite(buzzerPin, LOW);}
      if (showBootLEDs)
        if ((useButtonA) || (useButtonB) ||(useButtonC) || (useBuzzer)) {
          LEDs[0] = CRGB::Lime;
        } else {
          LEDs[0] = CRGB::Black;
        }
        FastLED.show();
      //Setup AHT20 if enabled and in use
      if (useTempSensor) {
        bus1.begin(ahtDatPin, ahtClkPin, 100000);
        uint8_t status = aht.begin();
        if (status > 0) {
          #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
              Serial.print("AHT20 init failed with code: ");
              Serial.println(status);
          #endif
          //disable sensor
          useTempSensor = false;
          if (showBootLEDs) {
            LEDs[1] = CRGB::Red;
            FastLED.show();
          }
          bootIssue = true;
        } else {
          delay(100);
          intTemperature = getIntTemperature(true);
          if (showBootLEDs) {
            LEDs[1] = CRGB::Lime;
            FastLED.show();
          }
        }
      } else if (showBootLEDs) {
        if ((tempIntSource == 1) || (tempIntSource == 2)) {
          LEDs[1] = CRGB::Yellow;
        } else {
          LEDs[1] = CRGB::Black;
        }
        FastLED.show();
      }
      //Get initial exterior temperature if OWM is source
      if (tempExtSource == 3) {
        extTemperature = getExtTemperature(true);
        if (extTemperature == -99) {
          if (showBootLEDs) {
            LEDs[2] = CRGB::Red;
            FastLED.show();
          }
          bootIssue = true;
          extTemperature = 0;
        }
      } else if (showBootLEDs) {
        if ((tempExtSource == 1) || (tempExtSource == 2)) {
          LEDs[2] = CRGB::Yellow;
        } else {
          LEDs[2] = CRGB::Black;
        }
        FastLED.show();
      }
      //Initialize time server
      if (timeSource == 3) {  //&& (autoSync) {
        if (autoSync) {
          sntp_set_sync_interval(autoSyncInterval * 60000UL);  //convert to ms
        }
        configTime(0, 0, ntpServer.c_str());  //offset in seconds
        setenv("TZ", timeZone.c_str(), 1);
        tzset();
        //Get initial time
        if (syncTime()) {
          if (!autoSync) {
            esp_sntp_stop(); // Boot sync only: stop background periodic NTP polling
          }
          delay(100);
          curMonth = rtc.getMonth() + 1;
          curDay = rtc.getDay();
          if (showBootLEDs) {
            LEDs[3] = CRGB::Lime;
            FastLED.show();
          }
        } else {
          //Reset time source to 0 (manual) and set initial time
          timeSource = 0; 
          manualTimeSet(0, 0, 0, 1, 1, 2026);
          if (showBootLEDs) {
            LEDs[3] = CRGB::Red;
            FastLED.show();
          }
          bootIssue = true;
        }
      } else {
        //Manually set time to midnight, Jan 1, 2026
        manualTimeSet(0, 0, 0, 1, 1, 2026);
        if (showBootLEDs) {
          LEDs[3] = CRGB::Yellow;
          FastLED.show();
        }
      }
  
      if (timeSource != 1) {
        publishLastBoot();
      }

      //Check and Set Auto on/off states
      setAutoStates();
      if ((showBootLEDs) && (bootIssue)) {
        delay(2000);
      } else {
        delay(500);
      }
      allLEDsOff();
      // Setup Arduino OTA Updates
      ArduinoOTA.setHostname(otaHostName.c_str());
      ArduinoOTA.onStart([]() {
        String type;
        if (ArduinoOTA.getCommand() == U_FLASH) {
          type = "sketch";
        } else { // U_FS
          type = "filesystem";
        }
        // NOTE: if updating FS this would be the place to unmount FS using FS.end()
      });
      ArduinoOTA.begin();
    }
  }
  allLEDsOff();
  ledState = (brightness > 0);
  powerOn = true;
  isBooting = false;
}

// ******************************
// ------------------------------
//          MAIN LOOP
// ------------------------------
// ******************************
void loop() {

  if (onboarding) {
    //Process DNS queries if running in AP mode
    dnsServer.processNextRequest();
  }  
  //Handle OTA updates when OTA flag set via HTML call to http://ip_address/otaupdate
  if (ota_flag) {
    if (ota_time == ota_time_window) {
      displayOTA();  //Show update on LED strip
    }
    uint32_t ota_time_start = millis();
    while (ota_time_elapsed < ota_time) {
      ArduinoOTA.handle();  
      ota_time_elapsed = millis()-ota_time_start;   
      delay(10); 
    }
    ota_flag = false;
    allLEDsOff();
  }
  //Handle any web calls
  server.handleClient();
  if (onboarding) {
    runOnboardingProcesses();
  } else {
    //Normal loop processing here
    //Handle any MQTT updates (if enabled and connected)
    handleMQTTUpdates();
    
    //Handle button presses
    int buttonAState = digitalRead(buttonAPin);
    int buttonBState = digitalRead(buttonBPin);
    int buttonCState = digitalRead(buttonCPin);
    
    // --- NON-BLOCKING MQTT BUTTON CLEAR TIMERS ---
    // (Kept outside powerOn so they successfully clear even if power is toggled)
    if (btnAClearTime > 0 && millis() > btnAClearTime) {
      if (mqttEnabled && mqttIsConnected()) client.publish((String("stat/") + mqttTopicPub + "/button_a").c_str(), "OFF", false);
      btnAClearTime = 0;
    }
    if (btnBClearTime > 0 && millis() > btnBClearTime) {
      if (mqttEnabled && mqttIsConnected()) client.publish((String("stat/") + mqttTopicPub + "/button_b").c_str(), "OFF", false);
      btnBClearTime = 0;
    }
    if (btnCClearTime > 0 && millis() > btnCClearTime) {
      if (mqttEnabled && mqttIsConnected()) client.publish((String("stat/") + mqttTopicPub + "/button_c").c_str(), "OFF", false);
      btnCClearTime = 0;
    }
    //Only run normal processing if not in override mode
    if (!sysOverride) {
      // ==========================================
      //  BUTTON A: POWER TOGGLE & MODE (Always On)
      // ==========================================
      if (buttonAState == LOW) {
        if (!btnAActive && (millis() - lastButtonPress > 400)) {
          // Button just pressed
          btnAActive = true;
          btnATimer = millis();
          btnALongPressHandled = false;
        } else if (btnAActive && !btnALongPressHandled && (millis() - btnATimer > 1000)) {
          // LONG PRESS (Held for > 1 second)
          btnALongPressHandled = true; // Prevents triggering repeatedly while held
          if (powerOn) {
            powerOn = false;
            allLEDsOff(); // Execute exactly once
            mqttUpdateMask |= (1ULL << BIT_POWER);
          }
        }
      } else if (buttonAState == HIGH && btnAActive) {
        // BUTTON RELEASED
        btnAActive = false;
        lastButtonPress = millis(); // Reset debounce
        
        if (!btnALongPressHandled) {
          // SHORT PRESS (Released before 1 second)
          if (!powerOn) {
            // Wake up the device (but don't change the mode yet)
            powerOn = true;
            mqttUpdateMask |= (1ULL << BIT_POWER);
          } else {
            // Normal behavior: Change Mode
            clockMode = clockMode + 1;
            if (clockMode > 7) clockMode = 0;
            mqttUpdateMask |= (1ULL << BIT_MODE);
            
            if (mqttEnabled && mqttIsConnected()) client.publish((String("stat/") + mqttTopicPub + "/button_a").c_str(), "ON", false);
            btnAClearTime = millis() + 500;
          }
        }
      }

      // ==========================================
      //  BUTTONS B & C: DEVICE CONTROLS (Only when On)
      // ==========================================
      //Check for any active reminders
      static unsigned long lastReminderCheck = 0;
      if (millis() - lastReminderCheck >= 1000) {
        lastReminderCheck = millis();
        checkActiveReminders();
      }
      //Check to see if reminder should override the power setting and show even when power is off
      bool forceWakeActive = hasActiveReminder && (adHocAlertActive || (activeReminderIndex >= 0 && reminders[activeReminderIndex].forceWake));

      if (powerOn || forceWakeActive) {
        //Update temperatures per cycle times
        if ((tempExtSource == 3) && (tempExtUpdateCount <= 0)) {
          int oldExt = extTemperature;
          extTemperature = getExtTemperature(true);
          if (oldExt != extTemperature) mqttUpdateMask |= (1ULL << BIT_TEMPS);
        }
        if ((tempIntSource == 3) && (tempIntUpdateCount <= 0)) {
          int oldInt = intTemperature;
          intTemperature = getIntTemperature(true);
          if (oldInt != intTemperature) mqttUpdateMask |= (1ULL << BIT_TEMPS);
        }  

        if (clockMode != 3) timerRunning = false;

        // Wrap B & C in the standard debounce timer
        if (millis() - lastButtonPress > 400) { 
          bool buttonPressed = false;

          if (hasActiveReminder) {
            if (buttonBState == LOW) {
              // Button B always dismisses the reminder completely
              dismissCurrentReminder();
              buttonPressed = true;
            } else if (buttonCState == LOW) {
              // Button C mutes the audio (if configured), leaving the visual overlay active
              uint8_t bDur = adHocAlertActive ? adHocBuzzDur : (activeReminderIndex >= 0 ? reminders[activeReminderIndex].buzzDurationSec : 0);
              if (bDur > 0 && !currentReminderMuted) {
                currentReminderMuted = true;
                digitalWrite(buzzerPin, LOW); // Instantly silence if it is currently buzzing
                buttonPressed = true;
              }
              // If no audio is configured (bDur == 0), Button C intentionally does nothing
            }          
          } else if ((buttonBState == LOW) && (buttonCState == HIGH)) {
            // Button B: Toggle Timer / Increase Left Score / etc        
            if (clockMode == 0) {
              brightness = constrain(brightness + 10, 3, 255);
              mqttUpdateMask |= (1ULL << BIT_BRIGHTNESS);
            } else if (clockMode == 1) {
              dateFormat = ((dateFormat == 0) ? 1 : 0);
              mqttUpdateMask |= (1ULL << BIT_DATE_FMT);
            } else if (clockMode == 2) {
              tempDisplay = tempDisplay + 1;
              if (tempDisplay > 2) tempDisplay = 0;
              mqttUpdateMask |= (1ULL << BIT_TEMP_DISP);
            } else if (clockMode == 3) {
              if (!timerRunning && remCountdownMillis > 0) {
                endCountDownMillis = millis() + remCountdownMillis;
                timerRunning = true;
                mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
              } else if (timerRunning) {
                remCountdownMillis = endCountDownMillis - millis();
                timerRunning = false;  
                mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
              }  
            } else if (clockMode == 4) {
              if ((scoreLeft < 99) && (!scoreDirDown)) {
                scoreLeft = scoreLeft + 1;
                mqttUpdateMask |= (1ULL << BIT_SCORES);
              } else if ((scoreLeft > 0) && (scoreDirDown)) {
                scoreLeft = scoreLeft - 1;
                mqttUpdateMask |= (1ULL << BIT_SCORES);
              }
            }
            
            if (mqttEnabled && mqttIsConnected()) client.publish((String("stat/") + mqttTopicPub + "/button_b").c_str(), "ON", false);
            btnBClearTime = millis() + 500;
            buttonPressed = true;
          }
          // Button C: Reset Timer / Increase Right Score / etc  
          else if ((buttonCState == LOW) && (buttonBState == HIGH)) {
            if (clockMode == 0) {
              brightness = constrain(brightness-10, 3, 255);
              mqttUpdateMask |= (1ULL << BIT_BRIGHTNESS);
            } else if (clockMode == 2) {
              convertTemperatures();
              tempSymbol = ((tempSymbol == 12) ? 13 : 12);
              mqttUpdateMask |= (1ULL << BIT_TEMPS);
              mqttUpdateMask |= (1ULL << BIT_TEMP_SYM);
            } else if (clockMode == 3) {
              timerRunning = false;
              initCountdownMillis = (countdownMin * 60000UL) + (countdownSec * 1000UL);
              countdownMilliSeconds = initCountdownMillis;
              remCountdownMillis = initCountdownMillis;
              endCountDownMillis = millis() + initCountdownMillis;
              mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
              mqttUpdateMask |= (1ULL << BIT_TIMER);
            } else if (clockMode == 4) {
              if ((scoreRight < 99) && (!scoreDirDown)) {
                scoreRight = scoreRight + 1;
                mqttUpdateMask |= (1ULL << BIT_SCORES);
              } else if ((scoreRight > 0) && (scoreDirDown)) {
                scoreRight = scoreRight - 1;
                mqttUpdateMask |= (1ULL << BIT_SCORES);
              }
            }

            if (mqttEnabled && mqttIsConnected()) client.publish((String("stat/") + mqttTopicPub + "/button_c").c_str(), "ON", false);
            btnCClearTime = millis() + 500;
            buttonPressed = true;
          }
          // Button B + Button C: Clear Timer / Reset Scores
          else if ((buttonBState == LOW) && (buttonCState == LOW)) {
            if ((clockMode == 3) && (!timerRunning)) {
              countdownMilliSeconds = 0;
              endCountDownMillis = 0;
              remCountdownMillis = 0;
              initCountdownMillis = 0;
            } else if (clockMode == 4) {
              if (scoreDirDown) {
                scoreLeft = scoreLeft_dflt;
                scoreRight = scoreRight_dflt;
              } else {
                scoreLeft = 0;
                scoreRight = 0;
              }
              mqttUpdateMask |= (1ULL << BIT_SCORES);
            }
            
            if (mqttEnabled && mqttIsConnected()) {
              client.publish((String("stat/") + mqttTopicPub + "/button_b").c_str(), "ON", false);
              client.publish((String("stat/") + mqttTopicPub + "/button_c").c_str(), "ON", false);
            }
            btnBClearTime = millis() + 500;
            btnCClearTime = millis() + 500;
            buttonPressed = true;
          }

          if (buttonPressed) {
            lastButtonPress = millis();
          }
        }

        unsigned long currentMillis = millis(); 
        static unsigned long prevEffectTime = 0;
        if (powerOn && !isShowingReminder && (clockMode == 5) && (textEffect > 0)) {
          //Text Mode - text effect handling
          if ((oldMode != clockMode) || (oldTextEffect != textEffect)) {
            allLEDsOff();
            oldMode = clockMode;
            oldTextEffect = textEffect;
            textRowActive = 1;   //Will result in first row being shown first
            appearCount = 99;
            prevTextTime = currentMillis;
          }
          if (textRowCount > 1) {
            if ((textEffect >= 2) && (textEffect <= 6)) {  
              if (appearCount == 88) {
                textRowActive = (textRowActive == 1) ? 2 : 1;
                appearCount = 99;
              }
            } else {
              if ((currentMillis - prevTextTime) >= textRowPeriod) {
                textRowActive = (textRowActive == 1) ? 2 : 1;
                prevTextTime = currentMillis;
              }  
            }
          } else {
            textRowActive = 1;
          }
          String textVal = (textRowActive == 1) ? textOne : textTwo;
          CRGB textColor = (textRowActive == 1) ? textOneColor : textTwoColor;      
          yield();
          if ((currentMillis - prevEffectTime) > textEffectPeriod) {
            prevEffectTime = currentMillis;
            switch (textEffect) {
              case 1:  //Flash
                updateTextFlash(textVal, textColor);
                break;
              case 2:  //Flash-Alternate
                updateTextFlashAlternate(textVal, textColor);
                break;
              case 3: //Fade-In
                if (textEffect != oldTextEffect) {
                  effectBrightness = 0;
                  oldTextEffect = textEffect;
                }
                updateTextFadeIn(textVal, textColor);
                FastLED.setBrightness(effectBrightness);
                break;
              case 4: //Fade-Out
                if (textEffect != oldTextEffect) {
                  effectBrightness = brightness;
                  oldTextEffect = textEffect;
                }
                updateTextFadeOut(textVal, textColor);
                FastLED.setBrightness(effectBrightness);
                break;
              case 5: //Appear
                if (textEffect != oldTextEffect) {
                  appearCount = 99;
                  oldTextEffect = textEffect;
                }
                updateTextAppear(textVal, textColor, false);
                FastLED.setBrightness(brightness);
                break;
              case 6: //Appear-Flash
                if (textEffect != oldTextEffect) {
                  appearCount = 99;
                  oldTextEffect = textEffect;
                }
                updateTextAppear(textVal, textColor, true);
                FastLED.setBrightness(brightness);
                break;
              case 7: //Rainbow
                updateTextRainbow(textVal);
                FastLED.setBrightness(brightness);
                break;
              default:
                updateText(textVal, textColor);
                break;
            }
            FastLED.show();
            ledState = (brightness > 0);
          }
        } 
        if (currentMillis - prevTime >= 1000) {
          //Code here only executes once per second
          prevTime = currentMillis;

          // --- DECREMENTS SO TEMPS ACTUALLY POLL ---
          if (tempExtUpdateCount > 0) tempExtUpdateCount--;
          if (tempIntUpdateCount > 0) tempIntUpdateCount--;
          // -----------------------------------------

          // <=== Reminder Audio Alert Logic ===>
          if (hasActiveReminder && useBuzzer && !currentReminderMuted) {
            uint8_t bDur = adHocAlertActive ? adHocBuzzDur : (activeReminderIndex >= 0 ? reminders[activeReminderIndex].buzzDurationSec : 0);
            uint16_t bInt = adHocAlertActive ? adHocBuzzInt : (activeReminderIndex >= 0 ? reminders[activeReminderIndex].buzzIntervalSec : 0);
            if (bDur > 0) {
              if (lastBuzzTriggerTime == 0) {
                // First trigger
                lastBuzzTriggerTime = millis();
                digitalWrite(buzzerPin, HIGH);
                lastBuzzStartTime = millis();
              } else if (lastBuzzStartTime > 0 && (millis() - lastBuzzStartTime >= (bDur * 1000UL))) {
                // Turn off buzzer after duration and start the repeat pause timer from now
                digitalWrite(buzzerPin, LOW);
                lastBuzzStartTime = 0;
                lastBuzzTriggerTime = millis();
              } else if (bInt > 0 && lastBuzzStartTime == 0 && (millis() - lastBuzzTriggerTime >= (bInt * 1000UL))) {
                // Repeat interval (in seconds) reached, sound it again
                lastBuzzTriggerTime = millis();
                digitalWrite(buzzerPin, HIGH);
                lastBuzzStartTime = millis();
              }
            }          
          } else if (lastBuzzTriggerTime != 0) {
            // Reset state if reminder ends on its own
            digitalWrite(buzzerPin, LOW);
            lastBuzzTriggerTime = 0;
            lastBuzzStartTime = 0;
          }
          bool runNormalDisplay = true;

          if (hasActiveReminder) {
            if (!powerOn) {
              // Power Off / Force Wake Mode
              isShowingReminder = true;
              runNormalDisplay = false;
              
              String rText1 = "";
              String rText2 = "";
              CRGB rColor1 = textOneColor;
              CRGB rColor2 = textTwoColor;

              if (adHocAlertActive) {
                rText1 = adHocTextOne;
                rText2 = adHocTextTwo;
                rColor1 = adHocColorOne; 
                rColor2 = adHocColorTwo;               
              } else if (activeReminderIndex >= 0) {
                rText1 = String(reminders[activeReminderIndex].textOne);
                rText2 = String(reminders[activeReminderIndex].textTwo);
                rColor1 = hexToCRGB(String(reminders[activeReminderIndex].colorOne));
                rColor2 = hexToCRGB(String(reminders[activeReminderIndex].colorTwo));
              }

              bool hasTwoLines = (rText2.length() > 0);
              int maxStates = hasTwoLines ? 3 : 2; 
              
              if (overlayAltCount >= maxStates) {
                overlayAltCount = 0; // Reset state machine
              }

              allLEDsOff(); // Clear canvas
              
              if (overlayAltCount == 0) {
                updateText(rText1, rColor1);
                reminderTextTwoActive = false;
              } else if (overlayAltCount == 1 && hasTwoLines) {
                updateText(rText2, rColor2);
                reminderTextTwoActive = true;
              } else {
                // Blank state (nothing to draw)
              }
              
              overlayAltCount++;

            } else {
              // Power On Mode
              if (!isShowingReminder) {
                if (overlayPrimCount < primModeCycleTime) {
                  overlayPrimCount++;
                } else {
                  isShowingReminder = true;
                  overlayAltCount = 0;
                  reminderTextTwoActive = false;
                  allLEDsOff();
                }
              }

              if (isShowingReminder) {
                if (overlayAltCount >= altModeCycleTime) {
                  isShowingReminder = false;
                  overlayPrimCount = 0;
                  allLEDsOff(); 
                  runNormalDisplay = true; 
                } else {
                  runNormalDisplay = false;
                  overlayAltCount++;
    
                  String rText1 = "";
                  String rText2 = "";
                  CRGB rColor1 = textOneColor;
                  CRGB rColor2 = textTwoColor;
    
                  if (adHocAlertActive) {
                    rText1 = adHocTextOne;
                    rText2 = adHocTextTwo;
                    rColor1 = adHocColorOne; 
                    rColor2 = adHocColorTwo;
                  } else if (activeReminderIndex >= 0) {
                    rText1 = String(reminders[activeReminderIndex].textOne);
                    rText2 = String(reminders[activeReminderIndex].textTwo);
                    rColor1 = hexToCRGB(String(reminders[activeReminderIndex].colorOne));
                    rColor2 = hexToCRGB(String(reminders[activeReminderIndex].colorTwo));
                  }
    
                  bool hasTwoLines = (rText2.length() > 0);
                  int halfTime = altModeCycleTime / 2;
                  if (halfTime == 0) halfTime = 1; 
    
                  if (hasTwoLines && overlayAltCount > halfTime) {
                    if (!reminderTextTwoActive) {
                      allLEDsOff();
                      reminderTextTwoActive = true;
                    }
                    updateText(rText2, rColor2);
                  } else {
                    updateText(rText1, rColor1);
                  }
                }
              }
            }
          } else {
            isShowingReminder = false;
            overlayPrimCount = 0;
            overlayAltCount = 0;
          }

          // Wrap the normal display logic so it only runs if the overlay is inactive
          if (runNormalDisplay && powerOn) {
            if (!(clockMode == 5 && textEffect > 0)) {
              if (oldMode != clockMode) {
                allLEDsOff();
                oldMode = clockMode;            
                // If entering a dual mode, force the primary counter to its max 
                // so it instantly skips to the alternate display on the first run.
                if (clockMode == 6 || clockMode == 7) {
                  dualModePrimCount = primModeCycleTime; 
                } else {
                  dualModePrimCount = 0;
                }
                dualModeAltCount = 0;
              }
            
              switch (clockMode) {
                case 0:         //Normal Clock Mode
                  updateClock();
                  break;
                case 1:         //Date
                  showDate();
                  break;
                case 2:         //Temperature(s)
                  showTemperature();
                  break;
                case 3:         //Countdown timer
                  updateCountdown();
                  break;
                case 4:         //Scoreboard 
                  updateScoreboard();
                  break;
                case 5:         //Text
                  if (textRowCount > 1) {
                    if ((currentMillis - prevTextTime) >= textRowPeriod) {
                      if (textRowActive == 1) {
                        updateText(textOne, textOneColor);
                        textRowActive = 2;
                      } else if (textRowActive == 2) {
                        updateText(textTwo, textTwoColor);
                        textRowActive = 1;
                      }
                      prevTextTime = currentMillis;
                    }
                  } else {
                    updateText(textOne, textOneColor);
                  }
                  break;
                case 6:    //Time & Date - will "fall through" to case 7
                case 7:    //Time & Temp 
                  if (dualModePrimCount < primModeCycleTime) {
                    //Show primary (clock)
                    if (dualModePrimCount == 0) {
                      allLEDsOff();
                    }
                    updateClock();
                    dualModePrimCount++;
                  } else {   
                    //Primary time is up, switch to the alternate mode
                    if (dualModeAltCount == 0) {
                      allLEDsOff();
                    }
                    if (clockMode == 6) {
                      showDate();
                    } else {
                      showTemperature();
                    }
                    dualModeAltCount++;
                    //If alternate time is up, reset both counters to start the cycle over
                    if (dualModeAltCount >= altModeCycleTime) {
                      dualModePrimCount = 0;
                      dualModeAltCount = 0;
                    }
                  }
                  break;
                default:
                  break;
              } 
            } 
          }
          if (!(clockMode == 5 && (textEffect == 3 || textEffect == 4))) {
            FastLED.setBrightness(brightness);
          }
          FastLED.show();
          ledState = (brightness > 0);
        }
      }
      //Check for auto off/on - outside powerOn check so it can wake the device
      if ((autoOnOff) && ((autoOnValid) || (autoOffValid))) {
        unsigned long autoMillis = millis();
        if ((autoMillis - prevAutoTime) >= 1000) {
          prevAutoTime = autoMillis;
          checkAutoOnOff();
        }
      }
    }  
    delay(20);
  }
}

//==========================================
// CONFIGURATION FILES FUNCTIONS (LittleFS)
//==========================================
//------------------------------
// Read Main Configuration File
//------------------------------
void readConfigFile() {
  if (LittleFS.begin(FORMAT_LITTLEFS_IF_FAILED)) {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("mounted file system");
    #endif
    if (LittleFS.exists("/config.json")) {
      //file exists, reading and loading
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
            Serial.println("reading config file");
      #endif
      File configFile = LittleFS.open("/config.json", "r");
      if (configFile) {
        #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
                Serial.println("opened config file");
        #endif
        size_t size = configFile.size();
        // Allocate a buffer to store contents of the file.
        std::unique_ptr<char[]> buf(new char[size]);

        configFile.readBytes(buf.get(), size);
        JsonDocument json;
        auto deserializeError = deserializeJson(json, buf.get());
        serializeJson(json, Serial);
        if (!deserializeError) {

          #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
            Serial.println("\nparsed json");
          #endif
          // Read values here from LittleFS (use defaults for all values in case they don't exist to avoid potential boot loop)
          //DON'T NEED TO STORE OR RECALL WIFI INFO - Written to flash automatically by library when successful connection.
          deviceName = json["device_name"] | "MiniClock01";
          milliamps = json["milli_amps"] | 5000;
          numLEDs = constrain((int)(json["led_count"] | 75), 1, NUM_LEDS_MAX);
          clockMode_dflt = json["clock_mode"] | 0;
          primModeCycleTime = json["prim_mode_time"] | 10;
          altModeCycleTime = json["alt_mode_time"] | 2;
          brightness_dflt = constrain((int)(json["brightness"] | 64), 0, 255);
          ledDataPin = json["led_data_pin"] | LED_DATA_PIN;
          ahtDatPin = json["aht_dat_pin"] | AHT_SDA_PIN;
          ahtClkPin = json["aht_clk_pin"] | AHT_SCL_PIN;
          buzzerPin = json["buzzer_pin"] | BUZZER_PIN;
          buttonAPin = json["button_a_pin"] | BUTTON_A_PIN;
          buttonBPin = json["button_b_pin"] | BUTTON_B_PIN;
          buttonCPin = json["button_c_pin"] | BUTTON_C_PIN;
          onboardLEDPin = json["onboard_led_pin"] | ESP_LED_PIN;
          showBootLEDs = json["show_boot_leds"] | 1;
          useTempSensor = json["use_temp_sensor"] | 0;
          useBuzzer = json["use_buzzer"] | 0;
          buzzerDur_dflt = constrain((int)(json["buzzer_dur"] | 2), 0, 5);
          useButtonA = json["use_button_a"] | 0;
          useButtonB = json["use_button_b"] | 0;
          useButtonC = json["use_button_c"] | 0;
          useOnboardLED = json["use_onboard_led"] | 1;
          showBootLEDs = json["show_boot_leds"] | 1;

          autoOnOff = json["auto_on_off"] | 0;
          autoOffHr = json["auto_off_hr"] | 0;
          autoOffMin = json["auto_off_min"] | 0;
          autoOffBrightness = json["auto_off_bright"] | 0;
          autoOnHr = json["auto_on_hr"] | 0;
          autoOnMin = json["auto_on_min"] | 1;
          autoOnBrightness = json["auto_on_bright"] | brightness_dflt;

          timeSource = json["time_source"] | 0;
          hourFormat_dflt = json["hour_format"] | 12;
          dateFormat_dflt = json["date_format"] | 0;
          amPmLED_dflt = json["am_pm_led"] | 0;
          ntpServer = json["ntp_server"] | "pool.ntp.org";
          timeZone = json["time_zone"] | TIMEZONE;
          autoSync = json["auto_sync"] | 1;
          autoSyncInterval = json["auto_sync_int"] | 60;

          tempSymbol_dflt = json["temp_symbol"] | 13;  //13 = °F
          tempDisplay_dflt = json["temp_display"] | 0; //0 = dual
          tempExtSource = json["temp_ext_source"] | 0; //0 = None
          tempIntSource = json["temp_int_source"] | 0; //0 = None
          tempCorrect_dflt = json["temp_correct"] | 0.0f;
          owmKey = json["owm_key"] | "NA";
          owmLat = json["owm_lat"] | "39.8083";        //Geo-Center of US; Lebanon, KS
          owmLong = json["owm_long"] | "-98.555";
          owmUpdatePer = json["owm_period"] | 15;
          ahtUpdatePer = json["aht_period"] | 5;

          countdownMin_dflt = json["count_min"] | 0;
          countdownSec_dflt = json["count_sec"] | 0;
          countBuzzer_dflt = json["count_buzzer"] | 0;

          scoreLeft_dflt = json["score_left"] | 0;
          scoreRight_dflt = json["score_right"] | 0;
          scoreDirDown_dflt = json["score_dir_down"] | 0;

          textOne_dflt = json["text_one"] | "ONE";
          textTwo_dflt = json["text_two"] | "TWO";
          textRowInterval_dflt = json["text_row_interval"] | 1;
          textEffect_dflt = json["text_effect"] | 0;  //0 = None
          textSpeed_dflt = json["text_speed"] | 1;

          //Config values stored as hex colors.  Convert to CRGB for local use
          clockColor_dflt = hexToCRGB(json["clock_color"] | "#0000ff");                    //default blue
          pmDotColor_dflt = hexToCRGB(json["pm_dot_color"] | "#0000ff");                   //default blue
          dateMoColor_dflt = hexToCRGB(json["date_mo_color"] | "#00ffff");                 //default cyan
          dateDayColor_dflt = hexToCRGB(json["date_day_color"] | "#ff00ff");               //default magenta
          tempIntColor_dflt = hexToCRGB(json["temp_int_color"] | "#ff0000");               //default red
          tempExtColor_dflt = hexToCRGB(json["temp_ext_color"] | "#00ff00");               //default green
          countColor_dflt = hexToCRGB(json["count_color"] | "#00ff00");                    //default green
          countPausedColor_dflt = hexToCRGB(json["count_paused_color"] | "#ffa500");       //default orange
          countFinalMinColor_dflt = hexToCRGB(json["count_finalmin_color"] | "#ff0000");   //default red
          scoreLeftColor_dflt = hexToCRGB(json["score_left_color"] | "#ff0000");           //default red
          scoreRightColor_dflt = hexToCRGB(json["score_right_color"] | "#00ff00");         //default green
          textOneColor_dflt = hexToCRGB(json["text_one_color"] | "#ff0000");               //default red
          textTwoColor_dflt = hexToCRGB(json["text_two_color"] | "#ff0000");               //default red

          mqttEnabled = json["mqtt_enabled"] | 0;
          mqttAddr_1 = json["mqtt_addr_1"] | 0;
          mqttAddr_2 = json["mqtt_addr_2"] | 0;
          mqttAddr_3 = json["mqtt_addr_3"] | 0;
          mqttAddr_4 = json["mqtt_addr_4"] | 0;
          
          if ((mqttAddr_1 == 0) && (mqttAddr_2 == 0) && (mqttAddr_3 == 0) && (mqttAddr_4 == 0)) {
            //Disable MQTT if IP = 0.0.0.0
            mqttEnabled = false;
            mqttConnected = false;
          } else if (!mqttEnabled) {
            //Set IP to 0.0.0.0 if MQTT is disabled
            mqttAddr_1 = 0;
            mqttAddr_2 = 0;
            mqttAddr_3 = 0;
            mqttAddr_4 = 0;
          }
          mqttPort = json["mqtt_port"] | 0;
          mqttAutoRefresh = json["mqtt_auto_refresh"] | 0;
          mqttTelePeriod = json["mqtt_tele_period"] | 720;  //every 12 hours
          mqttUser = json["mqtt_user"] | "mqttuser";
          mqttPW = json["mqtt_pw"] | "mqttpwd";
          mqttTopicSub = json["mqtt_topic_sub"] | "miniclock";
          mqttTopicPub = json["mqtt_topic_pub"] | "miniclock";
          mqttTimeTopic = json["mqtt_time_topic"] | "cmnd/live";
          mqttLiveTime = json["mqtt_live_time"] | 0;
          apiLiveTime = json["api_live_time"] | 0;

         //=== Set or calculate other globals =====
          wifiHostName = deviceName;
          mqttClient = deviceName;
          otaHostName = deviceName + "_OTA";
         // Temperature update vars 
          tempExtUpdatePer = owmUpdatePer * 60;  //Convert from minutes to seconds
          tempIntUpdatePer = ahtUpdatePer * 60;  //Convert from minutes to seconds
         // Countdown timer vars 
          if (countdownMin_dflt > 99) countdownMin_dflt = 99;
          if (countdownSec_dflt > 59) countdownSec_dflt = 59;
          initCountdownMillis = ((countdownMin_dflt * 60) + countdownSec_dflt) * 1000;
          countdownMilliSeconds = initCountdownMillis;
          remCountdownMillis = initCountdownMillis;
         // Text & Effect Vars
          textRowPeriod = (textRowInterval_dflt * 1000);
          textEffectPeriod = int(2750 - (textSpeed_dflt * 250));  //Based on effect speed of 1-10: 2500ms - 250ms
          textRowCount = ((textTwo_dflt.length() > 0) ? 2 : 1);

         //=== Set all 'active' vars to the initial defaults
          clockMode = clockMode_dflt;
          brightness = brightness_dflt;
          buzzerDur = buzzerDur_dflt;
          tempSymbol = tempSymbol_dflt;
          tempDisplay = tempDisplay_dflt;
          tempCorrect = tempCorrect_dflt;
          hourFormat = hourFormat_dflt;
          dateFormat = dateFormat_dflt;
          amPmLED = amPmLED_dflt;
          countdownMin = countdownMin_dflt;
          countdownSec = countdownSec_dflt;
          countBuzzer = (useBuzzer ? countBuzzer_dflt : 0);
          scoreLeft = scoreLeft_dflt;
          scoreRight = scoreRight_dflt;
          scoreDirDown = scoreDirDown_dflt;
          textOne = textOne_dflt;
          textTwo = textTwo_dflt;
          textRowInterval = textRowInterval_dflt;
          textEffect = textEffect_dflt;
          textSpeed = textSpeed_dflt;
          clockColor = clockColor_dflt;
          pmDotColor = pmDotColor_dflt;
          dateMoColor = dateMoColor_dflt;
          dateDayColor = dateDayColor_dflt;
          tempIntColor = tempIntColor_dflt;
          tempExtColor = tempExtColor_dflt;
          countColor = countColor_dflt;
          countPausedColor = countPausedColor_dflt;
          countFinalMinColor = countFinalMinColor_dflt;
          scoreLeftColor = scoreLeftColor_dflt;
          scoreRightColor = scoreRightColor_dflt;
          textOneColor = textOneColor_dflt;
          textTwoColor = textTwoColor_dflt;
        } else {
          #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
            Serial.println("failed to load json config");
          #endif
          onboarding = true;
        }
        configFile.close();
      } else {
        onboarding = true;
      }
    } else {
      onboarding = true;
    }
    LittleFS.end();
  } else {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
      Serial.println("failed to mount FS");
    #endif
    onboarding = true;
  }
}

//-------------------------------
// Write Main Configuration File
//-------------------------------
void writeConfigFile(bool restart_ESP) {
  // Writes new settings to LittleFS (new boot defaults)
  if (LittleFS.begin()) {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
      Serial.println("Attempting to update boot settings");
    #endif
    JsonDocument json;
    json.clear();

    json["device_name"] = deviceName;
    json["milli_amps"] = milliamps; 
    json["led_count"] = numLEDs;
    json["led_data_pin"] = ledDataPin;
    json["brightness"] = brightness_dflt;  
    json["clock_mode"] = clockMode_dflt;
    json["prim_mode_time"] = primModeCycleTime;
    json["alt_mode_time"] = altModeCycleTime;

    json["use_onboard_led"] = ((useOnboardLED) ? 1 : 0);    
    json["onboard_led_pin"] = onboardLEDPin;

    json["show_boot_leds"] = ((showBootLEDs) ? 1 : 0);

    json["use_temp_sensor"] = ((useTempSensor) ? 1 : 0);
    json["aht_dat_pin"] = ahtDatPin;
    json["aht_clk_pin"] = ahtClkPin;
    json["aht_period"] = ahtUpdatePer;
    
    json["use_buzzer"] = ((useBuzzer) ? 1 : 0);
    json["buzzer_pin"] = buzzerPin;
    json["buzzer_dur"] = buzzerDur_dflt;

    json["use_button_a"] = ((useButtonA) ? 1 : 0);
    json["button_a_pin"] = buttonAPin;
    json["use_button_b"] = ((useButtonB) ? 1 : 0);
    json["button_b_pin"] = buttonBPin;
    json["use_button_c"] = ((useButtonC) ? 1 : 0);
    json["button_c_pin"] = buttonCPin;

    json["auto_on_off"] = ((autoOnOff) ? 1 : 0);
    json["auto_off_hr"] = autoOffHr;
    json["auto_off_min"] = autoOffMin;
    json["auto_off_bright"] = autoOffBrightness;
    json["auto_on_hr"] = autoOnHr;
    json["auto_on_min"] = autoOnMin;
    json["auto_on_bright"] = autoOnBrightness;

    json["time_source"] = timeSource;
    json["hour_format"] = hourFormat_dflt;
    json["am_pm_led"] = ((amPmLED_dflt) ? 1 : 0);
    json["date_format"] = dateFormat_dflt;
    json["ntp_server"] = ntpServer;
    json["time_zone"] = timeZone;
    json["auto_sync"] = ((autoSync) ? 1 : 0);
    json["auto_sync_int"] = autoSyncInterval;

    json["temp_symbol"] = tempSymbol_dflt;
    json["temp_display"] = tempDisplay_dflt;
    json["temp_ext_source"] = tempExtSource;
    json["temp_int_source"] = tempIntSource;
    json["temp_correct"] = tempCorrect_dflt;
    json["owm_key"] = owmKey;
    json["owm_lat"] = owmLat;
    json["owm_long"] = owmLong;
    json["owm_period"] = owmUpdatePer;

    json["count_min"] = countdownMin_dflt;
    json["count_sec"] = countdownSec_dflt;
    json["count_buzzer"] = (countBuzzer_dflt ? 1 : 0);

    json["score_left"] = scoreLeft_dflt;
    json["score_right"] = scoreRight_dflt;
    json["score_dir_down"] = (scoreDirDown_dflt ? 1 : 0);

    json["text_one"] = textOne_dflt;
    json["text_two"] = textTwo_dflt;
    json["text_row_interval"] = textRowInterval_dflt;
    json["text_effect"] = textEffect_dflt;
    json["text_speed"] = textSpeed_dflt;

    //Convert colors from CRGB to HEX
    json["clock_color"] = crgbToHex(clockColor_dflt);
    json["pm_dot_color"] = crgbToHex(pmDotColor_dflt);
    json["date_mo_color"] = crgbToHex(dateMoColor_dflt);
    json["date_day_color"] = crgbToHex(dateDayColor_dflt);
    json["temp_int_color"] = crgbToHex(tempIntColor_dflt);
    json["temp_ext_color"] = crgbToHex(tempExtColor_dflt);
    json["count_color"] = crgbToHex(countColor_dflt);
    json["count_paused_color"] = crgbToHex(countPausedColor_dflt);
    json["count_finalmin_color"] = crgbToHex(countFinalMinColor_dflt);
    json["score_left_color"] = crgbToHex(scoreLeftColor_dflt);
    json["score_right_color"] = crgbToHex(scoreRightColor_dflt);
    json["text_one_color"] = crgbToHex(textOneColor_dflt);
    json["text_two_color"] = crgbToHex(textTwoColor_dflt);

    if ((mqttAddr_1 == 0) && (mqttAddr_2 == 0) && (mqttAddr_3 == 0) && (mqttAddr_4 == 0)) {
      mqttEnabled = false;
    } 
    json["mqtt_enabled"] = ((mqttEnabled) ? 1 : 0);
    if (mqttEnabled) {
      json["mqtt_addr_1"] = mqttAddr_1;
      json["mqtt_addr_2"] = mqttAddr_2;
      json["mqtt_addr_3"] = mqttAddr_3;
      json["mqtt_addr_4"] = mqttAddr_4;
    } else {
      json["mqtt_addr_1"] = 0;
      json["mqtt_addr_2"] = 0;
      json["mqtt_addr_3"] = 0;
      json["mqtt_addr_4"] = 0;
    }
    json["mqtt_port"] = mqttPort;
    json["mqtt_auto_refresh"] =((mqttAutoRefresh) ? 1 : 0);
    json["mqtt_tele_period"] = mqttTelePeriod;
    json["mqtt_user"] = mqttUser;
    json["mqtt_pw"] = mqttPW;
    json["mqtt_topic_sub"] = mqttTopicSub;
    json["mqtt_topic_pub"] = mqttTopicPub;
    json["mqtt_time_topic"] = mqttTimeTopic;
    json["mqtt_live_time"] = ((mqttLiveTime) ? 1 : 0);
    json["api_live_time"] = ((apiLiveTime) ? 1 : 0);

    File configFile = LittleFS.open("/config.json", "w");
    if (!configFile) {
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("failed to open config file for writing");
      #endif
      configFile.close();
      LittleFS.end();
      return;
    } else {
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        serializeJson(json, Serial);
      #endif
      serializeJson(json, configFile);
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("Settings saved.");
      #endif
      configFile.close();

      if (restart_ESP) {
        //If enabled, turn off onboard LED as reboot indicator
        if (useOnboardLED) {
          digitalWrite(onboardLEDPin, LOW);
          delay(500);
        }
        ESP.restart();
      }
    }
    LittleFS.end();
  } else {
    //could not mount filesystem
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
      Serial.println("failed to mount FS");
    #endif
  }
}

// --------------------
//  Get Current Config (primarily for ConfigDump)
// --------------------
String getCurrentConfig() {
  //This function just reads and returns the raw contents of the config file.
  //No app vars are changed.  Used for web app config file dump page (instead of global string).
  String fileContents = "";
  if (LittleFS.begin(false)) {  //do not format on failure
    if (LittleFS.exists("/config.json")) {
      File configFile = LittleFS.open("/config.json", "r");
      if (configFile) {
        size_t size = configFile.size();
        // Allocate a buffer to store contents of the file.
        std::unique_ptr<char[]> buf(new char[size]);
        configFile.readBytes(buf.get(), size);
        configFile.close();
        JsonDocument json;
        auto deserializeError = deserializeJson(json, buf.get());
        if (!deserializeError) {        
          if (json.containsKey("mqtt_pw")) {
            json["mqtt_pw"] = "*********";
          }
          serializeJsonPretty(json, fileContents);
        } else {
          fileContents = "ERROR RETURNED: Could not deserialize config file (does not appear to be JSON).";
        }
      } else {
        fileContents = "ERROR RETURNED: 'config.json' could not be opened - See Troubleshooting.";
      }
    } else {
      fileContents = "ERROR RETURNED: 'config.json' file does not exist.  Be sure you have saved the config file at least one time.";
    }
    LittleFS.end();
  } else {
    //LittleFS.begin failed
    fileContents = "ERROR RETURNED: Failed to mount LittleFS - See Troubleshooting.";
  }
  return fileContents;
}
// ----------------------------
// Read Reminders Config File
// ----------------------------
void loadReminderConfig() {
  //Initialize safe defaults in memory first
  for (int i = 0; i < 10; i++) {
    reminders[i].enabled = false;
    reminders[i].forceWake = false;
    strlcpy(reminders[i].name, "", sizeof(reminders[i].name));
    strlcpy(reminders[i].textOne, "", sizeof(reminders[i].textOne));
    strlcpy(reminders[i].textTwo, "", sizeof(reminders[i].textTwo));
    strlcpy(reminders[i].colorOne, "#FF0000", sizeof(reminders[i].colorOne));
    strlcpy(reminders[i].colorTwo, "#FF0000", sizeof(reminders[i].colorTwo));
    
    reminders[i].repeatType = REPEAT_ONCE;
    reminders[i].repeatDays = 0;
    reminders[i].weekOfMonth = 0;
    reminders[i].intervalDays = 0;
    
    reminders[i].startYear = 0;
    reminders[i].startMonth = 1;
    reminders[i].startDay = 1;
    
    reminders[i].startHour = 0;
    reminders[i].startMinute = 0;
    reminders[i].endHour = 0;
    reminders[i].endMinute = 0;
    
    reminders[i].buzzDurationSec = 0;
    reminders[i].buzzIntervalSec = 0;
    reminders[i].lastDismissed = 0;
  }
  // Load from LittleFS if available
  if (LittleFS.begin(false)) {
    if (LittleFS.exists("/reminders.json")) {
      File file = LittleFS.open("/reminders.json", "r");
      if (file) {
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, file);
        if (!error) {
          JsonArray arr = doc.as<JsonArray>();
          int i = 0;
          for (JsonObject obj : arr) {
            if (i >= 10) break; // Prevent overflow if file has more than 10
            
            reminders[i].enabled = obj["enabled"] | false;
            reminders[i].forceWake = obj["force_wake"] | false;
            strlcpy(reminders[i].name, obj["name"] | "", sizeof(reminders[i].name));
            strlcpy(reminders[i].textOne, obj["text_one"] | "", sizeof(reminders[i].textOne));
            strlcpy(reminders[i].textTwo, obj["text_two"] | "", sizeof(reminders[i].textTwo));
            strlcpy(reminders[i].colorOne, obj["color_one"] | "#FF0000", sizeof(reminders[i].colorOne));
            strlcpy(reminders[i].colorTwo, obj["color_two"] | "#FF0000", sizeof(reminders[i].colorTwo));
            
            reminders[i].repeatType = static_cast<RepeatType>(obj["repeat_type"] | 0);
            reminders[i].repeatDays = obj["repeat_days"] | 0;
            reminders[i].weekOfMonth = obj["week_of_month"] | 0;
            reminders[i].intervalDays = obj["interval_days"] | 0;
            
            reminders[i].startYear = obj["start_year"] | 0;
            reminders[i].startMonth = obj["start_month"] | 1;
            reminders[i].startDay = obj["start_day"] | 1;
            
            reminders[i].startHour = obj["start_hour"] | 0;
            reminders[i].startMinute = obj["start_minute"] | 0;
            reminders[i].endHour = obj["end_hour"] | 0;
            reminders[i].endMinute = obj["end_minute"] | 0;
            
            reminders[i].buzzDurationSec = obj["buzz_duration"] | 0;
            reminders[i].buzzIntervalSec = obj["buzz_interval"] | 0;
            reminders[i].lastDismissed = obj["last_dismissed"] | 0;
            i++;
          }
        }
        file.close();
      }
    }
    LittleFS.end();
  }
}

// -----------------------------
// Write Reminders Config File
// -----------------------------
bool saveReminderConfig() {
  if (!LittleFS.begin(false)) return false;
  
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  
  for (int i = 0; i < 10; i++) {
    JsonObject obj = arr.add<JsonObject>();
    
    obj["enabled"] = reminders[i].enabled;
    obj["force_wake"] = reminders[i].forceWake;
    obj["name"] = reminders[i].name;
    obj["text_one"] = reminders[i].textOne;
    obj["text_two"] = reminders[i].textTwo;
    obj["color_one"] = reminders[i].colorOne;
    obj["color_two"] = reminders[i].colorTwo;
    
    obj["repeat_type"] = static_cast<uint8_t>(reminders[i].repeatType);
    obj["repeat_days"] = reminders[i].repeatDays;
    obj["week_of_month"] = reminders[i].weekOfMonth;
    obj["interval_days"] = reminders[i].intervalDays;
    
    obj["start_year"] = reminders[i].startYear;
    obj["start_month"] = reminders[i].startMonth;
    obj["start_day"] = reminders[i].startDay;
    
    obj["start_hour"] = reminders[i].startHour;
    obj["start_minute"] = reminders[i].startMinute;
    obj["end_hour"] = reminders[i].endHour;
    obj["end_minute"] = reminders[i].endMinute;
    
    obj["buzz_duration"] = reminders[i].buzzDurationSec;
    obj["buzz_interval"] = reminders[i].buzzIntervalSec;
    obj["last_dismissed"] = reminders[i].lastDismissed;
  }

  File file = LittleFS.open("/reminders.json", "w");
  if (!file) {
    LittleFS.end();
    return false;
  }
  
  if (serializeJson(doc, file) == 0) {
    file.close();
    LittleFS.end();
    return false;
  }
  
  file.close();
  LittleFS.end();
  return true;
}
// -----------------------------
//  Get current Reminder Config
//------------------------------
String getReminderConfig() {
  //This function just reads and returns the raw contents of the config file.
  //No app vars are changed.  Used for web app config file dump page (instead of global string).
  String fileContents = "";
  if (LittleFS.begin(false)) {
    if (LittleFS.exists("/reminders.json")) {
      File file = LittleFS.open("/reminders.json", "r");
      if (file) {
        size_t size = file.size();
        std::unique_ptr<char[]> buf(new char[size]);
        file.readBytes(buf.get(), size);
        file.close();
        
        JsonDocument rawDoc;
        auto deserializeError = deserializeJson(rawDoc, buf.get());
        
        if (!deserializeError) {
          // Create a new document for the pretty output
          JsonDocument prettyDoc;
          
          char sysTimeStr[30];
          snprintf(sysTimeStr, sizeof(sysTimeStr), "%04d-%02d-%02d %02d:%02d:%02d", 
                   rtc.getYear(), rtc.getMonth() + 1, rtc.getDay(), 
                   rtc.getHour(true), rtc.getMinute(), rtc.getSecond());
          prettyDoc["system_time"] = sysTimeStr;
          
          JsonArray data = prettyDoc.createNestedArray("stored_reminders");
          JsonArray rawArray = rawDoc.as<JsonArray>();
          
          // Helper to decode the bitmask into readable days
          auto decodeDays = [](uint8_t mask) -> String {
            if (mask == 0) return "None";
            if (mask == 126) return "Weekdays";
            if (mask == 129) return "Weekends";
            if (mask == 255) return "Every Day";
            String days = "";
            if (mask & (1 << 0)) days += "Sun, ";
            if (mask & (1 << 1)) days += "Mon, ";
            if (mask & (1 << 2)) days += "Tue, ";
            if (mask & (1 << 3)) days += "Wed, ";
            if (mask & (1 << 4)) days += "Thu, ";
            if (mask & (1 << 5)) days += "Fri, ";
            if (mask & (1 << 6)) days += "Sat, ";
            if (days.length() > 0) days = days.substring(0, days.length() - 2);
            return days;
          };

          int index = 1;
          for (JsonObject rawObj : rawArray) {
            JsonObject rmd = data.createNestedObject();
            rmd["index"] = index++;
            
            // Check if slot is basically empty (no name saved)
            String rName = rawObj["name"] | "";
            if (rName == "") {
              rmd["status"] = "Empty Slot";
              continue; // Skip appending the rest of the details
            }

            rmd["enabled"] = rawObj["enabled"] | false ? "Yes" : "No";
            rmd["force_wake"] = rawObj["force_wake"] | false ? "Yes" : "No";
            rmd["name"] = rName;
            rmd["text_one"] = rawObj["text_one"].as<String>();
            rmd["color_one"] = rawObj["color_one"].as<String>();
            
            if (rawObj["text_two"].as<String>() != "") {
              rmd["text_two"] = rawObj["text_two"].as<String>();
              rmd["color_two"] = rawObj["color_two"].as<String>();
            }

            char timeBuf[12];
            snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", rawObj["start_hour"].as<int>(), rawObj["start_minute"].as<int>());
            rmd["start_time"] = String(timeBuf);
            snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", rawObj["end_hour"].as<int>(), rawObj["end_minute"].as<int>());
            rmd["end_time"] = String(timeBuf);

            if (rawObj["buzz_duration"].as<int>() > 0) {
              rmd["buzzer_duration_sec"] = rawObj["buzz_duration"];
              rmd["buzzer_interval_sec"] = rawObj["buzz_interval"];
            } else {
              rmd["audio"] = "Disabled";
            }

            if (rawObj["last_dismissed"].as<uint32_t>() > 0) {
              rmd["last_dismissed_epoch"] = rawObj["last_dismissed"];
            }

            // Parse Repeat Logic dynamically based on what is in the file
            JsonObject repObj = rmd.createNestedObject("schedule_rules");
            uint8_t rType = rawObj["repeat_type"] | 0;
            char dateBuf[16];
            
            switch (rType) {
              case 0: // REPEAT_ONCE
                repObj["type"] = "One-Time Event";
                snprintf(dateBuf, sizeof(dateBuf), "%04d-%02d-%02d", rawObj["start_year"].as<int>(), rawObj["start_month"].as<int>(), rawObj["start_day"].as<int>());
                repObj["target_date"] = String(dateBuf);
                break;
              case 1: // REPEAT_WEEKLY_MASK
                repObj["type"] = "Weekly";
                repObj["days"] = decodeDays(rawObj["repeat_days"] | 0);
                break;
              case 2: // REPEAT_MONTHLY_DAY
                repObj["type"] = "Monthly (Specific Date)";
                if (rawObj["start_day"].as<int>() == 99) repObj["day_of_month"] = "Last Day of Month";
                else repObj["day_of_month"] = rawObj["start_day"];
                break;
              case 3: // REPEAT_MONTHLY_NTH_WEEKDAY
                repObj["type"] = "Monthly (Nth Weekday)";
                repObj["week_occurrence"] = (rawObj["week_of_month"].as<int>() == 99) ? "Last" : String(rawObj["week_of_month"].as<int>());
                repObj["target_day"] = decodeDays(rawObj["repeat_days"] | 0);
                break;
              case 4: // REPEAT_ANNUAL
                repObj["type"] = "Annual Event";
                snprintf(dateBuf, sizeof(dateBuf), "%02d-%02d (MM-DD)", rawObj["start_month"].as<int>(), rawObj["start_day"].as<int>());
                repObj["anniversary_date"] = String(dateBuf);
                break;
              case 5: // REPEAT_INTERVAL
                repObj["type"] = "Set Day Interval";
                repObj["interval_days"] = rawObj["interval_days"];
                snprintf(dateBuf, sizeof(dateBuf), "%04d-%02d-%02d", rawObj["start_year"].as<int>(), rawObj["start_month"].as<int>(), rawObj["start_day"].as<int>());
                repObj["anchor_date"] = String(dateBuf);
                break;
              default:
                repObj["type"] = "Unknown/Error";
                break;
            }
          }
          serializeJsonPretty(prettyDoc, fileContents);
        } else {
          // CRITICAL TROUBLESHOOTING FEATURE: 
          // If the file is corrupted, output the raw string so the user can see exactly where the JSON broke.
          fileContents = "ERROR RETURNED: Could not deserialize reminders.json (File corrupted?).\n\n--- RAW FILE CONTENTS ---\n";
          fileContents += String(buf.get());
        }
      } else {
        fileContents = "ERROR RETURNED: 'reminders.json' could not be opened - See Troubleshooting.";
      }
    } else {
      fileContents = "'reminders.json' file does not exist. This will be the case if reminders have never been initialized.";
    }
    LittleFS.end();  
  } else {
    fileContents = "ERROR RETURNED: Failed to mount LittleFS - See Troubleshooting.";
  }
  return fileContents;
}
//----------------------------
// Read Discovery Config File
//----------------------------
void loadDiscoveryConfig() {
  if (LittleFS.begin(false)) {
    if (LittleFS.exists("/discovery.json")) {
      File file = LittleFS.open("/discovery.json", "r");
      JsonDocument doc;
      DeserializationError error = deserializeJson(doc, file);
      if (!error) {
        currentDiscovery.exists = true;
        currentDiscovery.deviceName = doc["devname"].as<String>();
        currentDiscovery.controls = doc["controls"];
        currentDiscovery.sensors = doc["sensors"];
        currentDiscovery.config = doc["config"];
        currentDiscovery.diagnostics = doc["diag"];
        prevDiscVersion = doc["sw"] | "";
      }
      file.close();
      LittleFS.end();
    } else {
      // Defaults if file doesn't exist
      String devName = deviceName;  // Use global variable
      //Replace any hyphens with spaces (hyphens not allowed in Discovery device name)
      devName.replace("-", " ");
      currentDiscovery.exists = false;
      currentDiscovery.deviceName = devName; 
      currentDiscovery.controls = true;
      currentDiscovery.sensors = true;
      currentDiscovery.config = true;
      currentDiscovery.diagnostics = true;
      LittleFS.end();
    }
  }
}

//-----------------------------
// Write Discovery Config File
//-----------------------------
bool saveDiscoveryConfig() {
  if (!LittleFS.begin(false)) return false;
  JsonDocument doc;
  doc["devname"] = currentDiscovery.deviceName;
  doc["controls"] = currentDiscovery.controls;
  doc["sensors"] = currentDiscovery.sensors;
  doc["config"] = currentDiscovery.config;
  doc["diag"] = currentDiscovery.diagnostics;
  doc["sw"] = VERSION;
  prevDiscVersion = VERSION;

  File file = LittleFS.open("/discovery.json", "w");
  if (!file) return false;
  if (serializeJson(doc, file) == 0) {
    file.close();
    LittleFS.end();
    return false;
  }
  currentDiscovery.exists = true;
  file.close();
  LittleFS.end();
  return true;
}
//------------------------------
// Delete Discovery Config File
//------------------------------
void deleteDiscoveryConfig() {
  if (LittleFS.begin(false)) {
    if (LittleFS.exists("/discovery.json")) {
      LittleFS.remove("/discovery.json");
    }
    LittleFS.end();
  }  
  currentDiscovery.exists = false;
}
//----------------------------------
// Get Current Discovery Config File
//----------------------------------
String getDiscoveryConfig() {
  //This function just reads and returns the raw contents of the config file.
  //No app vars are changed.  Used for web app config file dump page (instead of global string).
  String fileContents = "";
  if (LittleFS.begin(false)) {  //do not format on failure
    if (LittleFS.exists("/discovery.json")) {
      File configFile = LittleFS.open("/discovery.json", "r");
      if (configFile) {
        size_t size = configFile.size();
        std::unique_ptr<char[]> buf(new char[size]);
        configFile.readBytes(buf.get(), size);
        configFile.close();  
        JsonDocument json;
        auto deserializeError = deserializeJson(json, buf.get());
        if (!deserializeError) {        
          serializeJsonPretty(json, fileContents);
        } else {
          fileContents = "ERROR RETURNED: Could not deserialize discovery file (does not appear to be JSON).";
        }
      } else {
        fileContents = "ERROR RETURNED: 'discovery.json' could not be opened - See Troubleshooting.";
      }
    } else {
      fileContents = "'discovery.json' file does not exist.  This will be the case if Discovery is not enabled.";
    }
    LittleFS.end();  
  } else {
    //LittleFS.begin failed
    fileContents = "ERROR RETURNED: Failed to mount LittleFS - See Troubleshooting.";
  }
  return fileContents;
}

// =============================
//  WIFI AND ONBOARDING HOTSPOT
// =============================
void setupSoftAP() {
  //for onboarding
  String apName = APPNAME;
  apName.replace(" ", "_");
  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.println(F("Starting access point for onboarding..."));
  #endif
  // Synchronously flush active states to prevent configuration noise
  WiFi.mode(WIFI_OFF);
  delay(100);

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(apName + "_AP");
  IPAddress Ip(192, 168, 4, 1);
  IPAddress NMask(255, 255, 255, 0);
  WiFi.softAPConfig(Ip, Ip, NMask);
  dnsServer.start(DNS_PORT, "*", Ip);
  delay(100);
  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.print(F("Hotspot active. SSID: "));
    Serial.println(apName + "_AP");
    Serial.print(F("AP IP Address: "));
    Serial.println(WiFi.softAPIP());
  #endif
  server.begin();
}

bool setupWiFi() {
  byte count = 0;
  //attempt connection
  //if successful, return true else false
  delay(200);
  WiFi.setSleep(false);
  WiFi.hostname(wifiHostName);
  WiFi.begin();
  while (WiFi.status() != WL_CONNECTED) {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.print(".");
    #endif
    // Stop if cannot connect
    if (count >= 30) {
      // Could not connect to local WiFi
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
            Serial.println();
            Serial.println("Could not connect to WiFi.");
      #endif
      return false;
    }
    if (showBootLEDs) {
      LEDs[count] = CRGB::Blue;
      FastLED.show();
    }
    delay(500);
    yield();
    count++;
  }
  //Successfully connected
  wifiSSID = WiFi.SSID();
  baseIPAddress = WiFi.localIP().toString();
  strMacAddr = WiFi.macAddress();
  //Create unique client ID for MQTT(in case it is enabled along with another system)
  String cleanMac = strMacAddr;
  cleanMac.replace(":", "");
  if (mqttClient.indexOf("_") == -1) {
    mqttClient = mqttClient + "_" + cleanMac;
  }
  // Start the mDNS responder using variable name
  if (MDNS.begin(wifiHostName.c_str())) {
    // Add HTTP service so discovery apps can see it
    MDNS.addService("http", "tcp", 80);
    
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
      Serial.print(F("mDNS responder active: http://"));
      Serial.print(wifiHostName);
      Serial.println(F(".local"));
    #endif
  }
  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.println("Connected to wifi... yay!");
    Serial.print("MAC Address: ");
    Serial.println(strMacAddr);
    Serial.print("IP Address: ");
    Serial.println(baseIPAddress);
    Serial.println("Starting main setup...");
  #endif    
  server.begin();
  allLEDsOff();
  return true;
}

void runOnboardingProcesses() {
// Delayed Radio Action: Runs on the first loop tick after webpage delivery to protect buffers
  if (triggerWiFiBegin) {
    triggerWiFiBegin = false;
    WiFi.begin(wifiSSID.c_str(), wifiPW.c_str());
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
      Serial.println(F("Web template dispatched safely. Hardware radio dialing out..."));
    #endif
    return; 
  }

  // Monitor ongoing network connections
  if (onboardConnecting) {
    if (WiFi.status() == WL_CONNECTED) {
      onboardConnecting = false;
      wifiConnected = true;
      onboardSuccessMilli = millis();
      
      baseIPAddress = WiFi.localIP().toString();
      strMacAddr = WiFi.macAddress();
      
      // Fire up mDNS now that credentials are valid and local services are up
      if (MDNS.begin(wifiHostName.c_str())) {
        MDNS.addService("http", "tcp", 80);
        #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
          Serial.print(F("mDNS broadcast established at: http://"));
          Serial.print(wifiHostName);
          Serial.println(F(".local"));
        #endif
      }
    } 
    // Allow up to 60000ms (60 seconds) to allow slower routers to allocate DHCP leases
    else if (millis() - onboardStartMilli > 60000) { 
      onboardConnecting = false;
      wifiConnected = false;
      
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println(F("Onboarding connection handshake timed out. Resetting radio core interface..."));
      #endif

      setupSoftAP(); 
    }
  }
  // Coordinate deferred reboot cycle safely after success
  if (wifiConnected && !onboardConnecting) {
    if ((onboardRebootReady && (millis() - onboardRebootMilli > 5000)) || 
        (millis() - onboardSuccessMilli > 15000)) {
        #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
          Serial.println(F("Committing configuration file and resetting system core..."));
        #endif
        writeConfigFile(true); 
    }
  }
}
//===============================
// MQTT Setup and Functions
//===============================
bool setup_mqtt() {
  byte mcount = 0;
  espClient.setTimeout(500);
  IPAddress myserver = IPAddress(mqttAddr_1, mqttAddr_2, mqttAddr_3, mqttAddr_4);
  String statusTopic = "stat/" + mqttTopicPub + "/status";
  client.setServer(myserver, mqttPort);
  client.setBufferSize(1024); 
  client.setCallback(callback);
  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.print("Connecting to MQTT broker.");
  #endif

  while (!client.connected( )) {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
      Serial.print(".");
    #endif
    if (showBootLEDs) {
      LEDs[mcount] = CRGB::Magenta;
      FastLED.show();
    }
    client.connect(mqttClient.c_str(), mqttUser.c_str(), mqttPW.c_str(), statusTopic.c_str(), 1, true, "offline");

    if (mcount >= 10) {
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println();
        Serial.println("Could not connect to MQTT broker. MQTT disabled.");
      #endif
      // Could not connect to MQTT broker
      return false;
    }
    delay(250);
    yield();
    mcount++;
  }
  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.println();
    Serial.println("Successfully connected to MQTT broker.");
  #endif
  //Publish LWT, current IP and MAC addresses
  String curVer = VERSION;
  client.publish((statusTopic).c_str(), "online", true);  //LWT
  client.publish(("stat/" + mqttTopicPub + "/ssid").c_str(), wifiSSID.c_str(), true);
  client.publish(("stat/" + mqttTopicPub + "/ipaddr").c_str(), baseIPAddress.c_str(), true);
  client.publish(("stat/" + mqttTopicPub + "/macaddr").c_str(), strMacAddr.c_str(), true);
  client.publish(("stat/" + mqttTopicPub + "/version").c_str(), curVer.c_str(), true);
  client.subscribe(("cmnd/" + mqttTopicSub + "/#").c_str());
  if (timeSource == 1 && mqttTimeTopic.length() > 0) {
    client.subscribe(mqttTimeTopic.c_str());
  }
  mqttConnected = true;
  allLEDsOff();

  //Load and sync discovery - needed for version changes
  loadDiscoveryConfig();
  if (currentDiscovery.exists) {
    publishVersionUpdate();
  }

  return true;
}

void reconnect() {
  //Attempt to reconnect to MQTT broker. 
  if (!client.connected()) {
    String statusTopic = "stat/" + mqttTopicPub + "/status";
    // Attempt one connection
    if (client.connect(mqttClient.c_str(), mqttUser.c_str(), mqttPW.c_str(), statusTopic.c_str(), 1, true, "offline")) {
      client.publish((statusTopic).c_str(), "online", true);  //LWT
      client.subscribe(("cmnd/" + mqttTopicSub + "/#").c_str());
      //if (timeSource == 1 && mqttTimeTopic.length() > 0) {
      if (timeSource == 1 && mqttTimeTopic.length() > 0 && (mqttLiveTime || !externalTimeSynced)) {
        client.subscribe(mqttTimeTopic.c_str());
      }
      mqttConnected = true;
    } else {
      // Set the flag and let the main loop continue.
      mqttConnected = false;
    }
  }
}

bool reconnect_soft() {
  //Attempt quick MQTT reconnect.  If fails, return false instead of forcing ESP Reboot.
  //This should be used instead of full "reconnect" function to just check or re-establish 
  //a connection to a good, known broker.
  if (!client.connected()) {
    unsigned long now = millis();
    String statusTopic = "stat/" + mqttTopicPub + "/status";
    // Only try to connect every 5 seconds to avoid blocking the loop
    if (now - lastMqttRetryAttempt > MQTT_RETRY_DELAY) {
      lastMqttRetryAttempt = now;
      // Try to connect once
      if (client.connect(mqttClient.c_str(), mqttUser.c_str(), mqttPW.c_str(), statusTopic.c_str(), 1, true, "offline")) {
        client.publish((statusTopic).c_str(), "online", true);  //LWT
        client.subscribe(("cmnd/" + mqttTopicSub + "/#").c_str());
      if (timeSource == 1 && mqttTimeTopic.length() > 0 && (mqttLiveTime || !externalTimeSynced)) {
        client.subscribe(mqttTimeTopic.c_str());
      }
        mqttConnected = true;
        return true;
      } else {
        // Failed this attempt, but we return false so the loop() continues
        mqttConnected = false;
        return false;
      }
    }
    return false; // Not time to retry yet
  }
  mqttConnected = true;
  return true;  
}

bool mqttIsConnected() {
  bool retVal = false;
  if (client.connected()) {
    retVal = true;
  } else {
    //attempt a soft reconnect
    retVal = reconnect_soft();
  }
  return retVal;
}

void handleMQTTUpdates() {
  if (!mqttEnabled || !mqttIsConnected()) return;
  
  client.loop(); // Crucial for incoming commands and keep-alive
  
  unsigned long currentMillis = millis();
  // Teleperiod Timer (Only run if teleperiod > 0 and a sync isn't already active)
  if (mqttTelePeriod > 0 && !initialSyncRequired) {
    if (currentMillis - mqttLastUpdate >= (mqttTelePeriod * 60000UL)) {  //convert from minutes to milliseconds
      mqttLastUpdate = currentMillis;
      syncStep = 0;
      initialSyncRequired = true;
    }
  }
    
  if (initialSyncRequired) {
    if (currentMillis - lastSyncStepTime >= INIT_SYNC_INTERVAL) {
      lastSyncStepTime = currentMillis;
      publishMqttState(syncStep);
      syncStep++;
      if (syncStep > 25) initialSyncRequired = false;
    }
  } else if (mqttUpdateMask != 0) {
    for (int i = 0; i <= 25; i++) {
      if (mqttUpdateMask & (1ULL << i)) {
        publishMqttState(i);
        mqttUpdateMask &= ~(1ULL << i); 
        break; 
      }
    }
  }
}

void publishMqttState(byte bitFlag) {
String baseTopic = "stat/" + mqttTopicPub + "/";
  // Use retained messages (true)
  switch(bitFlag) {
    case BIT_POWER:         // 0
      client.publish((baseTopic + "power").c_str(), powerOn ? "ON" : "OFF", true);
      break;
    case BIT_MODE:          // 1
      client.publish((baseTopic + "mode").c_str(), String(clockMode).c_str(), true);
      break;
    case BIT_BRIGHTNESS:    // 2
      client.publish((baseTopic + "brightness").c_str(), String(brightness).c_str(), true);
      break;
    case BIT_SYSOVERRIDE:   // 3
      client.publish((baseTopic + "sys_override").c_str(), sysOverride ? "ON" : "OFF", true);
      break;
    case BIT_BUZZER_CFG:    // 4
      client.publish((baseTopic + "buzzer_enabled").c_str(), countBuzzer ? "ON" : "OFF", true);
      client.publish((baseTopic + "buzzer_duration").c_str(), String(buzzerDur).c_str(), true);
      break;
    case BIT_TIMER: {       // 5
      // Convert current timer starting value to raw seconds for easier API/HA integration
      unsigned long totalSeconds = (countdownMin * 60) + countdownSec;
      client.publish((baseTopic + "timer_sec").c_str(), String(totalSeconds).c_str(), true);
      break;
    }
    case BIT_SCORES:        // 6
      client.publish((baseTopic + "score_left").c_str(), String(scoreLeft).c_str(), true);
      client.publish((baseTopic + "score_right").c_str(), String(scoreRight).c_str(), true);
      break;
    case BIT_TEXT:          // 7
      //Publish a single space for an empty string so topic is not removed from the broker
      client.publish((baseTopic + "text_one").c_str(), (textOne.length() > 0) ? textOne.c_str() : " ", true);
      client.publish((baseTopic + "text_two").c_str(), (textTwo.length() > 0) ? textTwo.c_str() : " ", true);
      client.publish((baseTopic + "text_effect").c_str(), String(textEffect).c_str(), true);
      break;
    case BIT_BUTTONS:       // 8
      // Publish initial OFF states with retention to clear any stuck 'ON' states in the broker from before the reboot
      // Do not retain topics for button presses
      client.publish((baseTopic + "button_a").c_str(), "OFF", false);
      client.publish((baseTopic + "button_b").c_str(), "OFF", false);
      client.publish((baseTopic + "button_c").c_str(), "OFF", false);
      break;
    case BIT_TEMPS:         // 9
      client.publish((baseTopic + "temp_int").c_str(), String(intTemperature).c_str(), true);
      client.publish((baseTopic + "temp_ext").c_str(), String(extTemperature).c_str(), true);
      break;
    case BIT_COLOR_CLOCK:   // 10
      client.publish((baseTopic + "color_clock").c_str(), crgbToHex(clockColor).c_str(), true);
      client.publish((baseTopic + "color_pmdot").c_str(), crgbToHex(pmDotColor).c_str(), true);
      break;
    case BIT_COLOR_DATE:    // 11
      client.publish((baseTopic + "color_datemo").c_str(), crgbToHex(dateMoColor).c_str(), true);
      client.publish((baseTopic + "color_dateday").c_str(), crgbToHex(dateDayColor).c_str(), true);
      break;
    case BIT_COLOR_TEMP:    // 12
      client.publish((baseTopic + "color_tempint").c_str(), crgbToHex(tempIntColor).c_str(), true);
      client.publish((baseTopic + "color_tempext").c_str(), crgbToHex(tempExtColor).c_str(), true);
      break;
    case BIT_COLOR_COUNT:   // 13
      client.publish((baseTopic + "color_count").c_str(), crgbToHex(countColor).c_str(), true);
      client.publish((baseTopic + "color_countpaused").c_str(), crgbToHex(countPausedColor).c_str(), true);
      client.publish((baseTopic + "color_countfinal").c_str(), crgbToHex(countFinalMinColor).c_str(), true);
      break;
    case BIT_COLOR_SCORE:   // 14
      client.publish((baseTopic + "color_scoreleft").c_str(), crgbToHex(scoreLeftColor).c_str(), true);
      client.publish((baseTopic + "color_scoreright").c_str(), crgbToHex(scoreRightColor).c_str(), true);
      break;
    case BIT_COLOR_TEXT:    // 15
      client.publish((baseTopic + "color_textone").c_str(), crgbToHex(textOneColor).c_str(), true);
      client.publish((baseTopic + "color_texttwo").c_str(), crgbToHex(textTwoColor).c_str(), true);
      break;
    case BIT_DATE_FMT:      // 16
      client.publish((baseTopic + "date_format").c_str(), (dateFormat == 0) ? "MMDD" : "DDMM", true);
      break;
    case BIT_AMPM_LED:      // 17
      client.publish((baseTopic + "ampm_led").c_str(), amPmLED ? "ON" : "OFF", true);
      break;
    case BIT_HOUR_FMT:      // 18
      client.publish((baseTopic + "hour_format").c_str(), (hourFormat == 12) ? "12" : "24", true);
      break;
    case BIT_TEMP_SYM:      // 19
      client.publish((baseTopic + "temp_units").c_str(), (tempSymbol == 12) ? "C" : "F", true);
      break;
    case BIT_TEMP_DISP:     // 20
      {
        String dispStr = "DUAL";
        if (tempDisplay == 1) dispStr = "OUT";
        else if (tempDisplay == 2) dispStr = "IN";
        client.publish((baseTopic + "temp_display").c_str(), dispStr.c_str(), true);
      }
      break;
    case BIT_TIMER_RUN:     // 21
      client.publish((baseTopic + "timer_running").c_str(), timerRunning ? "ON" : "OFF", true);
      break;
    case BIT_TEXT_ROW_INT:  // 22
      client.publish((baseTopic + "text_row_interval").c_str(), String(textRowInterval).c_str(), true);
      break;
    case BIT_TEXT_SPEED:    // 23
      client.publish((baseTopic + "text_speed").c_str(), String(textSpeed).c_str(), true);
      break;
    case BIT_REMINDER_STATE: { // 24
      client.publish((baseTopic + "rem_active").c_str(), hasActiveReminder ? "ON" : "OFF", true);
      String rName = "Idle";
      if (hasActiveReminder) {
        if (adHocAlertActive) {
          rName = "External Alert";
        } else if (activeReminderIndex >= 0) {
          rName = String(reminders[activeReminderIndex].name);
        }
      }
      client.publish((baseTopic + "rem_name").c_str(), rName.c_str(), true);
      break;
    }
    case BIT_OVER_LIGHT: { // 25
      JsonDocument doc;
      doc["state"] = overLightState ? "ON" : "OFF";
      doc["brightness"] = overLightBright;
      doc["color_mode"] = "rgb";
      JsonObject col = doc["color"].to<JsonObject>();
      col["r"] = overLightColor.r;
      col["g"] = overLightColor.g;
      col["b"] = overLightColor.b;
      String out;
      serializeJson(doc, out);
      client.publish((baseTopic + "light").c_str(), out.c_str(), true);
      break;
    }
  }
}

void publishLastBoot() {
  if (!mqttEnabled || !mqttConnected) return;
  char bootTimeStr[24];
  snprintf(bootTimeStr, sizeof(bootTimeStr), "%04d-%02d-%02d %02d:%02d:%02d",
           rtc.getYear(), rtc.getMonth() + 1, rtc.getDay(),
           rtc.getHour(true), rtc.getMinute(), rtc.getSecond());
  client.publish(("stat/" + mqttTopicPub + "/last_boot").c_str(), bootTimeStr, true);
}

void publishVersionUpdate() {

  if (!mqttConnected || !currentDiscovery.exists) return;
  if (prevDiscVersion == String(VERSION)) return;  //Skip update if version is the same

  String cleanMac = strMacAddr;
  cleanMac.replace(":", "");
  String discoveryName = currentDiscovery.deviceName.length() > 0 ? currentDiscovery.deviceName : deviceName;
  //Build clean lowercase device slug for default_entity_id from entered Device Name (prepended to entity IDs)
  String devSlug = "";
  bool lastWasUnderscore = false;
  for (unsigned int i = 0; i < discoveryName.length(); i++) {
    char c = tolower(discoveryName.charAt(i));
    if (isalnum(c)) {
      devSlug += c;
      lastWasUnderscore = false;
    } else if (c == ' ' || c == '_') {
      if (!lastWasUnderscore && devSlug.length() > 0) {
        devSlug += '_';
        lastWasUnderscore = true;
      }
    }
  }
  if (devSlug.endsWith("_")) devSlug.remove(devSlug.length() - 1);
  if (devSlug.length() == 0) devSlug = "miniclock";

  // Pick ONE guaranteed (non-hardware-dependent) entity from whichever group is enabled
  String comp = "";
  String sfx = "";
  String name = "";
  String cat = "";
  String icon = "";

  if (currentDiscovery.diagnostics) {
    comp = "sensor"; sfx = "ipaddr"; name = "IP Address"; cat = "diagnostic"; icon = "mdi:ip-network";
  } else if (currentDiscovery.controls) {
    comp = "switch"; sfx = "sys_override"; name = "System Override"; cat = ""; icon = "mdi:television-ambient-light";
  } else if (currentDiscovery.sensors) {
    comp = "binary_sensor"; sfx = "rem_active"; name = "Reminder Active"; cat = ""; icon = "mdi:bell-ring-outline";
  } else if (currentDiscovery.config) {
    comp = "switch"; sfx = "timer_running"; name = "Timer Start"; cat = "config"; icon = "mdi:timer-play-outline";
  } else {
    return;
  }

  String uniqueId = String(uidPrefix) + "_" + sfx + "_" + cleanMac;
  String discoveryTopic = "homeassistant/" + comp + "/" + uniqueId + "/config";

  JsonDocument doc;
  doc["uniq_id"] = uniqueId;
  doc["name"] = name;
  doc["has_entity_name"] = true;
  if (cat.length() > 0) doc["ent_cat"] = cat;
  doc["icon"] = icon;
  doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
  doc["default_entity_id"] = comp + "." + devSlug + "_" + sfx;
  if (comp == "switch") {
    doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/" + sfx;
    doc["pl_on"] = "ON";
    doc["pl_off"] = "OFF";
  } else if (comp == "binary_sensor") {
    doc["pl_on"] = "ON";
    doc["pl_off"] = "OFF";
  }

  doc["avty_t"] = "stat/" + mqttTopicPub + "/status";
  doc["pl_avail"] = "online";
  doc["pl_not_avail"] = "offline";

  JsonObject dev = doc["dev"].to<JsonObject>();
  dev["ids"][0] = cleanMac;
  dev["name"] = discoveryName;
  dev["mdl"] = APPNAME;
  dev["mf"] = "ResinChem Tech";
  dev["cu"] = "http://" + baseIPAddress;
  dev["sw"] = VERSION;

  JsonObject origin = doc["origin"].to<JsonObject>();
  origin["name"] = APPNAME;
  origin["url"] = "https://github.com/Resinchem/Mini-Clock-32";

  String buffer;
  serializeJson(doc, buffer);
  if (client.publish(discoveryTopic.c_str(), buffer.c_str(), true)) {
    saveDiscoveryConfig();
  }
}

// --------------------------------
//  MQTT and API Callback/Handlers
// --------------------------------
void callback(char* topic, byte* payload, unsigned int length) {
  if (isBooting) return;
  if (!mqttIsConnected()) return;
  char buf[length + 1];
  memcpy(buf, payload, length);
  buf[length] = '\0';
  String val = String(buf);

  if (timeSource == 1 && mqttTimeTopic.length() > 0 && strcmp(topic, mqttTimeTopic.c_str()) == 0) {
    if (mqttLiveTime || !externalTimeSynced) {
      if (parseExternalTime(val)) {
        if (!externalTimeSynced) {
          publishLastBoot();
        }
        externalTimeSynced = true;
        // If set to "Boot Sync Only", unsubscribe after first successful sync
        if (!mqttLiveTime) {
          client.unsubscribe(mqttTimeTopic.c_str());
        }
      }
    }
    return;
  }

  //Strip off last topic part (e.g. "power" from cmnd/topicsub/power)
  char* subTopic = strrchr(topic, '/');
  if (subTopic == NULL) return;
  subTopic++;

  // Check if the payload is a unified JSON object (from Home Assistant Light Card)
  if (strcmp(subTopic, "light") == 0 && val.startsWith("{")) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, val);
    if (!error) {
      isMqttJsonProcessing = true;
      if (doc["state"].is<const char*>()) {
        String st = doc["state"].as<String>();
        if (st.equalsIgnoreCase("ON")) {
          handleSystemOverride(true);
          overLightState = true;
          if (doc["brightness"].is<int>()) {
            overLightBright = constrain(doc["brightness"].as<int>(), 0, 255);
          }
          if (doc["color"].is<JsonObject>()) {
            byte r = constrain(doc["color"]["r"] | overLightColor.r, 0, 255);
            byte g = constrain(doc["color"]["g"] | overLightColor.g, 0, 255);
            byte b = constrain(doc["color"]["b"] | overLightColor.b, 0, 255);
            overLightColor = CRGB(r, g, b);
          }
          FastLED.setBrightness(overLightBright);
          fill_solid(LEDs, numLEDs, overLightColor);
          FastLED.show();
        } else if (st.equalsIgnoreCase("OFF")) {
          // Blank the display, but DO NOT exit sysOverride
          overLightState = false;
          allLEDsOff();
          FastLED.setBrightness(brightness);
        }
        mqttUpdateMask |= (1ULL << BIT_OVER_LIGHT);
      }
      isMqttJsonProcessing = false;
    }
    return;
  }
  // -----------------------------
  //  General Controller Commands
  // -----------------------------
  //Reboot Controller.  
  if (strcmp(subTopic, "restart") == 0) {
    ESP.restart();
    return;  
  }   
 
  //Force a state refresh (publish) of all MQTT topics
  if ((strcmp(subTopic, "refresh") == 0) || (strcmp(subTopic, "refreshall") == 0)) {
    //payload ignored. Any payload can be passed
    initialSyncRequired = true;
    syncStep = 0;
    return;
  }
  //Save current settings as new boot defaults and reboot
  if (strcmp(subTopic, "saveconfig") == 0) {
    delay(500); 
    writeConfigFile(true); // This saves and triggers ESP.restart()
    return;
  } 
  //enter Arduino OTA
  if (strcmp(subTopic, "otaupdate") == 0) {
    handleOTAUpdateMqtt();
    return;
  }
  //Pass all other commands to common handler
  processCommand(String(subTopic), val);
}

void handleAPI() {
  bool processResult = false;
  bool pendingTimerStart = false;
  bool pendingTimerStop = false;

  if (server.args() > 0) {
    //Single param commands (cannot be combined)
    //Commands that return values
    if (server.argName(0) == "ipaddress") { server.send(200, "text/plain", baseIPAddress); return; }
    if (server.argName(0) == "macaddress") { server.send(200, "text/plain", strMacAddr); return; }
    //Commands that just return OK or Error
    if (server.argName(0) == "ping") { server.send(200, "text/plain", "Ping OK"); return; }
    if (server.argName(0) == "refresh") { 
      initialSyncRequired = true;
      syncStep = 0;
      server.send(200, "text/plain", "OK - All MQTT topics will refresh in the next few seconds."); 
      return; 
    }
    if ((server.argName(0) == "restart") || (server.argName(0) == "reboot")) {
      server.send(200, "text/plain", "OK - System rebooting.");
      delay(500); 
      ESP.restart();
      return;
    }
    if (server.argName(0) == "saveconfig") {
      server.send(200, "text/plain", "Settings saved. System will now reboot.");
      delay(500); 
      writeConfigFile(true); // This saves and triggers ESP.restart()
      return;
    }
    if (server.argName(0) == "otaupdate") {
      server.send(200, "text/plain", "System now in OTA mode for approximately 20 seconds.  Start your code upload now!");
      delay(500);
      //Start OTA Window
      ota_flag = true;
      ota_time = ota_time_window;
      ota_time_elapsed = 0; 
      return;   
    }
  }
  for (int i = 0; i < server.args(); i++) {
    String key = server.argName(i);
    String val = server.arg(i);
    if ((key == "timer_running") || (key == "timer_on")) {
      //Defer timer start/stop until other keys processed (API multi-command only)
      if (parseBoolValue(val)) {
        pendingTimerStart = true;
      } else {
        pendingTimerStop = true;
      }
      processResult = true; // Mark as recognized
    } else if (processCommand(key, val)) {
      processResult = true;
    }
  }  
  if (pendingTimerStop) {
    processCommand("timer_running", "0");
  }
  if (pendingTimerStart) {
    processCommand("timer_running", "1");
  }
  if (processResult) {
    server.send(200, "text/plain", "OK");
  } else {
    server.send(404, "text/plain", "Unknown or Invalid API Command");
  }
}

bool processCommand(String key, String val) {
  //Shared by MQTT and API
  bool recognized = true;
  bool newOverride = sysOverride;
  key.trim(); 
  val.trim();
  //These commands will disable the system override if enabled
  if ((key == "sys_override") || (key == "override")) {
    bool newOverride = parseBoolValue(val);
    handleSystemOverride(newOverride);
  //The following will disable the system override if enabled  
  } else if (key == "power") {
    handleSystemOverride(false);
    powerOn = parseBoolValue(val);    //newState;
    if (!powerOn) allLEDsOff();
    mqttUpdateMask |= (1ULL << BIT_POWER);
  } else if ((key == "mode") || (key == "clock_mode")) {
    byte newMode = 0;
    if ((val.length() == 1) && (isDigit(val.charAt(0)))) {
      newMode = constrain(val.toInt(), 0, 7);
    } else {
      newMode = getModeFromName(val);
    }
    handleSystemOverride(false);
    clockMode = newMode;  //constrain(val.toInt(), 0, 7);
    mqttUpdateMask |= (1ULL << BIT_MODE); 
  } else if ((key == "timer_running") || (key == "timer_run") || (key == "timer_on")) {
    bool startUp = parseBoolValue(val);
    if (startUp) {
      handleSystemOverride(false);
      if (clockMode != 3) {
        clockMode = 3;
        mqttUpdateMask |= (1ULL << BIT_MODE);
      }
      if (!timerRunning) {
        endCountDownMillis = millis() + remCountdownMillis;
        timerRunning = true;
        mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
      } 
    } else {
      if (timerRunning) {
        remCountdownMillis = endCountDownMillis - millis();
        timerRunning = false;  
        mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
      }
    }
  } else if ((key == "timer_reset") || (key == "timer_clear")) {
    bool validKey = parseBoolValue(val);
    if (validKey) {
      handleSystemOverride(false);
      if (clockMode != 3) {
        clockMode = 3;
        mqttUpdateMask |= (1ULL << BIT_MODE);
      }
      if (timerRunning) {
        timerRunning = false;   //stop any active countdowns
        mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
      }
      if (key == "timer_clear") {
        countdownMin = 0;
        countdownSec = 0;
      }
      initCountdownMillis = (countdownMin * 60000UL) + (countdownSec * 1000UL);
      countdownMilliSeconds = initCountdownMillis;
      remCountdownMillis = initCountdownMillis;
      mqttUpdateMask |= (1ULL << BIT_TIMER);
    } else {
      recognized = false;
    }
  // The remaining commands will exceute without overriding the sysOverride - they are staged and become active when sysOverride is disabled
  } else if (key == "rem_dismiss") {
    if (parseBoolValue(val) && hasActiveReminder) {
      dismissCurrentReminder(); 
    }
  } else if (key == "rem_mute") {
    if (parseBoolValue(val) && hasActiveReminder) {
      currentReminderMuted = true;
      digitalWrite(buzzerPin, LOW);
    }
  } else if ((key == "rem_manual") || (key == "alert")) {
    int commaIndex = 0;
    int lastIndex = 0;
    int fieldCount = 0;
    String fields[6]; 
    
    // Split payload by commas
    while ((commaIndex = val.indexOf(',', lastIndex)) != -1 && fieldCount < 6) {
      fields[fieldCount++] = val.substring(lastIndex, commaIndex);
      lastIndex = commaIndex + 1;
    }
    if (fieldCount < 6 && lastIndex < val.length()) {
      fields[fieldCount++] = val.substring(lastIndex);
    }

    if (fieldCount > 0) {
      fields[0].trim();
      if (fields[0].length() > 0) {
        adHocTextOne = fields[0].substring(0, 4);
        
        // Text 2
        if (fieldCount > 1) { fields[1].trim(); adHocTextTwo = fields[1].substring(0, 4); } 
        else { adHocTextTwo = ""; }
        
        // Color 1 (Fallback to default clock colors if empty)
        if (fieldCount > 2) { 
          fields[2].trim(); 
          if (fields[2].length() > 0) adHocColorOne = stringToCRGB(fields[2]); else adHocColorOne = textOneColor; 
        } else { adHocColorOne = textOneColor; }
        
        // Color 2
        if (fieldCount > 3) { 
          fields[3].trim(); 
          if (fields[3].length() > 0) adHocColorTwo = stringToCRGB(fields[3]); else adHocColorTwo = textTwoColor; 
        } else { adHocColorTwo = textTwoColor; }
        
        // Buzz Duration
        if (fieldCount > 4) { 
          fields[4].trim(); 
          if (fields[4].length() > 0) adHocBuzzDur = constrain(fields[4].toInt(), 0, 5); else adHocBuzzDur = 0; 
        } else { adHocBuzzDur = 0; }
        // Buzz Interval
        if (fieldCount > 5) { 
          fields[5].trim(); 
          if (fields[5].length() > 0) adHocBuzzInt = constrain(fields[5].toInt(), 0, 3600); else adHocBuzzInt = 0;
        } else { adHocBuzzInt = 0; }
        if (adHocBuzzDur > 0 && adHocBuzzInt > 0 && adHocBuzzInt < adHocBuzzDur) {
          adHocBuzzInt = adHocBuzzDur;
        }
        adHocAlertActive = true;
        currentReminderMuted = false; // Unmute if this is a fresh alert
        checkActiveReminders(); // Force instant state evaluation
      }
    }
  } else if ((key == "over_wipe") || (key == "over_clear") || (key == "over_fill")) {
    handleSystemOverride(true);
    CRGB wipeColor = CRGB::Black;
    if (val.length() > 0) wipeColor = stringToCRGB(val);
    fill_solid(LEDs, numLEDs, wipeColor);
    FastLED.show();

  } else if (key == "over_led_on") {
    handleSystemOverride(true);
    int commaIndex = val.indexOf(',');
    if (commaIndex != -1) {
      int ledNum = val.substring(0, commaIndex).toInt();
      CRGB ledColor = stringToCRGB(val.substring(commaIndex + 1));
      if (ledNum >= 0 && ledNum < numLEDs) {
        LEDs[ledNum] = ledColor;
        FastLED.show();
      }
    }

  } else if (key == "over_led_off") {
    handleSystemOverride(true);
    int ledNum = val.toInt();
    if (ledNum >= 0 && ledNum < numLEDs) {
      LEDs[ledNum] = CRGB::Black;
      FastLED.show();
    }

  } else if (key == "over_char") {
    handleSystemOverride(true);
    int firstComma = val.indexOf(',');
    int secondComma = val.indexOf(',', firstComma + 1);
    if (firstComma != -1 && secondComma != -1) {
      String charStr = val.substring(0, firstComma);
      charStr.trim();
      byte segment = constrain(val.substring(firstComma + 1, secondComma).toInt(), 0, 3);
      CRGB color = stringToCRGB(val.substring(secondComma + 1));
      if (charStr.length() > 0) {
        byte letterNum = getLetterIndex(charStr.charAt(0));
        displayLetter(letterNum, segment, color);
        FastLED.show();
      }
    }

  } else if (key == "over_map") {
    handleSystemOverride(true);
    int firstComma = val.indexOf(',');
    int secondComma = val.indexOf(',', firstComma + 1);
    if (firstComma != -1 && secondComma != -1) {
      String bitMap = val.substring(0, firstComma);
      bitMap.trim();
      byte segment = constrain(val.substring(firstComma + 1, secondComma).toInt(), 0, 3);
      CRGB color = stringToCRGB(val.substring(secondComma + 1));
      for (int i = 0; i < 15 && i < bitMap.length(); i++) {
        // Only flip pixels explicitly defined in the map, ignore bad chars
        if (bitMap.charAt(i) == '1') {
          LEDs[letterPixelPos[segment][i] - 1] = color;
        } else if (bitMap.charAt(i) == '0') {
          LEDs[letterPixelPos[segment][i] - 1] = CRGB::Black;
        }
      }
      FastLED.show();
    }

  } else if (key == "over_text") {
    handleSystemOverride(true);
    int commaIndex = 0, lastIndex = 0, fieldCount = 0;
    String fields[2]; 
    while ((commaIndex = val.indexOf(',', lastIndex)) != -1 && fieldCount < 2) {
      fields[fieldCount++] = val.substring(lastIndex, commaIndex);
      lastIndex = commaIndex + 1;
    }
    if (fieldCount < 2 && lastIndex < val.length()) {
      fields[fieldCount++] = val.substring(lastIndex);
    }
    
    if (fieldCount > 0) {
      fields[0].trim();
      CRGB tColor = textOneColor; // Fallback to default
      if (fieldCount > 1) { 
        fields[1].trim(); 
        if (fields[1].length() > 0) tColor = stringToCRGB(fields[1]); 
      }
      allLEDsOff(); 
      updateText(fields[0].substring(0, 4), tColor);
      FastLED.show();
    }
  } else if (key == "brightness") {
    brightness = constrain(val.toInt(), 0, 255);
    FastLED.setBrightness(brightness);
    if (powerOn || sysOverride) FastLED.show();
    mqttUpdateMask |= (1ULL << BIT_BRIGHTNESS);  } else if ((key == "buzzer_enabled") || (key == "buzzer")) {
    //enable/disable buzzer at end of countdown mode - not for manual control
    countBuzzer = parseBoolValue(val);
    mqttUpdateMask |= (1ULL << BIT_BUZZER_CFG);
  } else if ((key == "buzzer_duration") || (key == "buzzer_dur") || (key == "buzzer_len")) {
    buzzerDur = constrain(val.toInt(), 0, 5);
    mqttUpdateMask |= (1ULL << BIT_BUZZER_CFG);
  } else if (key == "beep") {
    if ((useBuzzer) && (powerOn || sysOverride)) {
      // Use provided value if present, otherwise default to system buzzer duration
      int durSec = (val.length() > 0) ? val.toInt() : buzzerDur;
      int len = constrain((durSec * 1000), 0, 5000);
      if (len > 0) {
        digitalWrite(buzzerPin, HIGH);
        delay(len);
        digitalWrite(buzzerPin, LOW);
      }    
    }
  } else if (key == "date_format") {
    if ((val.equalsIgnoreCase("mmdd")) || (val == "0")) {
      dateFormat = 0;
      mqttUpdateMask |= (1ULL << BIT_DATE_FMT);
    } else if ((val.equalsIgnoreCase("ddmm")) || (val == "1")) {
      dateFormat = 1;
      mqttUpdateMask |= (1ULL << BIT_DATE_FMT);
    } else {
      recognized = false;
    }
  } else if ((key == "hour_format") || (key == "time_format")) {
    if (val == "12") {
      hourFormat = 12;
      mqttUpdateMask |= (1ULL << BIT_HOUR_FMT);
    } else if (val == "24") {
      hourFormat = 24;
      mqttUpdateMask |= (1ULL << BIT_HOUR_FMT);
    } else {
      recognized = false;
    }
  } else if ((key == "ampm_led") || (key == "ampm")) {
    amPmLED = parseBoolValue(val);
    mqttUpdateMask |= (1ULL << BIT_AMPM_LED);
  } else if (key == "temp_units") {
    if ((val.equalsIgnoreCase("c")) || (val == "12")) {
      if (tempSymbol != 12) {
        convertTemperatures();
        tempSymbol = 12;
        mqttUpdateMask |= (1ULL << BIT_TEMPS);
        mqttUpdateMask |= (1ULL << BIT_TEMP_SYM);
      }
    } else if ((val.equalsIgnoreCase("f")) ||(val == "13")) {
      if (tempSymbol != 13) {
        convertTemperatures();
        tempSymbol = 13;
        mqttUpdateMask |= (1ULL << BIT_TEMPS);
        mqttUpdateMask |= (1ULL << BIT_TEMP_SYM);
      }
    } else {
      recognized = false;
    }
  } else if (key == "temp_display") {
    if ((val.equalsIgnoreCase("dual")) || (val == "0")) {
      tempDisplay = 0;
      mqttUpdateMask |= (1ULL << BIT_TEMP_DISP);
    } else if ((val.equalsIgnoreCase("out")) || (val == "1")) {
      tempDisplay = 1;
      mqttUpdateMask |= (1ULL << BIT_TEMP_DISP);
    } else if ((val.equalsIgnoreCase("in")) || (val == "2")) {
      tempDisplay = 2;
      mqttUpdateMask |= (1ULL << BIT_TEMP_DISP);
    } else {
      recognized = false;
    }
  } else if ((key == "timer_sec") || (key == "timer_set")) {
    //Accept total seconds as integer or mm:ss format
    int colonPos = val.indexOf(':');
    if (colonPos != -1) {
      countdownMin = constrain(val.substring(0, colonPos).toInt(), 0, 99);
      countdownSec = constrain(val.substring(colonPos + 1).toInt(), 0, 59);
    } else {
      // No colon: Parse raw total seconds
      int totalSecs = constrain(val.toInt(), 0, 5999);
      countdownMin = totalSecs / 60;
      countdownSec = totalSecs % 60;
    }
    //Keep internal tracking synchronized
    unsigned long newInit = ((countdownMin * 60) + countdownSec) * 1000UL;
    if (!timerRunning) {
      countdownMilliSeconds = newInit;
      remCountdownMillis = newInit;
    }
    mqttUpdateMask |= (1ULL << BIT_TIMER);
  } else if (key == "score_left") {
    scoreLeft = constrain(val.toInt(), 0, 99);
    mqttUpdateMask |= (1ULL << BIT_SCORES);
  } else if (key == "score_right") {
    scoreRight = constrain(val.toInt(), 0, 99);
    mqttUpdateMask |= (1ULL << BIT_SCORES);
  } else if ((key == "score_reset") || (key == "score_clear")) {
    int colonPos = val.indexOf(':');
    if (colonPos != -1) {
      scoreLeft = constrain(val.substring(0, colonPos).toInt(), 0, 99);
      scoreRight = constrain(val.substring(colonPos + 1).toInt(), 0, 99); 
      mqttUpdateMask |= (1ULL << BIT_SCORES); 
    } else if (parseBoolValue(val)) {  
      if (scoreDirDown) {
        scoreLeft = scoreLeft_dflt;
        scoreRight = scoreRight_dflt;
      } else {
        scoreLeft = 0;
        scoreRight = 0;
      }
      mqttUpdateMask |= (1ULL << BIT_SCORES);
    } else {
      recognized = false;
    }
  } else if ((key == "text_one") || (key == "text1") || (key == "line1")) {
    textOne = val.substring(0, 4);   //Only 4 chars permitted
    mqttUpdateMask |= (1ULL << BIT_TEXT);
  } else if ((key == "text_two") || (key == "text2") || (key == "line2")) {
    textTwo = val.substring(0, 4);   //Only 4 chars permitted
    textRowCount = ((textTwo.length() > 0) ? 2 : 1);
    mqttUpdateMask |= (1ULL << BIT_TEXT);
  } else if (key.substring(0, 12) == "text_row_int") {
    textRowInterval = constrain(val.toInt(), 1, 10);
    textRowPeriod = (textRowInterval * 1000);
    mqttUpdateMask |= (1ULL << BIT_TEXT_ROW_INT);
  } else if ((key == "text_effect") || (key == "effect")) {
    int effectIndex = -1;
    //Check for an effect name first
    for (int i = 0; i < 8; i++) {
      if (val.equalsIgnoreCase(effects[i].effectName)) {
        effectIndex = effects[i].indexNum;
        break;
      }
    }
    //If matching name not found, check for valid effect number instead
    if (effectIndex == -1) {
      if (val.toInt() != 0 || val == "0") {
        int parsedNum = val.toInt();
        if (parsedNum >= 0 && parsedNum <= 7) {
          effectIndex = parsedNum;
        }
      }
    }
    //Apply if valid effect match found
    if (effectIndex != -1) {
      textEffect = effectIndex;
      mqttUpdateMask |= (1ULL << BIT_TEXT); 
    } else {
      recognized = false;
    }    
  } else if ((key == "text_speed") || (key == "effect_speed")) {
    textSpeed = constrain(val.toInt(), 1, 10);
    textEffectPeriod = int(2750 - (textSpeed * 250));
    mqttUpdateMask |= (1ULL << BIT_TEXT_SPEED);
  } else if ((key == "temp_int") ||(key == "temp_in")) {
    if ((tempIntSource == 1) || (tempIntSource == 2)) {
      intTemperature = constrain(val.toInt(), -99, 999);
      mqttUpdateMask |= (1ULL << BIT_TEMPS);
    } else {
      recognized = false;
    }
  } else if ((key == "temp_ext") ||(key == "temp_out")) {
    if ((tempExtSource == 1) || (tempExtSource == 2)) {
      extTemperature = constrain(val.toInt(), -99, 999);
      mqttUpdateMask |= (1ULL << BIT_TEMPS);
    } else {
      recognized = false;
    }
  } else if (key.startsWith("color_")) {
    //Strip the "color_" prefix to get the specific target (e.g., "datemo")
    String target = key.substring(6); 
    //Parse the hex value into a CRGB object exactly once
    CRGB newColor = hexToCRGB(val); 
    //Route to the correct variable and bitmask
    if (target == "clock")                { clockColor = newColor;         mqttUpdateMask |= (1ULL << BIT_COLOR_CLOCK); }
    else if (target == "pmdot")           { pmDotColor = newColor;         mqttUpdateMask |= (1ULL << BIT_COLOR_CLOCK); }
    else if (target == "datemo")          { dateMoColor = newColor;        mqttUpdateMask |= (1ULL << BIT_COLOR_DATE); }
    else if (target == "dateday")         { dateDayColor = newColor;       mqttUpdateMask |= (1ULL << BIT_COLOR_DATE); }
    else if (target == "tempint")         { tempIntColor = newColor;       mqttUpdateMask |= (1ULL << BIT_COLOR_TEMP); }
    else if (target == "tempext")         { tempExtColor = newColor;       mqttUpdateMask |= (1ULL << BIT_COLOR_TEMP); }
    else if (target == "countpaused")     { countPausedColor = newColor;   mqttUpdateMask |= (1ULL << BIT_COLOR_COUNT); }
    else if (target == "count")           { countColor = newColor;         mqttUpdateMask |= (1ULL << BIT_COLOR_COUNT); }
    else if (target == "countfinalmin")   { countFinalMinColor = newColor; mqttUpdateMask |= (1ULL << BIT_COLOR_COUNT); }
    else if (target == "scoreleft")       { scoreLeftColor = newColor;     mqttUpdateMask |= (1ULL << BIT_COLOR_SCORE); }
    else if (target == "scoreright")      { scoreRightColor = newColor;    mqttUpdateMask |= (1ULL << BIT_COLOR_SCORE); }
    else if (target == "textone")         { textOneColor = newColor;       mqttUpdateMask |= (1ULL << BIT_COLOR_TEXT); }
    else if (target == "texttwo")         { textTwoColor = newColor;       mqttUpdateMask |= (1ULL << BIT_COLOR_TEXT); }
    else { 
      recognized = false; // Key started with "color_" but the suffix was invalid
    }
  } else if ((key == "time") || (key == "set_time")) {
    //if (timeSource == 2 && (apiLiveTime || !externalTimeSynced)) {
    if (timeSource == 2) {
      if (parseExternalTime(val)) {
        externalTimeSynced = true;
      } else {
        recognized = false;
      }
    } else {
      recognized = false;
    }

  } else {
    recognized = false;
  }
  return recognized;
}

void handleSystemOverride(bool enable) {
  // Only process transition hooks if the state actually changes
  if (enable != sysOverride) {
    static unsigned long overrideStartMillis = 0;
    sysOverride = enable;
    if (sysOverride) {
      // Clock just entered override. Clear the display and record the start time.
      allLEDsOff();
      overrideStartMillis = millis();
    } else {
      // Clock just woke up. 
      oldMode = 99;
      if (overLightState) {
        overLightState = false;
        mqttUpdateMask |= (1ULL << BIT_OVER_LIGHT);
      }   
      FastLED.setBrightness(brightness);     
      // Calculate how many seconds the clock was bypassed
      unsigned long elapsedSecs = (millis() - overrideStartMillis) / 1000;
      // Fast-forward the OWM timer safely without wrapping below 0
      if (elapsedSecs >= tempExtUpdateCount) {
        tempExtUpdateCount = 0;
      } else {
        tempExtUpdateCount -= elapsedSecs;
      }
      // The local AHT20 sensor is free to poll, so refresh it immediately
      tempIntUpdateCount = 0;    
    }
    mqttUpdateMask |= (1ULL << BIT_SYSOVERRIDE);
  } else if (sysOverride && overLightState) {
    overLightState = false;
    FastLED.setBrightness(brightness);
    mqttUpdateMask |= (1ULL << BIT_OVER_LIGHT);
  }
}

void handleOTAUpdateMqtt() {
  //enters OTA mode without web page
  //Start OTA Window
  ota_flag = true;
  ota_time = ota_time_window;
  ota_time_elapsed = 0;
}

bool parseBoolValue(String val) {
  if (val.equalsIgnoreCase("on") || val.equalsIgnoreCase("true") || val == "1") return true;
  return false; // Defaults to false for off/0/false or any garbage text
}

byte getModeFromName(String val) {
  if ((val.equalsIgnoreCase("clock")) || (val.equalsIgnoreCase("time"))) return 0;
  if (val.equalsIgnoreCase("date")) return 1;
  if ((val.equalsIgnoreCase("temp"))  || (val.equalsIgnoreCase("temperature"))) return 2;
  if ((val.equalsIgnoreCase("count")) || (val.equalsIgnoreCase("countdown")) || (val.equalsIgnoreCase("timer"))) return 3;
  if ((val.equalsIgnoreCase("score")) || (val.equalsIgnoreCase("scoreboard"))) return 4;
  if (val.equalsIgnoreCase("text")) return 5;
  if ((val.equalsIgnoreCase("dualdate")) || (val.equalsIgnoreCase("time and date"))) return 6;
  if ((val.equalsIgnoreCase("dualtemp")) || (val.equalsIgnoreCase("time and temp"))) return 7;  return 0;
}
// ==============================
//   Time Functions
// ==============================
void manualTimeSet(int sec, int min, int hr, int day, int mon, int yr) {
  rtc.setTime(sec, min, hr, day, mon, yr);
}

bool syncTime() {
  byte count = 0;
  byte maxCount = 10;   //10 attempts * 500 ms = 5 second max wait time
  bool gotTime = false;
  time(&now);            //read current time
  localtime_r(&now, &timeinfo);

  while ((timeinfo.tm_year < 120) && (count < maxCount)) {
    delay(500);
    time(&now);
    localtime_r(&now, &timeinfo);
    count++;
  }
  // Wait for the year to be > 1970 (tm_year is years since 1900, so > 125 means > 2025)
  if (timeinfo.tm_year >= 125) {
    gotTime = true;
  }

  if (gotTime) {
    rtc.setTimeStruct(timeinfo);
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("Values from RTC:");
        Serial.print("Full Date/Time: ");
        Serial.println(rtc.getDateTime());
        Serial.print("Month: ");
        Serial.println(rtc.getMonth()+1);
        Serial.print("Day of Month: ");
        Serial.println(rtc.getDay());
        Serial.print("Year: ");
        Serial.println(rtc.getYear());
        Serial.print("Hour: ");
        Serial.println(rtc.getHour(true));
        Serial.print("Minute: ");
        Serial.println(rtc.getMinute());
        Serial.print("Second: ");
        Serial.println(rtc.getSecond());
        Serial.print("DST Offset: ");
        Serial.println(daylightOffsetHours);
    #endif
    return true;
  } else {
    #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("Failed to obtain time");
    #endif
    return false;
  }
}

bool parseExternalTime(String val) {
  val.trim();
  // Minimum length for "YYYY-MM-DD HH:MM" is 16 chars ("YYYY-MM-DD HH:MM:SS" is 19)
  if (val.length() < 16) return false;
  if (val.charAt(4) != '-' || val.charAt(7) != '-' || val.charAt(13) != ':') return false;

  int yr  = val.substring(0, 4).toInt();
  int mon = val.substring(5, 7).toInt();
  int day = val.substring(8, 10).toInt();
  int hr  = val.substring(11, 13).toInt();
  int min = val.substring(14, 16).toInt();
  int sec = (val.length() >= 19 && val.charAt(16) == ':') ? val.substring(17, 19).toInt() : 0;

  if (yr < 2025 || yr > 2099 || mon < 1 || mon > 12 || day < 1 || day > 31 || hr < 0 || hr > 23 || min < 0 || min > 59 || sec < 0 || sec > 59) {
    return false;
  }

  manualTimeSet(sec, min, hr, day, mon, yr);
  curMonth = mon;
  curDay = day;
  return true;
}
//===============================
// Web pages and handlers
//===============================
// ---------------------------
//  Setup web handlers
// ---------------------------
void setupWebHandlers() {
  server.on("/", HTTP_GET, handleRoot);
  //Onboarding
  server.on("/onboard", handleOnboard);
  server.on("/onboard-status", HTTP_GET, handleOnboardStatus);
  //Main Page
  server.on("/mainjson", webMainPageJson);
  server.on("/mainapply", handleMainPage);
  server.on("/mainsave", handleMainSave);
  server.on("/maincmd", handleMainCommand);
  //Hardware Settings
  server.on("/system", webSystemPage);
  server.on("/systemjson", webSystemPageJson);
  server.on("/systemapply", handleSystem);
  //Time & Temp Settings
  server.on("/timetemp", webTimeTempPage);
  server.on("/timetempjson", webTimeTempPageJson);
  server.on("/timetempapply", handleTimeTemp);
  server.on("/settime", handleTimeSet);
  server.on("/testtemp", handleTempTest);
  //Display Settings
  server.on("/display", webDisplayPage);
  server.on("/displayjson", webDisplayPageJson);
  server.on("/displayapply", handleDisplay);
  //Reminder Settings
  server.on("/reminders", webReminderPage);
  server.on("/reminderjson", webReminderPageJson);
  server.on("/reminderapply", handleReminders);
  //Integrations (MQTT and Discovery)
  server.on("/integrations", webIntegratePage);
  server.on("/integratejson", webIntegratePageJson);
  server.on("/integrateapply", handleIntegrations);
  server.on("/savediscovery", handleDiscoverySave);
  //Controller Functions
  server.on("/restart", webRestartPage);
  //Firmare update handling
  server.on("/firmwareupdate", webFirmwareUpdate);
  server.on("/update", HTTP_POST, []() {
    handleWebUpdateEnd();
  }, []() {
    handleWebUpdate();
  });  
  server.on("/api", handleAPI);
  
  //Web config dumps
  server.on("/otaupdate", handleOTAUpdate); //OTAUpdate via Arduino IDE
  server.on("/configdump", webConfigDump);
  server.on("/info", handleInfoDump);
  
  //API Raw JSON dumps
  server.on("/configjson", configDumpJson);
  server.on("/infojson", infoDumpJson);
  //server.on("/reminderjson", reminderDumpJson);
  server.on("/remdumpjson", reminderDumpJson);
  server.on("/discoveryjson", discoveryDumpJson);
  //Special Handlers for Android/Window auto-portal launch
  server.on("/generate_204", handleRoot);        // Android Probe
  server.on("/gen_204", handleRoot);             // Android Probe
  server.on("/connecttest.txt", handleRoot);     // Windows Probe
  server.on("/redirect", handleRoot);            // Microsoft Probe  

  server.onNotFound(handleNotFound);
  server.begin();
}
// ------------------------------
//  Root - Calls Onboard or Main
// ------------------------------
void handleRoot() {
  String page;
  if (onboarding) {
    //Onboarding page
    page.reserve(strlen(onboard) + 300);
    page = onboard;
    page.replace("*VAR_APP_NAME*", APPNAME);
    page.replace("*VAR_CURRENT_VER*", VERSION);
    page.replace("*SSID*", wifiSSID);
    page.replace("*WIFIPW*", wifiPW);
    page.replace("*DEVICENAME*", deviceName);
    server.send(200, "text/html", page);
  } else {
    //Main Page
    page.reserve(strlen(mainpage) + 2000);
    page = mainpage;
    page.replace("*VAR_APP_NAME*", APPNAME);
    page.replace("*VAR_CURRENT_VER*", VERSION);
    page.replace("*DEVICENAME*", deviceName);
    page.replace("*SSID*", wifiSSID);
    page.replace("*MACADDR*", strMacAddr);
    page.replace("*IPADDR*", baseIPAddress);
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/html", "");  //sends headers
    server.sendContent(page);
    server.sendContent(html_footer);
    server.sendContent("");  
  }
}
// --------------
//   Onboarding
// --------------
void handleOnboard() {
  wifiSSID = server.arg("ssid");
  wifiPW = server.arg("wifipw");           
  deviceName = server.arg("devicename");

  #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
    Serial.print("SSID: "); Serial.println(wifiSSID);
    Serial.println("Buffering onboarding layout payload...");
  #endif

  // Setup non-blocking execution markers
  onboardConnecting = true;
  triggerWiFiBegin = true; // Signals loop to fire up radio on next cycle pass
  onboardStartMilli = millis();
  wifiConnected = false;
  onboardRebootReady = false;
  onboardSuccessMilli = 0;

  // Substitute tags inside dynamic card template
  String page = onboardpost;
  page.replace("VAR_APP_NAME", APPNAME);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*DEVICE_NAME*", deviceName);
  page.replace("*SSID*", wifiSSID);

  server.send(200, "text/html", page);
}
void handleOnboardStatus() {
  String json = "{";
  
  if (WiFi.status() == WL_CONNECTED) {
    json += "\"status\":\"success\",";
    json += "\"ssid\":\"" + wifiSSID + "\",";
    json += "\"ip\":\"" + WiFi.localIP().toString() + "\"";
    
    // Track when client browser successfully flags connection success profile
    if (!onboardRebootReady) {
      onboardRebootReady = true;
      onboardRebootMilli = millis();
    }
  } 
  else if (!onboardConnecting && !wifiConnected) {
    // Timeout cycle parsed connection verification as dead failure
    json += "\"status\":\"failed\",";
    json += "\"ip\":\"0.0.0.0\"";
  } 
  else {
    // Radio stack actively validating connection handshakes in background
    json += "\"status\":\"connecting\",";
    json += "\"ip\":\"0.0.0.0\"";
  }
  
  json += "}";
  server.send(200, "application/json", json);
}

// ------------------
//   Main Web Page
// ------------------
// Main Web Page
void webMainPageJson() {
  //Sends data to web page
  String targetForm = "all";
  String targetType = "resync";
  String jsonString;
  if (server.hasArg("form")) {
    targetForm = server.arg("form");
  }
  if (server.hasArg("type")) {
    targetType = server.arg("type");
  }
  JsonDocument doc;
  doc.clear();
  //Global values - returned for all forms
  doc["btnpower"] = ((powerOn) ? 1 : 0);
  doc["clockmode"] = clockMode;
  doc["brightness"] = brightness;
  doc["sysoverride"] = ((sysOverride) ? 1 : 0);
  
  // <=== Reminder State for Web UI Banner ===>
  doc["rem_active"] = hasActiveReminder ? 1 : 0;
  bool audioActive = false;
  String rName = ""; 
  
  if (hasActiveReminder) {
    // Grab the name based on the type of alert
    if (adHocAlertActive) {
      rName = "External Alert";
    } else if (activeReminderIndex >= 0) {
      rName = String(reminders[activeReminderIndex].name);
    }
    
    // Evaluate audio
    if (useBuzzer && !currentReminderMuted) {
      uint8_t bDur = adHocAlertActive ? adHocBuzzDur : (activeReminderIndex >= 0 ? reminders[activeReminderIndex].buzzDurationSec : 0);
      if (bDur > 0) audioActive = true;
    }
  }
  doc["rem_name"] = rName;
  doc["rem_audio"] = audioActive ? 1 : 0;
  
  if ((targetForm == "all") || (targetForm == "clock")) {
    //Load Default or active vars
    doc["hourformat"] = ((targetType == "defaults") ? hourFormat_dflt : hourFormat);
    doc["clockcolor"] = ((targetType == "defaults") ? crgbToHex(clockColor_dflt) : crgbToHex(clockColor));
    doc["ampmind"] = ((targetType == "defaults") ? ((amPmLED_dflt) ? 1 : 0) : ((amPmLED) ? 1 : 0));
    doc["pmdotcolor"] = ((targetType == "defaults") ? crgbToHex(pmDotColor_dflt) : crgbToHex(pmDotColor));
    doc["clockactivemsg"] = ((targetType == "defaults") ? "Defaults loaded, but not applied" : "");
  }
  if ((targetForm == "all") || (targetForm == "date")) {
    //Load Default or active vars
    doc["dateformat"] = ((targetType == "defaults") ? dateFormat_dflt : dateFormat);
    doc["datemocolor"] = ((targetType == "defaults") ? crgbToHex(dateMoColor_dflt) : crgbToHex(dateMoColor));
    doc["datedaycolor"] = ((targetType == "defaults") ? crgbToHex(dateDayColor_dflt) : crgbToHex(dateDayColor));
    doc["dateactivemsg"] = ((targetType == "defaults") ? "Defaults loaded, but not applied" : "");
  }
  if ((targetForm == "all") || (targetForm == "temp")) {
    //Load Default or Active vars
    doc["tempsymbol"] = ((targetType == "defaults") ? tempSymbol_dflt : tempSymbol);
    doc["tempdisplay"] = ((targetType == "defaults") ? tempDisplay_dflt : tempDisplay);
    doc["tempintcolor"] = ((targetType == "defaults") ? crgbToHex(tempIntColor_dflt) : crgbToHex(tempIntColor));
    doc["tempextcolor"] = ((targetType == "defaults") ? crgbToHex(tempExtColor_dflt) : crgbToHex(tempExtColor));
    doc["tempactivemsg"] = ((targetType == "defaults") ? "Defaults loaded, but not applied" : ""); 
  }
  if ((targetForm == "all") || (targetForm == "count")) {
    doc["countmin"] = ((targetType == "defaults") ? countdownMin_dflt : countdownMin);
    doc["countsec"] = ((targetType == "defaults") ? countdownSec_dflt : countdownSec);
    doc["countbuzzer"] = ((targetType == "defaults") ? ((countBuzzer_dflt) ? 1 : 0) : ((countBuzzer) ? 1 : 0));
    doc["buzzerdur"] = ((targetType == "defaults") ? buzzerDur_dflt : buzzerDur);
    doc["countpausedcolor"] = ((targetType == "defaults") ? crgbToHex(countPausedColor_dflt) : crgbToHex(countPausedColor));
    doc["countcolor"] = ((targetType == "defaults") ? crgbToHex(countColor_dflt) : crgbToHex(countColor));
    doc["countfinalmincolor"] = ((targetType == "defaults") ? crgbToHex(countFinalMinColor_dflt) : crgbToHex(countFinalMinColor));
    doc["countactivemsg"] = ((targetType == "defaults") ? "Defaults loaded, but not applied" : "");
  }
  if ((targetForm == "all") || (targetForm == "score")) {
    doc["scoreleft"] = ((targetType == "defaults") ? scoreLeft_dflt : scoreLeft);
    doc["scoreright"] = ((targetType == "defaults") ? scoreRight_dflt : scoreRight);
    doc["scoreleftcolor"] = ((targetType == "defaults") ? crgbToHex(scoreLeftColor_dflt) : crgbToHex(scoreLeftColor));
    doc["scorerightcolor"] = ((targetType == "defaults") ? crgbToHex(scoreRightColor_dflt) : crgbToHex(scoreRightColor));
    doc["scoreactivemsg"] = ((targetType == "defaults") ? "Defaults loaded, but not applied" : "");
  }
  if ((targetForm == "all") || (targetForm == "text")) {
    doc["textone"] = ((targetType == "defaults") ? textOne_dflt : textOne);
    doc["texttwo"] = ((targetType == "defaults") ? textTwo_dflt : textTwo);
    doc["textonecolor"] = ((targetType == "defaults") ? crgbToHex(textOneColor_dflt) : crgbToHex(textOneColor));
    doc["texttwocolor"] = ((targetType == "defaults") ? crgbToHex(textTwoColor_dflt) : crgbToHex(textTwoColor));
    doc["textrowint"] = ((targetType == "defaults") ? textRowInterval_dflt : textRowInterval);
    doc["texteffect"] = ((targetType == "defaults") ? textEffect_dflt : textEffect);
    doc["textspeed"] = ((targetType == "defaults") ? textSpeed_dflt : textSpeed);
    doc["textactivemsg"] = ((targetType == "defaults") ? "Defaults loaded, but not applied" : "");  
    JsonArray effectArray = doc.createNestedArray("effects");
    for (int i = 0; i < numEffects; i++) {
      JsonObject effectObj = effectArray.createNestedObject();
      effectObj["indexnum"] = effects[i].indexNum;
      effectObj["effectname"] = effects[i].effectName;
    }    
  }
  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);
}

void handleMainPage() {
  //Updates ACTIVE variables without a web page reload
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }
  String targetForm = server.arg("form");

  // Apply immediately to the active variables
  if (targetForm == "global") {
    if (server.hasArg("brightness")) {
      brightness = server.arg("brightness").toInt();
      FastLED.setBrightness(brightness);
      // Only show if power is currently on
      if (powerOn) FastLED.show(); 
      mqttUpdateMask |= (1ULL << BIT_BRIGHTNESS);
    }    
  } else if (targetForm == "clock") {
    if (server.hasArg("hourformat")) {
      hourFormat = server.arg("hourformat").toInt();
      mqttUpdateMask |= (1ULL << BIT_HOUR_FMT);
    }
    if (server.hasArg("ampmindval")) {
      amPmLED = (server.arg("ampmindval").toInt() == 1);
      mqttUpdateMask |= (1ULL << BIT_AMPM_LED);
    }
    if (server.hasArg("clockcolor")) {
      clockColor = hexToCRGB(server.arg("clockcolor"));
      mqttUpdateMask |= (1ULL << BIT_COLOR_CLOCK);
    }
    if (server.hasArg("pmdotcolor")) {
      pmDotColor = hexToCRGB(server.arg("pmdotcolor"));
      mqttUpdateMask |= (1ULL << BIT_COLOR_CLOCK);
    }
  } else if (targetForm == "date") {
    if (server.hasArg("dateformat")) {
      dateFormat = server.arg("dateformat").toInt();
      mqttUpdateMask |= (1ULL << BIT_DATE_FMT);
    }
    if (server.hasArg("datemocolor")) {
      dateMoColor = hexToCRGB(server.arg("datemocolor"));
      mqttUpdateMask |= (1ULL << BIT_COLOR_DATE);
    }
    if (server.hasArg("datedaycolor")) {
      dateDayColor = hexToCRGB(server.arg("datedaycolor"));
      mqttUpdateMask |= (1ULL << BIT_COLOR_DATE);
    }
  } else if (targetForm == "temp") {
    byte oldSymbol = tempSymbol;
    if (server.hasArg("tempsymbol")) oldSymbol = server.arg("tempsymbol").toInt();
    if (oldSymbol != tempSymbol) {
      convertTemperatures();
      tempSymbol = oldSymbol;
      mqttUpdateMask |= (1ULL << BIT_TEMPS);
      mqttUpdateMask |= (1ULL << BIT_TEMP_SYM);
    }
    if (server.hasArg("tempdisplay")) {
      tempDisplay = server.arg("tempdisplay").toInt();
      mqttUpdateMask |= (1ULL << BIT_TEMP_DISP);
    }
    if (server.hasArg("tempintcolor")) {
      tempIntColor = hexToCRGB(server.arg("tempintcolor"));
      mqttUpdateMask |= (1ULL << BIT_COLOR_TEMP);
    }
    if (server.hasArg("tempextcolor")) {
      tempExtColor = hexToCRGB(server.arg("tempextcolor"));
      mqttUpdateMask |= (1ULL << BIT_COLOR_TEMP);
    }
  }
  else if (targetForm == "count") {
    bool timerChanged = false;
    bool colorChanged = false;
    bool buzzerChanged = false;
    if (server.hasArg("countmin")) { countdownMin = server.arg("countmin").toInt(); timerChanged = true; }
    if (server.hasArg("countsec")) { countdownSec = server.arg("countsec").toInt(); timerChanged = true; }
    if (server.hasArg("countbuzzerval")) { countBuzzer = (server.arg("countbuzzerval").toInt() == 1); buzzerChanged = true; }
    if (server.hasArg("buzzerdur")) { buzzerDur = constrain(server.arg("buzzerdur").toInt(), 0, 5); buzzerChanged = true; }
    if (server.hasArg("countpausedcolor")) { countPausedColor = hexToCRGB(server.arg("countpausedcolor")); colorChanged = true; }
    if (server.hasArg("countcolor")) { countColor = hexToCRGB(server.arg("countcolor")); colorChanged = true; }
    if (server.hasArg("countfinalmincolor")) { countFinalMinColor = hexToCRGB(server.arg("countfinalmincolor")); colorChanged = true; }
    //Update internal timing vars
    if (countdownMin > 99) countdownMin = 99;
    if (countdownSec > 59) countdownSec = 59;
    initCountdownMillis = ((countdownMin * 60) + countdownSec) * 1000;
    if (!timerRunning) {
      countdownMilliSeconds = initCountdownMillis;
      remCountdownMillis = initCountdownMillis;
    }
    if (timerChanged) mqttUpdateMask |= (1ULL << BIT_TIMER);
    if (buzzerChanged) mqttUpdateMask |= (1ULL << BIT_BUZZER_CFG);
    if (colorChanged) mqttUpdateMask |= (1ULL << BIT_COLOR_COUNT);    
  }
  else if (targetForm == "score") {
    bool scoreChanged = false;
    bool colorChanged = false;
    if (server.hasArg("scoreleft")) { scoreLeft = server.arg("scoreleft").toInt(); scoreChanged = true; } 
    if (server.hasArg("scoreright")) { scoreRight = server.arg("scoreright").toInt(); scoreChanged = true; }
    if (server.hasArg("scoreleftcolor")) { scoreLeftColor = hexToCRGB(server.arg("scoreleftcolor")); colorChanged = true; }
    if (server.hasArg("scorerightcolor")) { scoreRightColor = hexToCRGB(server.arg("scorerightcolor")); colorChanged = true; }
    if (scoreChanged) mqttUpdateMask |= (1ULL << BIT_SCORES);
    if (colorChanged) mqttUpdateMask |= (1ULL << BIT_COLOR_SCORE);
  }
  else if (targetForm == "text") {
    bool textChanged = false;
    bool colorChanged = false;    
    if (server.hasArg("textone")) { textOne = server.arg("textone"); textChanged = true; }
    if (server.hasArg("texttwo")) { textTwo = server.arg("texttwo"); textChanged = true; }
    if (server.hasArg("textonecolor")) { textOneColor = hexToCRGB(server.arg("textonecolor")); colorChanged = true; }
    if (server.hasArg("texttwocolor")) { textTwoColor = hexToCRGB(server.arg("texttwocolor")); colorChanged = true; }
    if (server.hasArg("textrowint")) {
      textRowInterval = server.arg("textrowint").toInt();
      mqttUpdateMask |= (1ULL << BIT_TEXT_ROW_INT);
    }
    if (server.hasArg("texteffect")) { textEffect = server.arg("texteffect").toInt(); textChanged = true; }
    if (server.hasArg("textspeed")) {
      textSpeed = server.arg("textspeed").toInt();
      mqttUpdateMask |= (1ULL << BIT_TEXT_SPEED);
    }
    //Update internal vars
    textRowPeriod = (textRowInterval * 1000);
    textEffectPeriod = int(2750 - (textSpeed * 250));  //Based on effect speed of 1-10: 2500ms - 250ms
    textRowCount = ((textTwo.length() > 0) ? 2 : 1);
    if (textChanged) mqttUpdateMask |= (1ULL << BIT_TEXT);
    if (colorChanged) mqttUpdateMask |= (1ULL << BIT_COLOR_TEXT);
  }
  // Send a simple success response back to the JavaScript fetch
  server.send(200, "text/plain", "OK");
}

void handleMainSave() {
  //Write to config and reboots

  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }
  String page;
  page.reserve(strlen(postsystem) + 300);
  page = postmain;
  
  String targetForm = server.arg("form");

  // Apply to the default (_dflt) variables
  if (targetForm == "clock") {
    if (server.hasArg("hourformat")) hourFormat_dflt = server.arg("hourformat").toInt();
    if (server.hasArg("ampmindval")) amPmLED_dflt = (server.arg("ampmindval").toInt() == 1);
    if (server.hasArg("clockcolor")) clockColor_dflt = hexToCRGB(server.arg("clockcolor"));
    if (server.hasArg("pmdotcolor")) pmDotColor_dflt = hexToCRGB(server.arg("pmdotcolor"));
  }
  else if (targetForm == "date") {
    if (server.hasArg("dateformat")) dateFormat_dflt = server.arg("dateformat").toInt();
    if (server.hasArg("datemocolor")) dateMoColor_dflt = hexToCRGB(server.arg("datemocolor"));
    if (server.hasArg("datedaycolor")) dateDayColor_dflt = hexToCRGB(server.arg("datedaycolor"));
  }
  else if (targetForm == "temp") {
    if (server.hasArg("tempsymbol")) tempSymbol_dflt = server.arg("tempsymbol").toInt();
    if (server.hasArg("tempdisplay")) tempDisplay_dflt = server.arg("tempdisplay").toInt();
    if (server.hasArg("tempintcolor")) tempIntColor_dflt = hexToCRGB(server.arg("tempintcolor"));
    if (server.hasArg("tempextcolor")) tempExtColor_dflt = hexToCRGB(server.arg("tempextcolor"));
  }
  else if (targetForm == "count") {
    if (server.hasArg("countmin")) countdownMin_dflt = server.arg("countmin").toInt();
    if (server.hasArg("countsec")) countdownSec_dflt = server.arg("countsec").toInt();
    if (server.hasArg("countbuzzerval")) countBuzzer_dflt = (server.arg("countbuzzerval").toInt() == 1);
    if (server.hasArg("buzzerdur")) buzzerDur_dflt = constrain(server.arg("buzzerdur").toInt(), 0, 5);
    if (server.hasArg("countpausedcolor")) countPausedColor_dflt = hexToCRGB(server.arg("countpausedcolor"));
    if (server.hasArg("countcolor")) countColor_dflt = hexToCRGB(server.arg("countcolor"));
    if (server.hasArg("countfinalmincolor")) countFinalMinColor_dflt = hexToCRGB(server.arg("countfinalmincolor"));
  }
  else if (targetForm == "score") {
    if (server.hasArg("scoreleft")) scoreLeft_dflt = server.arg("scoreleft").toInt();
    if (server.hasArg("scoreright")) scoreRight_dflt = server.arg("scoreright").toInt();
    if (server.hasArg("scoreleftcolor")) scoreLeftColor_dflt = hexToCRGB(server.arg("scoreleftcolor"));
    if (server.hasArg("scorerightcolor")) scoreRightColor_dflt = hexToCRGB(server.arg("scorerightcolor"));
  }
  else if (targetForm == "text") {
    if (server.hasArg("textone")) textOne_dflt = server.arg("textone");
    if (server.hasArg("texttwo")) textTwo_dflt = server.arg("texttwo");
    if (server.hasArg("textonecolor")) textOneColor_dflt = hexToCRGB(server.arg("textonecolor"));
    if (server.hasArg("texttwocolor")) textTwoColor_dflt = hexToCRGB(server.arg("texttwocolor"));
    if (server.hasArg("textrowint")) textRowInterval_dflt = server.arg("textrowint").toInt();
    if (server.hasArg("texteffect")) textEffect_dflt = server.arg("texteffect").toInt();
    if (server.hasArg("textspeed")) textSpeed_dflt = server.arg("textspeed").toInt();
  }
  //Return result page
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent(""); 
  // Allow the redirect to finish sending, then save and reboot
  delay(1000); 
  writeConfigFile(true);
}

void handleMainCommand() {
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }
  String targetForm = server.arg("form");
  String cmd = server.arg("cmd");
  
  JsonDocument doc; 

  // --- GLOBAL COMMANDS ---
  if (targetForm == "global") {
    // Handle mode switching from the side navigation menu
    if (cmd.startsWith("setmode_")) {
      clockMode = cmd.substring(8).toInt();
      doc["clockmode"] = clockMode;
      mqttUpdateMask |= (1ULL << BIT_MODE);
    } else if (cmd == "power") {
      // Handle main power toggle
      powerOn = !powerOn;
      if (!powerOn) {
        allLEDsOff();   
      }
      FastLED.show();
      doc["btnpower"] = (powerOn ? 1 : 0);
      mqttUpdateMask |= (1ULL << BIT_POWER);
    } else if (cmd == "clearoverride") {
      handleSystemOverride(false);
      oldMode = 99;  // Force display clear and repaint on next loop cycle
      doc["sysoverride"] = 0;
      mqttUpdateMask |= (1ULL << BIT_SYSOVERRIDE);      
    } else if (cmd == "rem_dismiss") {
      if (hasActiveReminder) dismissCurrentReminder();
      doc["rem_active"] = 0; // Force immediate UI hide
      doc["rem_audio"] = 0;
    } else if (cmd == "rem_mute") {
      if (hasActiveReminder) {
        currentReminderMuted = true;
        digitalWrite(buzzerPin, LOW);
      }
      doc["rem_active"] = 1; // Keep the banner visible
      doc["rem_audio"] = 0;  // Hide the mute button
      if (adHocAlertActive) {
        doc["rem_name"] = "External Alert";
      } else if (activeReminderIndex >= 0) {
        doc["rem_name"] = String(reminders[activeReminderIndex].name);
      }
    }    
  } else if (targetForm == "score") {
    // --- SCOREBOARD COMMANDS ---
    if (cmd == "leftplus") { scoreLeft = constrain(scoreLeft+1, 0, 99); mqttUpdateMask |= (1ULL << BIT_SCORES); }
    else if (cmd == "leftminus") { scoreLeft = constrain(scoreLeft-1, 0, 99); mqttUpdateMask |= (1ULL << BIT_SCORES); }
    else if (cmd == "leftzero") { scoreLeft = 0; mqttUpdateMask |= (1ULL << BIT_SCORES); }
    else if (cmd == "rightplus") { scoreRight = constrain(scoreRight+1, 0, 99); mqttUpdateMask |= (1ULL << BIT_SCORES); }
    else if (cmd == "rightminus") { scoreRight = constrain(scoreRight-1, 0, 99); mqttUpdateMask |= (1ULL << BIT_SCORES); }
    else if (cmd == "rightzero") { scoreRight = 0; mqttUpdateMask |= (1ULL << BIT_SCORES); }
    
    // Return the authoritative server state so the web UI stays in sync
    doc["scoreleft"] = scoreLeft;
    doc["scoreright"] = scoreRight;
  } 
  
  // --- COUNTDOWN COMMANDS ---
  else if (targetForm == "count") {
    if ((cmd == "start") && (clockMode == 3)) {
      // Toggle timer boolean (update 'isTimerRunning' to match your actual variable)
      if (!timerRunning && remCountdownMillis > 0) {
        endCountDownMillis = millis() + remCountdownMillis;
        timerRunning = true;
        mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
      } else if (timerRunning) {
        remCountdownMillis = endCountDownMillis - millis();
        timerRunning = false;  
        mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
      }  
    }
    else if ((cmd == "reset") && (clockMode == 3)) {
      timerRunning = false;
      mqttUpdateMask |= (1ULL << BIT_TIMER_RUN);
      if (server.hasArg("countmin")) countdownMin = server.arg("countmin").toInt();
      if (server.hasArg("countsec")) countdownSec = server.arg("countsec").toInt();

      // Add any specific logic here to reset your timer's current seconds 
      // back to (countdownMin * 60) + countdownSec
      if (countdownMin > 99) countdownMin = 99;
      if (countdownSec > 59) countdownSec = 59;
      initCountdownMillis = (countdownMin * 60000UL) + (countdownSec * 1000UL);
      countdownMilliSeconds = initCountdownMillis;
      remCountdownMillis = initCountdownMillis;
      mqttUpdateMask |= (1ULL << BIT_TIMER);
    }
    else if (cmd == "buzztest") {
       byte duration = 1;
       if (server.hasArg("buzzerdur")) duration = server.arg("buzzerdur").toInt();
       if (useBuzzer) {
        int len = constrain((duration * 1000), 0, 5000);
        digitalWrite(buzzerPin, HIGH);
        delay(len);
        digitalWrite(buzzerPin, LOW);
       }
    }
    
    // Return the active timer state to update the start/stop button styling
    doc["timerstatus"] = timerRunning ? 1 : 0;
  }
  
  // Serialize and send the targeted JSON response back to the JavaScript fetch()
  String jsonString;
  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);  
}

// ---------------------
//  Hardware Setup Page
// ---------------------
void webSystemPage() {
  String page;
  page.reserve(strlen(systempage) + 300);
  page = systempage;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent(""); 
}
void webSystemPageJson() {
  String jsonString;
  JsonDocument doc;
    doc["use_onboard_led"] = ((useOnboardLED) ? 1 : 0);
    doc["onboard_led_pin"] =  onboardLEDPin;
    doc["show_boot_leds"] = ((showBootLEDs) ? 1 : 0);
    doc["led_count"] = numLEDs;
    doc["led_data_pin"] = ledDataPin;
    doc["amps"] = roundf(milliamps / 100.0f) / 10.0f;  // Converts milliamps to amps with 1 decimal
    doc["use_temp_sensor"] = ((useTempSensor) ? 1 : 0);
    doc["aht_dat_pin"] = ahtDatPin;
    doc["aht_clk_pin"] = ahtClkPin;
    doc["use_buzzer"] = ((useBuzzer) ? 1 : 0);
    doc["buzzer_pin"] = buzzerPin;
    doc["buzzer_dur"] = buzzerDur_dflt;
    doc["use_button_a"] = ((useButtonA) ? 1 : 0);
    doc["button_a_pin"] = buttonAPin;
    doc["use_button_b"] = ((useButtonB) ? 1 : 0);
    doc["button_b_pin"] = buttonBPin;
    doc["use_button_c"] = ((useButtonC) ? 1 : 0);
    doc["button_c_pin"] = buttonCPin;
    doc["auto_on_off"] = ((autoOnOff) ? 1 : 0);
    doc["auto_off_hr"] = autoOffHr;
    doc["auto_off_min"] = autoOffMin;
    doc["auto_off_bright"] = autoOffBrightness;
    doc["auto_on_hr"] = autoOnHr;
    doc["auto_on_min"] = autoOnMin;
    doc["auto_on_bright"] = autoOnBrightness;
  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);
}
void handleSystem() {
  String page;
  page.reserve(strlen(postsystem) + 300);
  page = postsystem;
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
  } else {
    useOnboardLED = (server.arg("onboardledval").toInt() == 1);
    if (useOnboardLED) onboardLEDPin = server.arg("onboardpin").toInt();
    showBootLEDs = (server.arg("bootledsval").toInt() == 1);
    numLEDs = server.arg("numleds").toInt();
    ledDataPin = server.arg("ledpin").toInt();
    milliamps = server.arg("amps").toInt() * 1000;
    useTempSensor = (server.arg("usetempsensorval").toInt() == 1);
    if (useTempSensor) {
      ahtDatPin = server.arg("ahtdatpin").toInt();
      ahtClkPin = server.arg("ahtclkpin").toInt();
    }
    useBuzzer = (server.arg("usebuzzerval").toInt() == 1);
    if (useBuzzer) {
      buzzerPin = server.arg("buzzerpin").toInt();
      buzzerDur_dflt = constrain(server.arg("buzzerdur").toInt(), 0, 5);
    }
    useButtonA = (server.arg("usebuttonaval").toInt());
    if (useButtonA) buttonAPin = server.arg("buttonapin").toInt();
    useButtonB = (server.arg("usebuttonbval").toInt());
    if (useButtonB) buttonBPin = server.arg("buttonbpin").toInt();
    useButtonC = (server.arg("usebuttoncval").toInt());
    if (useButtonC) buttonCPin = server.arg("buttoncpin").toInt();
    autoOnOff = (server.arg("autoonoffval").toInt());
    if (autoOnOff) {
      autoOnHr = constrain(server.arg("autoonhr").toInt(), 0, 23);
      autoOnMin = constrain(server.arg("autoonmin").toInt(), 0, 59);
      autoOnBrightness = constrain(server.arg("autoonbright").toInt(), 0, 255);
      autoOffHr = constrain(server.arg("autooffhr").toInt(), 0, 23);
      autoOffMin = constrain(server.arg("autooffmin").toInt(), 0, 59);
      autoOffBrightness = constrain(server.arg("autooffbright").toInt(), 0, 255);
    }
    //Return result page
    page.replace("*DEVICENAME*", deviceName);
    page.replace("*VAR_APP_NAME*", APPNAME);
    page.replace("*VAR_CURRENT_VER*", VERSION);
    page.replace("*IPADDR*", baseIPAddress);
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/html", "");
    server.sendContent(page);
    server.sendContent(html_footer);
    server.sendContent(""); 
    delay(1000);
    writeConfigFile(true);  //write configuration file and reboots ESP32
  }
}

// --------------------------
//  Time & Temperature Setup
// --------------------------
void webTimeTempPage() {
  String page;
  page.reserve(strlen(timetemppage) + 300);
  page = timetemppage;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent(""); 
}
void webTimeTempPageJson() {
  String jsonString;
  JsonDocument doc;
  doc.clear();
  //Time fields
  doc["mqtt_enabled"] = ((mqttEnabled) ? 1 : 0);
  doc["hour_format"] = hourFormat_dflt;
  doc["am_pm_ind"] = ((amPmLED_dflt) ? 1 : 0);
  doc["date_format"] = dateFormat_dflt;
  doc["time_source"] = timeSource;
  doc["ntp_server"] = ntpServer;
  doc["time_zone"] = timeZone;
  doc["auto_sync"] = ((autoSync) ? 1 : 0);
  doc["auto_sync_int"] = autoSyncInterval;
  doc["mqtt_time_topic"] = mqttTimeTopic;
  doc["mqtt_live_time"] = ((mqttLiveTime) ? 1 : 0);
  doc["api_live_time"] = ((apiLiveTime) ? 1: 0);
  //Temperature fields
  doc["temp_symbol"] = tempSymbol_dflt;
  doc["temp_display"] = tempDisplay_dflt;
  doc["temp_ext_source"] = tempExtSource;
  doc["owm_key"] = owmKey;
  doc["owm_lat"] = owmLat;
  doc["owm_long"] = owmLong;
  doc["owm_period"] = owmUpdatePer;
  doc["temp_int_source"] = tempIntSource;
  doc["aht_period"] = ahtUpdatePer;
  doc["temp_correct"] = tempCorrect_dflt;
  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);
}
void handleTimeTemp() {
  String page;
  page.reserve(strlen(posttimetemp) + 300);
  page = posttimetemp;
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
  } else {
    String whichForm = server.arg("whichData");
    if ((whichForm == "time") || (whichForm == "all")) {
      //Update Time Config vars
      hourFormat_dflt = server.arg("hourformat").toInt();
      amPmLED_dflt = ((server.arg("ampmindval").toInt()) == 1);
      dateFormat_dflt = server.arg("dateformat").toInt();
      timeSource = server.arg("timesource").toInt();
      apiLiveTime = (timeSource == 2);   //Always "live" for API time, false otherwise
      if (timeSource == 1) {
        //MQTT
        mqttTimeTopic = server.arg("timetopic");
        mqttLiveTime = ((server.arg("mqttuse").toInt()) == 1);
      } else if (timeSource == 3) {
        //NTP
        ntpServer = server.arg("ntpserver");
        timeZone = server.arg("timezone");
        autoSync = ((server.arg("autosyncval").toInt()) == 1);
        if (autoSync) {
          autoSyncInterval = server.arg("syncint").toInt();
        }
      }
    } 
    if ((whichForm == "temp") || (whichForm == "all")) {
      //Update Temperature Config vars
      tempSymbol_dflt = server.arg("tempsymbol").toInt();
      tempDisplay_dflt = server.arg("tempdisplay").toInt();
      tempExtSource = server.arg("exttempsrc").toInt();
      if (tempExtSource == 3) {
        //Open Weather Map
        owmKey = server.arg("owmkey");
        owmLat = server.arg("owmlat");
        owmLong = server.arg("owmlong");
        owmUpdatePer = server.arg("owmperiod").toInt();
      }
      tempIntSource = server.arg("inttempsrc").toInt();
      if (tempIntSource == 3) {
        //AHT20 Sensor
        ahtUpdatePer = server.arg("ahtperiod").toInt();
        float offset = server.arg("tempcorrect").toFloat();
        offset = constrain(offset, -5.0f, 5.0f);
        tempCorrect_dflt = offset;
      }
    }
    //Return result page
    page.replace("*DEVICENAME*", deviceName);
    page.replace("*VAR_APP_NAME*", APPNAME);
    page.replace("*VAR_CURRENT_VER*", VERSION);
    page.replace("*IPADDR*", baseIPAddress);
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/html", "");
    server.sendContent(page);
    server.sendContent(html_footer);
    server.sendContent(""); 
    delay(1000);
    writeConfigFile(true);  //write configuration file and reboots ESP32
  }
}
void handleTimeSet() {
  if (server.hasArg("plain")) {
    String payload = server.arg("plain");
    JsonDocument doc;
    DeserializationError dsError = deserializeJson(doc, payload);
    if (!dsError) {
      int newYear = doc["newyear"] | 2026;
      int newMonth = doc["newmonth"] | 0;
      int newDay = doc["newday"] | 1;
      int newHour = doc["newhour"] | 0;
      int newMinute = doc["newminute"] | 0;
      //Month from web is zero-based, so add 1
      newMonth++;
      if (timeSource == 3) {
        //disable snpt sync if running
        esp_sntp_stop();
      }
      timeSource = 0;
      manualTimeSet(0, newMinute, newHour, newDay, newMonth, newYear);
      server.send(200, "text/plain", "OK");
    } else {
      server.send(400, "text/plain", "Bad Request");
    }
  }
}
void handleTempTest() {
  String curTemp = getTemperatureTest();
  server.send(200, "text/plain", curTemp);
}
// ----------------
//  Display Setup
// ----------------
void webDisplayPage() {
  String page;
  page.reserve(strlen(displaypage) + 300);
  page = displaypage;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");   
}
void webDisplayPageJson() {
  String jsonString;
  JsonDocument doc;
  doc.clear();
  doc["clock_mode"] = clockMode_dflt;
  doc["brightness"] = brightness_dflt;
  doc["prim_mode_time"] = primModeCycleTime;
  doc["alt_mode_time"] = altModeCycleTime;
  doc["text_one"] = textOne_dflt;
  doc["text_two"] = textTwo_dflt;
  doc["text_row_interval"] = textRowInterval_dflt;
  doc["text_effect"] = textEffect_dflt;
  doc["text_speed"] = textSpeed_dflt;
  doc["clock_color"] = crgbToHex(clockColor_dflt);
  doc["pm_dot_color"] = crgbToHex(pmDotColor_dflt);
  doc["date_mo_color"] = crgbToHex(dateMoColor_dflt);
  doc["date_day_color"] = crgbToHex(dateDayColor_dflt);
  doc["temp_int_color"] = crgbToHex(tempIntColor_dflt);
  doc["temp_ext_color"] = crgbToHex(tempExtColor_dflt);
  doc["count_color"] = crgbToHex(countColor_dflt);
  doc["count_paused_color"] = crgbToHex(countPausedColor_dflt);
  doc["count_finalmin_color"] = crgbToHex(countFinalMinColor_dflt);
  doc["score_left_color"] = crgbToHex(scoreLeftColor_dflt);
  doc["score_right_color"] = crgbToHex(scoreRightColor_dflt);
  doc["text_one_color"] = crgbToHex(textOneColor_dflt);
  doc["text_two_color"] = crgbToHex(textTwoColor_dflt);
  doc["count_min"] = countdownMin_dflt;
  doc["count_sec"] = countdownSec_dflt;
  doc["use_buzzer"] = ((useBuzzer) ? 1 : 0);
  doc["count_buzzer"] = ((countBuzzer_dflt) ? 1 : 0);
  doc["score_left"] = scoreLeft_dflt;
  doc["score_right"] = scoreRight_dflt;
  doc["score_dir_down"] = ((scoreDirDown_dflt) ? 1 : 0);
  //Mode Select dropdown
  JsonArray modeArray = doc.createNestedArray("modes");
  int numModes = sizeof(modes) / sizeof(modes[0]);
  for (int i = 0; i < numModes; i++) {
   JsonObject modeObj = modeArray.createNestedObject();
   modeObj["indexnum"] = modes[i].indexNum;
   modeObj["modename"] = modes[i].modeName;
  }
  //Effect Select dropdown
  JsonArray effectArray = doc.createNestedArray("effects");
  for (int i = 0; i < numEffects; i++) {
    JsonObject effectObj = effectArray.createNestedObject();
    effectObj["indexnum"] = effects[i].indexNum;
    effectObj["effectname"] = effects[i].effectName;
  }
  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);
}

void handleDisplay() {
  String page;
  page.reserve(strlen(postdisplay) + 300);
  page = postdisplay;
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
  } else {
    clockMode_dflt = constrain(server.arg("clockmode").toInt(), 0, numModes - 1);
    brightness_dflt = constrain(server.arg("brightness").toInt(), 0, 255);
    primModeCycleTime = constrain(server.arg("primmodetime").toInt(), 1, 120);
    altModeCycleTime = constrain(server.arg("altmodetime").toInt(), 1, 30);
    textOne_dflt = server.arg("textone");
    textTwo_dflt = server.arg("texttwo");
    textRowInterval_dflt = constrain(server.arg("textrowint").toInt(), 1, 10);
    textEffect_dflt = constrain(server.arg("texteffect").toInt(), 0, numEffects - 1);
    textSpeed_dflt = constrain(server.arg("textspeed").toInt(), 1, 10);
    countdownMin_dflt = constrain(server.arg("countmin").toInt(), 0, 99);
    countdownSec_dflt = constrain(server.arg("countsec").toInt(), 0, 59);
    countBuzzer_dflt = ((useBuzzer) ? ((server.arg("countbuzzerval").toInt()) == 1) : false);
    scoreLeft_dflt = constrain(server.arg("scoreleft").toInt(), 0, 99);
    scoreRight_dflt = constrain(server.arg("scoreright").toInt(), 0, 99);
    scoreDirDown_dflt = ((server.arg("scoredirdownval").toInt()) == 1);
    //Default colors
    clockColor_dflt = hexToCRGB(server.arg("clockcolor"));
    pmDotColor_dflt = hexToCRGB(server.arg("pmdotcolor"));
    dateMoColor_dflt = hexToCRGB(server.arg("datemocolor"));
    dateDayColor_dflt = hexToCRGB(server.arg("datedaycolor"));
    tempIntColor_dflt = hexToCRGB(server.arg("tempintcolor"));
    tempExtColor_dflt = hexToCRGB(server.arg("tempextcolor"));
    countColor_dflt = hexToCRGB(server.arg("countcolor"));
    countPausedColor_dflt = hexToCRGB(server.arg("countpausedcolor"));
    countFinalMinColor_dflt = hexToCRGB(server.arg("countfinalmincolor"));
    scoreLeftColor_dflt = hexToCRGB(server.arg("scoreleftcolor"));
    scoreRightColor_dflt = hexToCRGB(server.arg("scorerightcolor"));
    textOneColor_dflt = hexToCRGB(server.arg("textonecolor"));
    textTwoColor_dflt = hexToCRGB(server.arg("texttwocolor"));

    //Return result page
    page.replace("*DEVICENAME*", deviceName);
    page.replace("*VAR_APP_NAME*", APPNAME);
    page.replace("*VAR_CURRENT_VER*", VERSION);
    page.replace("*IPADDR*", baseIPAddress);
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/html", "");
    server.sendContent(page);
    server.sendContent(html_footer);
    server.sendContent(""); 
    delay(1000);
    writeConfigFile(true);  //write configuration file and reboots ESP32
  }
}
// ----------------
//  Reminder Setup
// ----------------
void webReminderPage() {
  String page;
  page.reserve(strlen(reminderpage) + 300);
  page = reminderpage;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent(""); 
}
void webReminderPageJson() {
  String jsonString;
  JsonDocument doc; 
  
  JsonArray arr = doc.createNestedArray("reminders");
  
  for (int i = 0; i < MAX_REMIND; i++) {
    JsonObject obj = arr.createNestedObject();
    
    obj["en"] = reminders[i].enabled ? 1 : 0;
    obj["nm"] = String(reminders[i].name);
    obj["fw"] = reminders[i].forceWake ? 1 : 0;
    obj["t1"] = String(reminders[i].textOne);
    obj["t2"] = String(reminders[i].textTwo);
    obj["c1"] = String(reminders[i].colorOne);
    obj["c2"] = String(reminders[i].colorTwo);
    
    obj["rT"] = static_cast<uint8_t>(reminders[i].repeatType);
    obj["rD"] = reminders[i].repeatDays;
    obj["wom"] = reminders[i].weekOfMonth;
    obj["intD"] = reminders[i].intervalDays;
    
    obj["sYr"] = reminders[i].startYear;
    obj["sMo"] = reminders[i].startMonth;
    obj["sDa"] = reminders[i].startDay;
    
    obj["sHr"] = reminders[i].startHour;
    obj["sMi"] = reminders[i].startMinute;
    obj["eHr"] = reminders[i].endHour;
    obj["eMi"] = reminders[i].endMinute;
    
    obj["bDur"] = reminders[i].buzzDurationSec;
    obj["bInt"] = reminders[i].buzzIntervalSec;
    obj["ld"] = reminders[i].lastDismissed;
  }
  // Pass global buzzer status so the UI knows if audio is globally disabled
  doc["global_buzzer"] = useBuzzer ? 1 : 0;
  doc["date_format"] = dateFormat;

  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);
}
void handleReminders() {
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }
  
  if (server.hasArg("plain")) {
    String payload = server.arg("plain");
    
    JsonDocument doc;
    DeserializationError dsError = deserializeJson(doc, payload);
    
    if (!dsError) {
      JsonArray arr = doc["reminders"].as<JsonArray>();
      int i = 0;
      for (JsonObject obj : arr) {
        if (i >= MAX_REMIND) break;
        
        reminders[i].enabled = (obj["en"].as<int>() == 1);
        reminders[i].forceWake = (obj["fw"].as<int>() == 1);
        strlcpy(reminders[i].name, obj["nm"] | "", sizeof(reminders[i].name));
        strlcpy(reminders[i].textOne, obj["t1"] | "", sizeof(reminders[i].textOne));
        strlcpy(reminders[i].textTwo, obj["t2"] | "", sizeof(reminders[i].textTwo));
        strlcpy(reminders[i].colorOne, obj["c1"] | "#FF0000", sizeof(reminders[i].colorOne));
        strlcpy(reminders[i].colorTwo, obj["c2"] | "#FF0000", sizeof(reminders[i].colorTwo));
        
        reminders[i].repeatType = static_cast<RepeatType>(obj["rT"].as<int>());
        reminders[i].repeatDays = obj["rD"].as<int>();
        reminders[i].weekOfMonth = obj["wom"].as<int>();
        reminders[i].intervalDays = obj["intD"].as<int>();
        
        reminders[i].startYear = obj["sYr"].as<int>();
        reminders[i].startMonth = obj["sMo"].as<int>();
        reminders[i].startDay = obj["sDa"].as<int>();
        
        reminders[i].startHour = obj["sHr"].as<int>();
        reminders[i].startMinute = obj["sMi"].as<int>();
        reminders[i].endHour = obj["eHr"].as<int>();
        reminders[i].endMinute = obj["eMi"].as<int>();
        
        reminders[i].buzzDurationSec = constrain(obj["bDur"].as<int>(), 0, 5);
        reminders[i].buzzIntervalSec = obj["bInt"].as<int>();
        reminders[i].lastDismissed = obj["ld"].as<uint32_t>();
        
        // Ensure any newly saved reminders are completely reset in the active tracking array
        reminderDismissed[i] = false;
        i++;
      }
      
      // Save directly to disk
      saveReminderConfig();
      
      server.send(200, "text/plain", "OK");
    } else {
      #if defined(SERIAL_DEBUG) && (SERIAL_DEBUG == 1)
        Serial.println("Failed to parse incoming reminder JSON");
      #endif
      server.send(400, "text/plain", "Bad JSON Request");
    }
  } else {
    server.send(400, "text/plain", "Empty Payload");
  }
}

// -------------------------
//  Integrations Setup Page
// -------------------------
void webIntegratePage() {
  String page;
  page.reserve(strlen(integratepage) + 300); 
  page = integratepage;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");
}
void webIntegratePageJson() {
  String targetForm = "all";
  String jsonString;
  if (server.hasArg("form")) {
    targetForm = server.arg("form");
  }

  JsonDocument doc;
  doc.clear();
  //Global values - returned for all forms
  doc["enablemqtt"] = ((mqttEnabled) ? 1 : 0);
  doc["disc_exists"] = ((currentDiscovery.exists) ? 1 : 0);
  if (mqttEnabled) {
    if (mqttIsConnected()) {
      doc["mqtt_connected"] = 1;
      mqttConnected = true;
    } else {
      doc["mqtt_connected"] = 0;
      mqttConnected = false;
    }
  } else {
    doc["mqtt_connected"] = 0;
    mqttConnected = false;
  }

  if ((targetForm == "all") || (targetForm == "mqtt")) {
    doc["mqttaddr1"] = mqttAddr_1;
    doc["mqttaddr2"] = mqttAddr_2;
    doc["mqttaddr3"] = mqttAddr_3;
    doc["mqttaddr4"] = mqttAddr_4;
    doc["mqttport"] = mqttPort;
    doc["mqttuser"] = mqttUser;
    doc["mqttpw"] = mqttPW;
    doc["mqtttopicsub"] = mqttTopicSub;
    doc["mqtttopicpub"] = mqttTopicPub;
    doc["mqttautorefresh"] = ((mqttAutoRefresh) ? 1 : 0);
    doc["mqttperiod"] = mqttTelePeriod;
  }
  if ((targetForm == "all") || (targetForm == "discovery")) {
    doc["disc_devname"] = currentDiscovery.deviceName;
    doc["disc_controls"] = currentDiscovery.controls;
    doc["disc_sensors"] = currentDiscovery.sensors;
    doc["disc_config"] = currentDiscovery.config;
    doc["disc_diag"] = currentDiscovery.diagnostics;
  }
  serializeJson(doc, jsonString);
  server.send(200, "application/json", jsonString);

}

void handleIntegrations() {
  String page;
  page.reserve(strlen(postintegrate) + 300);
  page = postintegrate;
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
  } else {
    mqttEnabled = (server.arg("enablemqttval").toInt() == 1);
    if (mqttEnabled) {
      mqttAddr_1 = server.arg("mqttaddr1").toInt();
      mqttAddr_2 = server.arg("mqttaddr2").toInt();
      mqttAddr_3 = server.arg("mqttaddr3").toInt();
      mqttAddr_4 = server.arg("mqttaddr4").toInt();
    } else {
      mqttAddr_1 = 0;
      mqttAddr_2 = 0;
      mqttAddr_3 = 0;
      mqttAddr_4 = 0;
    }
    if ((mqttAddr_1 == 0) && (mqttAddr_2 == 0) && (mqttAddr_3 == 0) && (mqttAddr_4 == 0)) {
      mqttEnabled = false;
    }
    mqttPort = server.arg("mqttport").toInt();
    mqttUser = server.arg("cfg_u");
    mqttPW = server.arg("cfg_p");
    mqttTopicSub = server.arg("mqtttopicsub");
    mqttTopicPub = server.arg("mqtttopicpub");
    mqttAutoRefresh = (server.arg("mqttautorefreshval").toInt() == 1);
    if (mqttAutoRefresh) {
      mqttTelePeriod = server.arg("mqttperiod").toInt();
    }
    //Return result page
    page.replace("*DEVICENAME*", deviceName);
    page.replace("*VAR_APP_NAME*", APPNAME);
    page.replace("*VAR_CURRENT_VER*", VERSION);
    page.replace("*IPADDR*", baseIPAddress);
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/html", "");
    server.sendContent(page);
    server.sendContent(html_footer);
    server.sendContent(""); 
    delay(1000);
    writeConfigFile(true);  //write configuration file and reboots ESP32
  }
}

void handleDiscoverySave() {
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }

  String action = server.arg("discaction");
  String subHead = "";
  String msg = "";

  if (action == "delete") {
    publishDiscovery(false);
    deleteDiscoveryConfig();

    subHead = "Home Assistant Discovery Removed.";
    msg = "The device and all associated entities have been removed from Home Assistant, and the local discovery configuration file has been deleted.";
  } else if (action == "save") {
    String devName = server.arg("devicename");
    devName.trim();
    devName.replace("-", " ");
    if (devName.length() > 0) {
      currentDiscovery.deviceName = devName;
    }
    currentDiscovery.controls = server.hasArg("controls");
    currentDiscovery.sensors = server.hasArg("sensors");
    currentDiscovery.config = server.hasArg("config");
    currentDiscovery.diagnostics = server.hasArg("diagnostics");

    if (saveDiscoveryConfig()) {
      delay(250);
      publishDiscovery(true);
      // Trigger state sync so newly added entities populate immediately
      initialSyncRequired = true;
      syncStep = 0;

      subHead = "Home Assistant Discovery Enabled / Updated.";
      msg = "The selected device and entity configurations have been published to Home Assistant.";
    } else {
      server.send(500, "text/plain", "Error saving discovery configuration");
      return;
    }
  }

  String page;
  page.reserve(strlen(postdiscovery) + 400);
  page = postdiscovery;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  page.replace("*IPADDR*", baseIPAddress);
  page.replace("*DISCSUBHEAD*", subHead);
  page.replace("*DISCMSG*", msg);

  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");
}

void publishDiscovery(bool enable) {
if (!mqttConnected) return;
  if (!LittleFS.begin(false)) return;

  JsonDocument cfg;
  File file = LittleFS.open("/discovery.json", "r");
  if (file) {
    deserializeJson(cfg, file);
    file.close();
  }
  LittleFS.end();

  String discoveryName = cfg["devname"] | deviceName;
  if (discoveryName.length() == 0) discoveryName = deviceName;

  struct DiscoveryEntity {
    const char* group;        // Matches discovery.json key ("controls", "sensors", "config", "diag")
    const char* component;    // HA platform ("light", "switch", "select", "button", "sensor", "binary_sensor", "number", "text")
    const char* suffix;       // State topic suffix in publishMqttState()
    const char* cmd_suffix;   // Command topic suffix in processCommand() / callback()
    const char* name;         // Entity name in HA (Device name is prepended automatically by HA)
    const char* category;     // "" for primary/sensors, "config", or "diagnostic"
  };

  const DiscoveryEntity list[] = {
    // -----------------------------------------
    // CONTROLS CATEGORY (group: "controls")
    // -----------------------------------------
    {"controls", "light",  "light",        "light",        "Display",          ""},
    {"controls", "select", "mode",         "mode",         "Display Mode",     ""},
    {"controls", "button", "rem_dismiss",  "rem_dismiss",  "Reminder Dismiss", ""},
    {"controls", "button", "rem_mute",     "rem_mute",     "Reminder Mute",    ""},
    {"controls", "switch", "sys_override", "sys_override", "System Override",  ""},

    // -----------------------------------------
    // SENSORS CATEGORY (group: "sensors")
    // -----------------------------------------
    {"sensors", "binary_sensor", "button_a",   "button_a",   "Button A",            ""},
    {"sensors", "binary_sensor", "button_b",   "button_b",   "Button B",            ""},
    {"sensors", "binary_sensor", "button_c",   "button_c",   "Button C",            ""},
    {"sensors", "binary_sensor", "rem_active", "rem_active", "Reminder Active",     ""},
    {"sensors", "sensor",        "rem_name",   "rem_name",   "Reminder Name",       ""},
    {"sensors", "sensor",        "temp_int",   "temp_int",   "Temperature Indoor",  ""},
    {"sensors", "sensor",        "temp_ext",   "temp_ext",   "Temperature Outdoor", ""},

    // -----------------------------------------
    // CONFIGURATION CATEGORY (group: "config")
    // -----------------------------------------
    {"config", "number", "buzzer_duration", "buzzer_duration", "Buzzer Duration",          "config"},
    {"config", "switch", "buzzer_enabled",  "buzzer_enabled",  "Buzzer Enabled",           "config"},
    {"config", "number", "score_left",      "score_left",      "Score Left",               "config"},
    {"config", "number", "score_right",     "score_right",     "Score Right",              "config"},
    {"config", "button", "score_reset",     "score_reset",     "Scoreboard Reset",         "config"},
    {"config", "text",   "text_one",        "text_one",        "Text Line 1",              "config"},
    {"config", "text",   "text_two",        "text_two",        "Text Line 2",              "config"},
    {"config", "button", "timer_reset",     "timer_reset",     "Timer Reset",              "config"},
    {"config", "switch", "timer_running",   "timer_running",   "Timer Start",            "config"},
    {"config", "text",   "timer_sec",       "timer_sec",       "Timer Start Time (mm:ss)", "config"},

    // -----------------------------------------
    // DIAGNOSTICS CATEGORY (group: "diag")
    // -----------------------------------------
    {"diag", "sensor", "ipaddr",    "ipaddr",    "IP Address",  "diagnostic"},
    {"diag", "sensor", "macaddr",   "macaddr",   "MAC Address", "diagnostic"},
    {"diag", "sensor", "last_boot", "last_boot", "Boot Time",   "diagnostic"},
    {"diag", "button", "restart",   "restart",   "Restart",     "diagnostic"}
  };

  String cleanMac = strMacAddr;
  cleanMac.replace(":", "");
  //Build clean lowercase device slug for default_entity_id from entered Device Name (prepended to entity IDs)
  String devSlug = "";
  bool lastWasUnderscore = false;
  for (unsigned int i = 0; i < discoveryName.length(); i++) {
    char c = tolower(discoveryName.charAt(i));
    if (isalnum(c)) {
      devSlug += c;
      lastWasUnderscore = false;
    } else if (c == ' ' || c == '_') {
      if (!lastWasUnderscore && devSlug.length() > 0) {
        devSlug += '_';
        lastWasUnderscore = true;
      }
    }
  }
  if (devSlug.endsWith("_")) devSlug.remove(devSlug.length() - 1);
  if (devSlug.length() == 0) devSlug = "miniclock";
  for (const auto& ent : list) {
    String comp = String(ent.component);
    String sfx = String(ent.suffix);
    String cmdSfx = String(ent.cmd_suffix);
    String grp = String(ent.group);
    String cat = String(ent.category);

    String uniqueId = String(uidPrefix) + "_" + sfx + "_" + cleanMac;
    String discoveryTopic = "homeassistant/" + comp + "/" + uniqueId + "/config";

    bool groupActive = cfg[grp] | false;

    // Hardware & Source Guard Checks:
    // If a hardware option is disabled, publish empty payload ("") to clean up any prior entity and skip
    bool hwSupported = true;
    if ((sfx == "rem_mute" || sfx == "buzzer_duration" || sfx == "buzzer_enabled") && !useBuzzer) hwSupported = false;
    else if (sfx == "button_a" && !useButtonA) hwSupported = false;
    else if (sfx == "button_b" && !useButtonB) hwSupported = false;
    else if (sfx == "button_c" && !useButtonC) hwSupported = false;
    else if (sfx == "temp_int" && tempIntSource == 0) hwSupported = false;
    else if (sfx == "temp_ext" && tempExtSource == 0) hwSupported = false;

    if (!enable || !groupActive || !hwSupported) {
      client.publish(discoveryTopic.c_str(), "", true);
      delay(15);
      continue;
    }

    // --- Generate Discovery Payload (HA 2026.11 compliant) ---
    JsonDocument doc;
    doc["uniq_id"] = uniqueId;
    doc["name"] = ent.name;
    //doc["default_entity_id"] = comp + "." + uniqueId;
    doc["default_entity_id"] = comp + "." + devSlug + "_" + sfx;
    doc["has_entity_name"] = true;

    if (cat.length() > 0) {
      doc["ent_cat"] = cat;
    }

    // Availability / LWT
    doc["avty_t"] = "stat/" + mqttTopicPub + "/status";
    doc["pl_avail"] = "online";
    doc["pl_not_avail"] = "offline";

    // Common Device Block
    JsonObject dev = doc["dev"].to<JsonObject>();
    dev["ids"][0] = cleanMac;
    dev["name"] = discoveryName;
    dev["mdl"] = APPNAME;
    dev["mf"] = "ResinChem Tech";
    dev["cu"] = "http://" + baseIPAddress;
    dev["sw"] = VERSION;

    // Origin Metadata
    JsonObject origin = doc["origin"].to<JsonObject>();
    origin["name"] = APPNAME;
    origin["url"] = "https://github.com/Resinchem/Mini-Clock-32";

    // --- Component-Specific Configuration ---
    if (comp == "light") {
      doc["schema"] = "json";
      doc["stat_t"] = "stat/" + mqttTopicPub + "/light";
      doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/light";
      doc["brightness"] = true;
      doc["color_mode"] = true;
      JsonArray clrModes = doc["supported_color_modes"].to<JsonArray>();
      clrModes.add("rgb");
      doc["icon"] = "mdi:led-strip-variant";
    }
    else if (comp == "select") {
      doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
      doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/" + cmdSfx;
      doc["icon"] = "mdi:clock-outline";
      // Map numeric state (0-7) from stat/.../mode to the matching option string
      doc["val_tpl"] = "{% set m = ['Time','Date','Temperature','Countdown','Scoreboard','Text','Time and Date','Time and Temp'] %}{{ m[value | int(0)] if (value | int(0)) < 8 else 'Time' }}";
      JsonArray options = doc["ops"].to<JsonArray>();
      for (int i = 0; i < numModes; i++) {
        options.add(modes[i].modeName);
      }
    }
    else if (comp == "switch") {
      doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
      doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/" + cmdSfx;
      doc["pl_on"] = "ON";
      doc["pl_off"] = "OFF";
      if (sfx == "sys_override") doc["icon"] = "mdi:television-ambient-light";
      else if (sfx == "buzzer_enabled") doc["icon"] = "mdi:volume-high";
      else if (sfx == "timer_running") doc["icon"] = "mdi:timer-play-outline";
    }
    else if (comp == "button") {
      doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/" + cmdSfx;
      if (sfx == "restart") {
        doc["pl_prs"] = "1";
        doc["dev_cla"] = "restart";
      } else {
        doc["pl_prs"] = "1";
        if (sfx == "rem_dismiss") doc["icon"] = "mdi:bell-check-outline";
        else if (sfx == "rem_mute") doc["icon"] = "mdi:volume-off";
        else if (sfx == "score_reset" || sfx == "timer_reset") doc["icon"] = "mdi:restart";
      }
    }
    else if (comp == "number") {
      doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
      doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/" + cmdSfx;
      doc["mode"] = "box";
      doc["step"] = 1;
      if (sfx == "buzzer_duration") {
        doc["min"] = 0;
        doc["max"] = 5;
        doc["unit_of_meas"] = "s";
        doc["icon"] = "mdi:timer-music-outline";
      } else if (sfx == "score_left" || sfx == "score_right") {
        doc["min"] = 0;
        doc["max"] = 99;
        doc["icon"] = "mdi:scoreboard-outline";
      }
    }
    else if (comp == "text") {
      doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
      doc["cmd_t"] = "cmnd/" + mqttTopicSub + "/" + cmdSfx;
      if (sfx == "timer_sec") {
        // Convert raw integer seconds from stat/.../timer_sec into mm:ss for display
        doc["val_tpl"] = "{{ '%02d:%02d' | format((value | int(0)) // 60, (value | int(0)) % 60) }}";
        doc["pattern"] = "^([0-9]{1,2}:[0-5][0-9]|[0-9]{1,4})$";
        doc["icon"] = "mdi:timer-edit-outline";
      } else {
        doc["min"] = 0;
        doc["max"] = 4;
        doc["icon"] = "mdi:form-textbox";
      }
    }
    else if (comp == "binary_sensor") {
      doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
      doc["pl_on"] = "ON";
      doc["pl_off"] = "OFF";
      if (sfx.startsWith("button_")) doc["icon"] = "mdi:gesture-tap-button";
      else if (sfx == "rem_active") doc["icon"] = "mdi:bell-ring-outline";
    }
    else if (comp == "sensor") {
      doc["stat_t"] = "stat/" + mqttTopicPub + "/" + sfx;
      if (sfx == "temp_int" || sfx == "temp_ext") {
        doc["dev_cla"] = "temperature";
        doc["stat_cla"] = "measurement";
        doc["unit_of_meas"] = (tempSymbol == 12) ? "°C" : "°F";
      } else if (sfx == "rem_name") {
        doc["icon"] = "mdi:message-alert-outline";
      } else if (sfx == "ipaddr") {
        doc["icon"] = "mdi:ip-network";
      } else if (sfx == "macaddr") {
        doc["icon"] = "mdi:network-outline";
      } else if (sfx == "last_boot") {
        doc["icon"] = "mdi:clock-check-outline";
      }
    }

    String buffer;
    serializeJson(doc, buffer);
    client.publish(discoveryTopic.c_str(), buffer.c_str(), true);
    delay(25);
  }

  delay(250);
  if (enable) {
    publishMqttState(BIT_OVER_LIGHT);
  }
}
// -----------------------
//   Controller Commands
// -----------------------
// --- Reboot Controller ---
void webRestartPage() {
  String page;
  page.reserve(strlen(restart) + 300);
  page = restart;
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*IPADDR*", baseIPAddress);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");
  //If enabled, turn off onboard LED as reboot indicator
  if (useOnboardLED) {
    digitalWrite(onboardLEDPin, LOW);
  }
  delay(1000);
  ESP.restart();  
}
// -------------------------
//    Firmware Upgrade 
// -------------------------
void webFirmwareUpdate() {
  String page;
  page.reserve(strlen(updateFirmware) + 500);
  page = updateFirmware;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");
}

void handleWebUpdate() {
  size_t fsize = UPDATE_SIZE_UNKNOWN;
  if (server.hasArg("size")) {
    size_t parsedSize = server.arg("size").toInt();
    if (parsedSize > 0) {
      fsize = parsedSize;
    }
  }
  HTTPUpload &upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    Update.begin(fsize, U_FLASH);
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    Update.write(upload.buf, upload.currentSize);
  } else if (upload.status == UPLOAD_FILE_END) {
    Update.end(true);
  }
}

void handleWebUpdateEnd() {
  server.sendHeader("Connection", "close");
  if (Update.hasError()) {
    server.send(200, "text/plain", "FAIL");
  } else {
    // Send plain text "OK" so the background AJAX listener can intercept it cleanly
    server.send(200, "text/plain", "OK");
    //If enabled, turn off onboard LED as reboot indicator
    if (useOnboardLED) {
      digitalWrite(onboardLEDPin, LOW);
    }
    delay(1000); // Give the ESP32 chip a moment to flush the response bytes out before shutting down
    ESP.restart();
  }
}
/* --------------------------------
    Arudino OTA Page and Functions
   -------------------------------- */
void handleOTAUpdate() {
  String page;
  page.reserve(strlen(otapage) + 300);
  page = otapage;
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_CURRENT_VER*", VERSION);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");
  //Start OTA Window
  ota_flag = true;
  ota_time = ota_time_window;
  ota_time_elapsed = 0;
}
// --------------------------------
//  Config File Dump (config.json)
// --------------------------------
void webConfigDump() {
  String page;
  page.reserve(strlen(configpage) + 300);
  page = configpage;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  page.replace("*IPADDR*", baseIPAddress);
  page.replace("*CONFIGJSON*", getCurrentConfig());
  page.replace("*REMINDJSON*", getReminderConfig());
  page.replace("*DISCJSON*", getDiscoveryConfig());
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  //No footer on this page
  server.sendContent("");
} 

// ---------------------
//   System Info Dump 
// ---------------------
void handleInfoDump() {
  String page;
  page.reserve(strlen(infodump) + 1000);
  page = infodump;

  page.replace("*DEVICENAME*", deviceName);
  page.replace("*MACADDR*", strMacAddr);
  page.replace("*IPADDR*", baseIPAddress);
  page.replace("*SSID*", wifiSSID);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent(""); 
}
// -------------------------------------------------
//  Special functions for API Raw JSON config dumps
// -------------------------------------------------
void configDumpJson() {
  //config.json
  String jsonString;
  jsonString = getCurrentConfig();
  server.send(200, "application/json", jsonString);
}
void infoDumpJson() {
  //config.json  + active vars and sys defaults
  String jsonString;
  JsonDocument doc;
  JsonObject sysSettings = doc.createNestedObject("system_settings");
  sysSettings["LED DATA Pin"] = String(ledDataPin);
  sysSettings["Onboard LED Pin"]  = ((onboardLEDPin == 0) || (!useOnboardLED)) ? "Disabled" : String(onboardLEDPin);
  sysSettings["AHT20 Data Pin"] = ((ahtDatPin == 0) || (ahtClkPin == 0) || (!useTempSensor)) ? "Disabled" : String(ahtDatPin);
  sysSettings["AHT20 Clock Pin"] = ((ahtDatPin == 0) || (ahtClkPin == 0) || (!useTempSensor)) ? "Disabled" : String(ahtClkPin);
  sysSettings["Buzzer Pin"] = ((buzzerPin == 0) || (!useBuzzer)) ? "Disabled" : String(buzzerPin);
  sysSettings["Button A Pin"]  = ((buttonAPin == 0) || (!useButtonA)) ? "Disabled" : String(buttonAPin);
  sysSettings["Button B Pin"]  = ((buttonBPin == 0) || (!useButtonB)) ? "Disabled" : String(buttonBPin);
  sysSettings["Button C Pin"]  = ((buttonCPin == 0) || (!useButtonC)) ? "Disabled" : String(buttonCPin);
  sysSettings["Number of LEDS"] = String(numLEDs);
  sysSettings["Max Milliamps"]  = String(milliamps);
  const char* tempIntSrc[] = {"None", "MQTT", "API", "AHT20 sensor"};
  sysSettings["Indoor Temp Source"] = tempIntSrc[constrain(tempIntSource, 0, 3)];
  sysSettings["Temp. Correction"] = ((tempIntSource == 3) ? String(tempCorrect_dflt, 1) : "N/A (AHT20 Only)");
  const char* tempExtSrc[] = {"None", "MQTT", "API", "Open Weather"};
  sysSettings["Outdoor Temp Source"] = tempExtSrc[constrain(tempExtSource, 0, 3)];
  sysSettings["Boot LEDs"] = ((showBootLEDs) ? "Enabled" : "Disabled");
  sysSettings["Auto On/Off"] = ((autoOnOff) ? "Enabled" : "Disabled");
  sysSettings["MQTT"] = ((mqttEnabled) ? "Enabled" : "Disabled");
  sysSettings["Discovery"] = (((currentDiscovery.exists) && (mqttEnabled)) ? "Enabled" : "Disabled");

  JsonArray configVars = doc.createNestedArray("config_vars");
  auto addVar = [&](const char* name, String defVal, String actVal) {
    JsonObject row = configVars.createNestedObject();
    row["name"] = name;
    row["default"] = defVal;
    row["active"] = actVal;
  };  
  const char* clkMode[] = {"Clock", "Date", "Temperature", "Countdown", "Scoreboard", "Text", "Time & Date", "Time & Temp"};
  addVar("Clock Mode", clkMode[constrain(clockMode_dflt, 0, 7)], clkMode[constrain(clockMode, 0, 7)]);
  addVar("LED Brightness", String(brightness_dflt), String(brightness));
  addVar("General Buzzer Duration", ((useBuzzer) ? String(buzzerDur_dflt) + " seconds" : "Disabled"), ((useBuzzer) ? String(buzzerDur) + " seconds" : "Disabled"));
  addVar("Time Format", ((hourFormat_dflt == 12) ? "12-Hour" : "24-Hour"), ((hourFormat == 12) ? "12-Hour" : "24-Hour"));
  addVar("AM/PM LED", (amPmLED_dflt ? "Enabled" : "Disabled"), (amPmLED ? "Enabled" : "Disabled"));
  addVar("Date Format", ((dateFormat_dflt == 0) ? "MM/DD" : "DD/MM"), ((dateFormat == 0) ? "MM/DD" : "DD/MM"));
  const char* tempDisp[] = {"Dual", "Outdoor", "Indoor"};
  addVar("Temp. Display", tempDisp[constrain(tempDisplay_dflt, 0, 2)], tempDisp[constrain(tempDisplay, 0, 2)]);
  char timeBuf[6];
  snprintf(timeBuf, sizeof(timeBuf), "%d:%02d", constrain(countdownMin_dflt, 0, 99), constrain(countdownSec_dflt, 0, 59));
  String dfltTime = String(timeBuf);
  snprintf(timeBuf, sizeof(timeBuf), "%d:%02d", constrain(countdownMin, 0, 99), constrain(countdownSec, 0, 59));
  String actTime = String(timeBuf);  
  addVar("Countdown Start", dfltTime, actTime);
  addVar("Countdown Buzzer", ((useBuzzer && countBuzzer_dflt) ? "Enabled" : "Disabled"), ((useBuzzer && countBuzzer) ? "Enabled" : "Disabled"));
  addVar("Buzzer Duration", ((useBuzzer && countBuzzer_dflt) ? String(buzzerDur_dflt) + " seconds" : "Disabled"), ((useBuzzer && countBuzzer) ? String(buzzerDur) + " seconds" : "Disabled"));
  addVar("Left Score", String(scoreLeft_dflt), String(scoreLeft));
  addVar("Right Score", String(scoreRight_dflt), String(scoreRight));
  addVar("Decrease Scores", ((scoreDirDown_dflt) ? "Yes" : "No"), ((scoreDirDown) ? "Yes" : "No"));
  addVar("Text One", String(textOne_dflt), String(textOne));
  addVar("Text Two", String(textTwo_dflt), String(textTwo));
  addVar("Row Interval", ((textRowInterval_dflt == 1) ? "1 second" : String(textRowInterval_dflt) + " seconds"), ((textRowInterval == 1) ? "1 second" : String(textRowInterval) + " seconds"));
  addVar("Text Effect", effects[textEffect_dflt].effectName, effects[textEffect].effectName);
  addVar("Effect Speed", String(textSpeed_dflt), String(textSpeed));
  addVar("Clock Color", crgbToHex(clockColor_dflt), crgbToHex(clockColor));
  addVar("PM Dot Color", crgbToHex(pmDotColor_dflt), crgbToHex(pmDotColor));
  addVar("Month Color", crgbToHex(dateMoColor_dflt), crgbToHex(dateMoColor));
  addVar("Day Color", crgbToHex(dateDayColor_dflt), crgbToHex(dateDayColor));
  addVar("Indoor Temp Color", crgbToHex(tempIntColor_dflt), crgbToHex(tempIntColor));
  addVar("Outdoor Temp Color", crgbToHex(tempExtColor_dflt), crgbToHex(tempExtColor));
  addVar("Active Countdown Color", crgbToHex(countColor_dflt), crgbToHex(countColor));
  addVar("Paused Countdown Color", crgbToHex(countPausedColor_dflt), crgbToHex(countPausedColor));
  addVar("Final Min Countdown Color", crgbToHex(countFinalMinColor_dflt), crgbToHex(countFinalMinColor));
  addVar("Left Score Color", crgbToHex(scoreLeftColor_dflt), crgbToHex(scoreLeftColor));
  addVar("Right Score Color", crgbToHex(scoreRightColor_dflt), crgbToHex(scoreRightColor));
  addVar("Text One Color", crgbToHex(textOneColor_dflt), crgbToHex(textOneColor));
  addVar("Text Two Color", crgbToHex(textTwoColor_dflt), crgbToHex(textTwoColor));
  String response;
  serializeJsonPretty(doc, response);
  server.send(200, "application/json", response);
}

void reminderDumpJson() {
  //reminders.json 
  String jsonString;
  jsonString = getReminderConfig();
  server.send(200, "application/json", jsonString);  
}

void discoveryDumpJson() {
  //discovery.json 
  String jsonString;
  jsonString = getDiscoveryConfig();
  server.send(200, "application/json", jsonString);  

}
// ----------------------------
//  System Reset (ESP32 Reset)
// ----------------------------
void webResetPage() {
  String page;
  page.reserve(strlen(reset) + 300);
  page = reset;
  page.replace("*DEVICENAME*", deviceName);
  page.replace("*VAR_APP_NAME*", APPNAME);
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");
  server.sendContent(page);
  server.sendContent(html_footer);
  server.sendContent("");
  delay(1000);
  //Format LittleFS, wipe WiFi and reboot
  LittleFS.begin();
  LittleFS.format();
  LittleFS.end();
  WiFi.disconnect(false, true);
  ESP.restart();
}

//Page or command not found
void handleNotFound() {
  if (onboarding) {
    server.sendHeader("Location", String("http://") + baseIPAddress + "/", true);
    server.send(302, "text/plain", "");
    return;
  }
  String message = "File Not Found or invalid command.\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  server.send(404, "text/plain", message);
}

// ============================
//  LEDS and Related Functions
// ============================
void setupFastLED(byte pin) {
  switch (pin) {
    case 1:  FastLED.addLeds<WS2812B, 1,  GRB>(LEDs, NUM_LEDS_MAX); break;
    case 2:  FastLED.addLeds<WS2812B, 2,  GRB>(LEDs, NUM_LEDS_MAX); break; 
    case 4:  FastLED.addLeds<WS2812B, 4,  GRB>(LEDs, NUM_LEDS_MAX); break;
    case 5:  FastLED.addLeds<WS2812B, 5,  GRB>(LEDs, NUM_LEDS_MAX); break;
    case 12: FastLED.addLeds<WS2812B, 12, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 13: FastLED.addLeds<WS2812B, 13, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 14: FastLED.addLeds<WS2812B, 14, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 15: FastLED.addLeds<WS2812B, 15, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 16: FastLED.addLeds<WS2812B, 16, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 17: FastLED.addLeds<WS2812B, 17, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 18: FastLED.addLeds<WS2812B, 18, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 19: FastLED.addLeds<WS2812B, 19, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 21: FastLED.addLeds<WS2812B, 21, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 22: FastLED.addLeds<WS2812B, 22, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 23: FastLED.addLeds<WS2812B, 23, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 25: FastLED.addLeds<WS2812B, 25, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 27: FastLED.addLeds<WS2812B, 27, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 32: FastLED.addLeds<WS2812B, 32, GRB>(LEDs, NUM_LEDS_MAX); break;
    case 33: FastLED.addLeds<WS2812B, 33, GRB>(LEDs, NUM_LEDS_MAX); break;    
    default: FastLED.addLeds<WS2812B, 26, GRB>(LEDs, NUM_LEDS_MAX); break;
  }  
}

void allLEDsOff() {
  fill_solid(LEDs, numLEDs, ledColorOff);   
  FastLED.show();
  ledState = ((brightness > 0) && (powerOn));
}

// ===============================================================
//   DISPLAY FUNCTIONS
//   For all LED[x] calls, subtract 1 since array is 0-based,
//   but segments are based on actual pixel number which is 1-based.
// ===============================================================
void displayLetter(byte number, byte segment, CRGB color) {
  /*
   *      7  8  9  Segments 0-5 Top row, right to left
   *      6 13 10  Segments 6-11 Bottom row, right to left    
   *      5 12 11  
   *      4 14  0  
   *      3  2  1  
   */
  unsigned int pixelPos = 0;
  for (byte i=0; i<15; i++) {
    yield();
    pixelPos = (letterPixelPos[segment][i] - 1);
    LEDs[pixelPos] = ((letters[number] & 1 << i) == 1 << i) ? color : alternateColor;
  }
}

void displayNumber(byte number, byte segment, CRGB color) {
  // Same segment layout as letters. Just pulls from number instead of letter array
  unsigned int pixelPos = 0;
  for (byte i=0; i<15; i++) {
    yield();
    pixelPos = (letterPixelPos[segment][i] - 1);
    LEDs[pixelPos] = ((numbers[number] & 1 << i) == 1 << i) ? color : alternateColor;
  }
}

void displayDots(CRGB color) {
  if (dotsOn) {
    LEDs[52] = color;
    LEDs[22] = color;
  } else {
    LEDs[52] = CRGB::Black;
    LEDs[22] = CRGB::Black;
  }

  dotsOn = !dotsOn;  
}

void hideDots() {
  LEDs[52] = CRGB::Black;
  LEDs[22] = CRGB::Black;
}

byte getLetterIndex(byte letterval) {
  byte index = 0;
  if ((letterval >= 32) && (letterval <=96)) {            //Symbols, numbers & uppercase letters
    index = letterval - 32;
  } else if ((letterval >= 97) && (letterval <= 122)) {   //lowercase letters
    index = letterval - 64; 
  }
  return index;
}

// ------------------
//  Special Displays (primarily used during boot)
// ------------------
void displayOTA() {
  // Hardcoded for now, but in order from 0-12 for each latter
  CRGB color = CRGB::Red;
  allLEDsOff();
  displayLetter(getLetterIndex(85),3,color);  //U
  displayLetter(getLetterIndex(80),2,color);  //P
  displayLetter(getLetterIndex(76),1,color);  //L
  displayLetter(getLetterIndex(68),0,color);  //D
  FastLED.setBrightness(brightness);
  FastLED.show();
}
void displayWiFi() {
  //shows WIFI on display
  CRGB color = CRGB::Red;
  allLEDsOff();
  displayLetter(getLetterIndex(87), 3, color);  //W
  displayLetter(getLetterIndex(73), 2, color);  //I
  displayLetter(getLetterIndex(70), 1, color);  //F
  displayLetter(getLetterIndex(73), 0, color);  //I
  FastLED.setBrightness(brightness);
  FastLED.show();
}

void displayMQTT() {
  //shows MQTT on display
  CRGB color = CRGB::Yellow;
  allLEDsOff();
  displayLetter(getLetterIndex(77), 3, color);  //M
  displayLetter(getLetterIndex(81), 2, color);  //Q
  displayLetter(getLetterIndex(84), 1, color);  //T
  displayLetter(getLetterIndex(84), 0, color);  //T
  FastLED.setBrightness(brightness);
  FastLED.show();
}  

// ==========================
//  MODE UPDATES & FUNCTIONS
// ==========================
// ------------------------
//  Clock Display & Update
// ------------------------
void updateClock() {
  int hour = rtc.getHour(true);
  int mins = rtc.getMinute();
  int secs = rtc.getSecond();
  curMonth = rtc.getMonth() + 1;
  curDay = rtc.getDay();
  byte AmPm = 16;  // Default to no symbol
  bool showPm = (hour >= 12);

  if (hourFormat == 12 && hour > 12) {
    hour = hour - 12;
  } else if (hourFormat == 12 && hour == 0) {  
    hour = 12;
  }
  byte h1 = hour / 10;
  byte h2 = hour % 10;
  byte m1 = mins / 10;
  byte m2 = mins % 10;
  byte s1 = secs / 10;
  byte s2 = secs % 10;

  CRGB color = clockColor;  //CRGB(r_val, g_val, b_val);
  if (h1 > 0 || (hourFormat == 24 && hour == 0))  //display leading zero for midnight when 24-hour display
    displayNumber(h1, 3, color);
  else
    displayNumber(10, 3, color);  // Blank

  displayNumber(h2, 2, color);
  displayNumber(m1, 1, color);
  displayNumber(m2, 0, color);
  //Display A/P symbol if in 12-hour mode & enabled
  if ((hourFormat == 12) && (amPmLED) && (showPm)) {
    LEDs[60] = pmDotColor; //CRGB::Blue;
  } else if ((hourFormat == 24 && h1 == 1)) {
    LEDs[60] = CRGB::Black;
  }
  displayDots(color);

}
// --------------
//  Display Date
// --------------
void showDate() {
  byte moPos = ((dateFormat == 0) ? 3 : 1);
  byte dayPos = ((dateFormat == 0) ? 1 : 3);
  curDay = rtc.getDay();
  curMonth = rtc.getMonth() + 1;  //RTC month is zero-based

  //Month (no leading zero)
  if (curMonth > 10) {
    displayNumber(1, moPos, dateMoColor);
    displayNumber((curMonth-10), moPos - 1, dateMoColor);
  } else if (curMonth == 10) {
    displayNumber(1, moPos, dateMoColor);
    displayNumber(0, moPos-1, dateMoColor);
  } else {
    displayNumber(10, moPos, dateMoColor);  //10 = blank space
    displayNumber(curMonth, moPos - 1, dateMoColor);
  }
  
  //Divider dot
  LEDs[37] = pmDotColor;
  //Day (with leading zero if < 10)
  byte curDayTens = curDay / 10;
  byte curDayOnes = curDay % 10;
  displayNumber(curDayTens, dayPos, dateDayColor);
  displayNumber(curDayOnes, dayPos - 1, dateDayColor);
}
// ------------------------
//  Display Temperature(s)
// ------------------------
void showTemperature() {
  int tempHundreds = 0;
  int tempTens = 0;
  int tempOnes = 0;
  int outTemp = 0;
  bool showMinus = false;

  if (tempDisplay > 0) {
    //Single Temp Only: Clamp display range to -99 to 999
    int rawTemp = (tempDisplay == 1) ? extTemperature : intTemperature;
    rawTemp = constrain(rawTemp, -99, 999);
    if (rawTemp < 0) {
      outTemp = -rawTemp;
      showMinus = true;
    } else {
      outTemp = rawTemp;
    }

    tempHundreds = outTemp / 100;
    tempTens = (outTemp / 10) % 10;
    tempOnes = outTemp % 10;

    CRGB activeTempColor = ((tempDisplay == 1) ? tempExtColor : tempIntColor);

    if (showMinus) {
      if (tempTens > 0) {
        // -10 to -99: Minus in Seg 3, Tens in Seg 2
        displayNumber(11, 3, activeTempColor);        // 11 = '-'
        displayNumber(tempTens, 2, activeTempColor);
      } else {
        // -1 to -9: Blank Seg 3, Minus in Seg 2 (right next to ones digit)
        displayNumber(10, 3, CRGB::Black);            // 10 = blank space
        displayNumber(11, 2, activeTempColor);        // 11 = '-'
      }
    } else {
      // Positive or 0 (0 to 999)
      if (tempHundreds > 0) {
        // 100 to 999: Hundreds in Seg 3, Tens in Seg 2 (includes 0 for X00 to X09)
        displayNumber(tempHundreds, 3, activeTempColor);
        displayNumber(tempTens, 2, activeTempColor);
      } else if (tempTens > 0) {
        // 10 to 99: Blank Seg 3, Tens in Seg 2
        displayNumber(10, 3, CRGB::Black);            // 10 = blank space
        displayNumber(tempTens, 2, activeTempColor);
      } else {
        // 0 to 9: Blank Seg 3 & Seg 2 (no leading zero)
        displayNumber(10, 3, CRGB::Black);            // 10 = blank space
        displayNumber(10, 2, CRGB::Black);            // 10 = blank space
      }
    }

    // Ones digit (Seg 1) and Unit symbol (Seg 0)
    displayNumber(tempOnes, 1, activeTempColor);
    displayNumber(tempSymbol, 0, activeTempColor);
    //Show degree dot
    LEDs[71] = CRGB(128,128,128);

  } else if (tempDisplay == 0) {
    //Dual Temp: Clamp display range to -9 to 99 for each side
    // 1. Indoor temp: shown on left (Segments 3 & 2)
    int inRaw = constrain(intTemperature, -9, 99);
    if (inRaw < 0) {
      displayNumber(11, 3, tempIntColor);             // 11 = '-'
      displayNumber(-inRaw, 2, tempIntColor);
    } else {
      tempTens = inRaw / 10;
      tempOnes = inRaw % 10;
      if (tempTens == 0) {
        displayNumber(10, 3, CRGB::Black);            // 10 = blank space
      } else {
        displayNumber(tempTens, 3, tempIntColor);
      }
      displayNumber(tempOnes, 2, tempIntColor);
    }

    // 2. Outdoor temp: shown on right (Segments 1 & 0)
    int outRaw = constrain(extTemperature, -9, 99);
    if (outRaw < 0) {
      displayNumber(11, 1, tempExtColor);             // 11 = '-'
      displayNumber(-outRaw, 0, tempExtColor);
    } else {
      tempTens = outRaw / 10;
      tempOnes = outRaw % 10;
      if (tempTens == 0) {
        displayNumber(10, 1, CRGB::Black);            // 10 = blank space
      } else {
        displayNumber(tempTens, 1, tempExtColor);
      }
      displayNumber(tempOnes, 0, tempExtColor);
    }

    //Hide degree dot
    LEDs[71] = CRGB::Black;
  }
}
// ----------------------------------
//  Display & Update Countdown Timer
// ----------------------------------
void updateCountdown() {
  CRGB altDotColor = CRGB(128,128,128);
  if (countdownMilliSeconds == 0 && endCountDownMillis == 0) {
    displayNumber(0,3,countPausedColor);  //Index 48 = 0
    displayNumber(0,2,countPausedColor);
    displayNumber(0,1,countPausedColor);
    displayNumber(0,0,countPausedColor);  
    LEDs[52] = altDotColor;   
    LEDs[22] = altDotColor;   
    return;    
  }

  if (!timerRunning) {
    unsigned long restMillis = remCountdownMillis;
    unsigned long minutes = (restMillis / 1000) / 60;
    unsigned long seconds = restMillis / 1000;
    int remSeconds = seconds - (minutes * 60);
    int remMinutes = minutes;   //- (hours * 60); 
    byte m1 = remMinutes / 10;
    byte m2 = remMinutes % 10;  
    byte s1 = remSeconds / 10;
    byte s2 = remSeconds % 10;

    displayNumber(m1,3,countPausedColor);
    displayNumber(m2,2,countPausedColor);
    displayNumber(s1,1,countPausedColor);
    displayNumber(s2,0,countPausedColor);
    LEDs[52] = altDotColor;   //countdownColorPaused;
    LEDs[22] = altDotColor;   //countdownColorPaused;
    return;
  }
    
  unsigned long restMillis = endCountDownMillis - millis();
  unsigned long minutes = (restMillis / 1000) / 60;
  unsigned long seconds = restMillis / 1000;
  int remSeconds = seconds - (minutes * 60);
  int remMinutes = minutes;   //- (hours * 60); 

  byte m1 = remMinutes / 10;
  byte m2 = remMinutes % 10;  
  byte s1 = remSeconds / 10;
  byte s2 = remSeconds % 10;

  remCountdownMillis = restMillis;        //Store current remaining in event of pause

  CRGB color = countColor;
  if (restMillis <= 60000) {
    color = countFinalMinColor;
  }

  displayNumber(m1,3,color);
  displayNumber(m2,2,color);
  displayNumber(s1,1,color);
  displayNumber(s2,0,color);
  LEDs[52] = altDotColor;   //countdownColorPaused;
  LEDs[22] = altDotColor;   //countdownColorPaused;

  if (remMinutes <= 0 && remSeconds <= 0) {  
    countdownMilliSeconds = 0;
    endCountDownMillis = 0;
    remCountdownMillis = 0;
    timerRunning = false;
    mqttUpdateMask |= (1ULL << BIT_TIMER_RUN); 
    mqttUpdateMask |= (1ULL << BIT_TIMER);
    FastLED.setBrightness(brightness);
    FastLED.show();
    ledState = (brightness > 0);
    if ((useBuzzer) && (countBuzzer)) {
      digitalWrite(buzzerPin, HIGH);
      delay(buzzerDur * 1000);  //sound for buzzerDur seconds
      digitalWrite(buzzerPin, LOW);
    }

    return;
  }  
}
// ----------------------------------
//  Display & Update Scoreboard
// ----------------------------------
void updateScoreboard() {
  byte sl1 = scoreLeft / 10;
  byte sl2 = scoreLeft % 10;
  byte sr1 = scoreRight / 10;
  byte sr2 = scoreRight % 10;
  CRGB altDotColor = CRGB(128,128,128);

  displayNumber(sl1, 3, scoreLeftColor);
  displayNumber(sl2, 2, scoreLeftColor);
  displayNumber(sr1, 1, scoreRightColor);
  displayNumber(sr2, 0, scoreRightColor);
  hideDots();  
  LEDs[37] = altDotColor;
}
// -------------------------
//   Text Mode & Effects
// -------------------------
void updateText(String text, CRGB textColor) {
  byte textLen = text.length() + 1;
  char textArray[textLen];
  byte letternum = 0;  //default to blank space

  text.toCharArray(textArray, textLen);
  for (byte i=0; i<4; i++) {
    yield();
    if (i <= (textLen - 1)) {
      letternum = getLetterIndex(textArray[i]);
    } else {
      letternum = 0;
    }
    displayLetter(letternum, (3-i), textColor);
  }
}

void updateTextFlash(String text, CRGB textColor) {
  yield();
  if ((effectTextHide) || (text.length() == 0)) {
    allLEDsOff();
  } else {
    updateText(text, textColor);
  }
  effectTextHide = !effectTextHide;
}

void updateTextFlashAlternate(String text, CRGB textColor) {
  //For now, this effect is identical to updateTextFlash()
  yield();
  if (appearCount >= 99) {
    effectTextHide = true;
    appearCount = 20;
  } else if ((appearCount >= 15) && (appearCount <= 20)) {
    if ((effectTextHide) || (text.length() == 0)) {
      allLEDsOff();
    } else {
      updateText(text, textColor);
    }
    effectTextHide = !effectTextHide;
    appearCount = appearCount - 1;
    if (appearCount == 14) appearCount = 88;
  } else if (appearCount = 88) {
    appearCount = 99;
  }
 
}

void updateTextFadeIn(String text, CRGB textColor){
  yield();
  int stepAmount = brightness / 5;
  if (stepAmount < 1) stepAmount = 1; // Prevent infinite loop at low brightness

  if (effectBrightness >= brightness) {
    appearCount = 88;
    effectBrightness = 0;
  } else {
    if (effectBrightness == 0) effectBrightness = stepAmount; 
    else effectBrightness += stepAmount;
    
    if (effectBrightness > brightness) effectBrightness = brightness;
    updateText(text, textColor); 
  }
}

void updateTextFadeOut(String text, CRGB textColor){
  yield();
  int stepAmount = brightness / 5;
  if (stepAmount < 1) stepAmount = 1;

  if (effectBrightness <= 0) {
    allLEDsOff();
    appearCount = 88;
    effectBrightness = brightness;
  } else {
    updateText(text, textColor);
    effectBrightness -= stepAmount;
    if (effectBrightness < 0) effectBrightness = 0;
  }
}

void updateTextAppear(String text, CRGB textColor, bool flash) {
  yield();
  byte textLen = text.length() + 1;
  byte letternum = 0;
  char textArray[textLen];
  text.toCharArray(textArray, textLen);
  if (appearCount >= 99) {
    allLEDsOff();
    appearCount = 3;
  } else if ((appearCount >=14) && (appearCount <= 20)) {
    // just skip and hold or start flash
    if (flash) {      //Start flash for 6 loops (3 on 3 off)
      updateTextFlash(text, textColor);
      appearCount = appearCount-1;
      if (appearCount == 13) {
        appearCount = 88;
      }
    } else {
      appearCount = 88;
    }
  } else if (appearCount == 88) {
    appearCount = 99;    
  } else if ((appearCount >= 0) && (appearCount <= 3)) {  //display letters
    letternum = getLetterIndex(textArray[3 - appearCount]);
    displayLetter(letternum, appearCount, textColor);
    if (appearCount == 0) {
      appearCount = 20;     //finished display
    } else {
      appearCount = appearCount - 1;
    }
  }
  return;
}

void updateTextRainbow(String text) {
  byte textLen = text.length() + 1;
  byte letternum = 0;
  char textArray[textLen];
  byte r_val = 255;
  byte g_val = 255;
  byte b_val = 255;
  text.toCharArray(textArray, textLen);
  for (byte i=0; i<4; i++) {
    yield();
    if (i <= (textLen - 1)) {
      letternum = getLetterIndex(textArray[i]);
    } else {
      letternum = 0;
    }
    r_val = getRandomColor();
    g_val = getRandomColor();
    b_val = getRandomColor();
    displayLetter(letternum, (3-i), CRGB(r_val, g_val, b_val));
  }
  return;
}
// =======================
//  Auto On/Off Functions
// =======================
void setAutoStates() {
  //Called from setup and any auto on/off time settings changed
  if (autoOnOff) {
    autoOffValid = ((autoOffHr > 0) || (autoOffMin > 0)); 
    autoOnValid = ((autoOnHr > 0) || (autoOnMin > 0));
  } else {
    autoOffValid = false;
    autoOnValid = false;
  }
}
void checkAutoOnOff() {
  //Check that auto-off isn't already active and hr/min aren't both 0
  if (autoOnOff) {
    int hour = rtc.getHour(true);
    int mins = rtc.getMinute();
    if (autoOffValid) {  
      if ((hour == autoOffHr) && (mins == autoOffMin)) {
        //brightness = autoOffBrightness;
        if (autoOffBrightness == 0) {
          ledState = false;
          powerOn = false;
          mqttUpdateMask |= (1ULL << BIT_POWER);
        } else {
          brightness = autoOffBrightness;
          mqttUpdateMask |= (1ULL << BIT_BRIGHTNESS);
        }
        return;
      }
    }
    if (autoOnValid) {
      if ((hour == autoOnHr) && (mins == autoOnMin)) {
        brightness = autoOnBrightness;
        if (brightness > 0) {
          ledState = true;
          powerOn = true;
          mqttUpdateMask |= (1ULL << BIT_POWER);
          mqttUpdateMask |= (1ULL << BIT_BRIGHTNESS);
        }
        return;
      }
    }
  }
  return;
}

// ================================
//  REMINDER FUNCTIONS AND HELPERS
// ================================

// Helper: Returns days in a given month (handles leap years)
int getDaysInMonth(int year, int month) {
  if (month == 2) {
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) ? 29 : 28;
  }
  if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
  return 31;
}

// Helper: Converts Gregorian date to Julian Day Number for easy interval math
long getJulianDay(int year, int month, int day) {
  if (month <= 2) { year--; month += 12; }
  int A = year / 100;
  int B = 2 - A + (A / 4);
  return (long)(365.25 * (year + 4716)) + (int)(30.6001 * (month + 1)) + day + B - 1524;
}

// Called once per second in the main loop
void checkActiveReminders() {
  int cYr = rtc.getYear();
  int cMo = rtc.getMonth() + 1;  // RTC month is 0-11, we use 1-12
  int cDa = rtc.getDay();
  int cHr = rtc.getHour(true);   // 24-hour format
  int cMi = rtc.getMinute();
  int cSec = rtc.getSecond();
  int cDow = rtc.getDayofWeek(); // 0=Sun, 1=Mon...

  // Calculate start of today (epoch) to evaluate daily dismissals
  uint32_t currentEpoch = rtc.getEpoch();
  uint32_t startOfToday = currentEpoch - (cHr * 3600UL + cMi * 60UL + cSec);
  
  int currentMins = (cHr * 60) + cMi;

  bool foundScheduled = false;
  int foundIndex = -1;

  for (int i = 0; i < MAX_REMIND; i++) {
    if (!reminders[i].enabled || strlen(reminders[i].name) == 0) continue;

    // Check if already dismissed for today
    if (reminders[i].lastDismissed >= startOfToday) continue;

    // Evaluate Time Window
    int startMins = (reminders[i].startHour * 60) + reminders[i].startMinute;
    int endMins = (reminders[i].endHour * 60) + reminders[i].endMinute;
    
    if (currentMins < startMins) continue; // Hasn't started yet today
    
    // If endMins == 0 (00:00), it never auto-expires today. Otherwise, check expiration:
    if (endMins > 0 && currentMins >= endMins) continue;

    // Evaluate Date Rules
    bool dateMatch = false;
    
    switch (reminders[i].repeatType) {
      case REPEAT_ONCE:
        if (cYr == reminders[i].startYear && cMo == reminders[i].startMonth && cDa == reminders[i].startDay) {
          dateMatch = true;
        }
        break;
        
      case REPEAT_WEEKLY_MASK:
        // Bitwise check against current day of week (0-6)
        if (reminders[i].repeatDays & (1 << cDow)) dateMatch = true;
        break;
        
      case REPEAT_MONTHLY_DAY: {
        int targetDay = reminders[i].startDay;
        if (targetDay == 99) targetDay = getDaysInMonth(cYr, cMo);
        if (cDa == targetDay) dateMatch = true;
        break;
      }
      
      case REPEAT_MONTHLY_NTH_WEEKDAY:
        // First check if it's the correct day of the week
        if (reminders[i].repeatDays & (1 << cDow)) {
          // Calculate if this is the 1st, 2nd, 3rd, etc. occurrence this month
          int nthOccurrence = ((cDa - 1) / 7) + 1;
          bool isLast = (cDa + 7 > getDaysInMonth(cYr, cMo));
          
          if (reminders[i].weekOfMonth == nthOccurrence || (reminders[i].weekOfMonth == 99 && isLast)) {
            dateMatch = true;
          }
        }
        break;
        
      case REPEAT_ANNUAL:
        if (cMo == reminders[i].startMonth && cDa == reminders[i].startDay) dateMatch = true;
        break;
        
      case REPEAT_INTERVAL: {
        long anchorJD = getJulianDay(reminders[i].startYear, reminders[i].startMonth, reminders[i].startDay);
        long todayJD = getJulianDay(cYr, cMo, cDa);
        
        // Ensure we aren't triggering before the anchor date
        if (todayJD >= anchorJD) {
          if (reminders[i].intervalDays > 0 && ((todayJD - anchorJD) % reminders[i].intervalDays == 0)) {
            dateMatch = true;
          }
        }
        break;
      }
    }

    // 4. Determine Priority (Lowest Index Wins)
    if (dateMatch) {
      foundScheduled = true;
      foundIndex = i;
      break; // Match found. Because loop goes 0 -> 9, this is inherently the highest priority.
    }
  }

  // Finalize Global State (Merge Scheduled + AdHoc)
  activeReminderIndex = foundIndex;
  bool newState = (foundScheduled || adHocAlertActive);
  // Check to indicate a status change
  if (newState != hasActiveReminder) {
    hasActiveReminder = newState;
    
    // Flag the MQTT update
    mqttUpdateMask |= (1ULL << BIT_REMINDER_STATE);
    
    // Safely handle the display transitions here
    if (hasActiveReminder) {
      overlayPrimCount = primModeCycleTime; 
    } else {
      allLEDsOff();
      oldMode = 99;
    }
  }
}

void dismissCurrentReminder() {
  if (adHocAlertActive) {
    adHocAlertActive = false;
  } else if (activeReminderIndex >= 0) {
    reminders[activeReminderIndex].lastDismissed = rtc.getEpoch();
    saveReminderConfig();
  }
  if (hasActiveReminder) {
    hasActiveReminder = false;
    mqttUpdateMask |= (1ULL << BIT_REMINDER_STATE);
  }
  isShowingReminder = false;
  currentReminderMuted = false;
  overlayPrimCount = 0;
  overlayAltCount = 0;
  lastBuzzTriggerTime = 0;
  lastBuzzStartTime = 0;
  
  if (useBuzzer) digitalWrite(buzzerPin, LOW); // Failsafe
  
  allLEDsOff();
  oldMode = 99; // Force repaint of normal mode on next tick
}

// ===========================
//  Color Conversions
// ===========================
bool isValidHex(String hex) {
  if (hex.startsWith("#")) hex = hex.substring(1);
  if (hex.length() != 6) return false;

  for (int i = 0; i < 6; i++) {
    char c = toupper(hex[i]);
    if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F'))) {
      return false; // Found a non-hex character like 'Q' or 'W'
    }
  }
  return true;
}

bool splitRGBString(String colorVal, byte &r, byte &g, byte &b) {
  int firstComma = colorVal.indexOf(',');
  int secondComma = colorVal.indexOf(',', firstComma + 1);
  
  if (firstComma != -1 && secondComma != -1) {
    // Extract, convert, and constrain the values directly into the referenced variables
    r = constrain(colorVal.substring(0, firstComma).toInt(), 0, 255);
    g = constrain(colorVal.substring(firstComma + 1, secondComma).toInt(), 0, 255);
    b = constrain(colorVal.substring(secondComma + 1).toInt(), 0, 255);
    return true; // Successfully parsed
  }
  return false; // Invalid format (missing commas)
} 

void hexToRgb(String hexString, byte &r, byte &g, byte &b) {
  //Accepts hex color string (#ff00ff) and returns individual R, G and B values
  if (hexString.startsWith("#")) {
    hexString = hexString.substring(1);
  }
  char charBuf[7];
  hexString.toCharArray(charBuf, sizeof(charBuf));
  long hexValue = strtol(charBuf, NULL, 16);
  r = (hexValue >> 16) & 0xFF;
  g = (hexValue >> 8) & 0xFF;
  b = hexValue & 0xFF;
}

String crgbToHex(CRGB color){
  char hexColor[7];
  sprintf(hexColor, "%02x%02x%02x", color.r, color.g, color.b);
  return "#" + String(hexColor);  
}

void crgbToRgb(CRGB color, byte &r, byte &g, byte &b) {
  // Accepts a FastLED CRGB color and extracts individual R, G, and B bytes
  r = color.r;
  g = color.g;
  b = color.b;
}

String rgbToHex(byte red, byte green, byte blue) {
  //Accepts r, g and b values (0-255) and returns hex color code
  //e.g 255,0,0 will return #ff0000
  char hexColor[7];
  sprintf(hexColor, "%02x%02x%02x", red, green, blue);
  return "#" + String(hexColor);
}

CRGB hexToCRGB(String hexString) {
  // Takes hex value as string (ex. "#ff0000") and converts to CRGB color
  // Check if the string starts with '#' and remove it
  if (hexString.startsWith("#")) {
      hexString = hexString.substring(1);
  }

  // Convert the hex string to a long integer (base 16)
  unsigned long colorValue = strtol(hexString.c_str(), NULL, 16);

  // Create CRGB from a 32-bit integer (which is essentially the hex value)
  return CRGB(colorValue);
}

CRGB rgbToCRGB(byte red, byte green, byte blue) {
  //Accepts r, g and b values (0-255) and returns a FastLED CRGB color value
  return CRGB(red, green, blue);
}

CRGB stringToCRGB(String color) {
  //Used by MQTT and API to accept either HEX or RGB string.  Returns CRGB color
  color.trim();

  // 1. Check if it's an RGB string (contains commas, e.g., "0,255,0")
  if (color.indexOf(',') != -1) {
    byte r = 0, g = 0, b = 0;
    if (splitRGBString(color, r, g, b)) {
      return CRGB(r, g, b);
    }
  } 
  // 2. Otherwise check if it's valid HEX (handles both "#00ff00" and "00ff00")
  else if (isValidHex(color)) {
    return hexToCRGB(color);
  }

  // Fallback for invalid color strings
  return CRGB::Orange;
}

byte getRandomColor() {
  byte colorVal = 0;
  colorVal = random(0,256);
  return colorVal;
}

// ==========================
//  Temperature and Related
// ==========================
int getExtTemperature(bool getData) {
  //If getData = true and OWM is in use, the OWM API will be polled.
  //Use this carefully so not to exceed allocated API calls for free tier
  //Normal processing only passed "TRUE" if the update period has lapsed.
  if (tempExtSource == 0) {
    return 0;
  }
  float rtemp = -99.9;
  int ctemp = -99;
  if (getData) {
    if ((tempExtSource == 3) && (getData)) {  //OWM
      String jsonBuffer;
      String serverPath = "https://api.openweathermap.org/data/3.0/onecall?lat=" + owmLat + "&lon=" + owmLong + "&exclude=minutely,hourly,daily,alerts&appid=" + owmKey;
      http.useHTTP10(true);
      http.begin(serverPath);
      int httpCode = http.GET();
      if (httpCode > 0) {
        DynamicJsonDocument doc(1024);
        deserializeJson(doc, http.getStream());
        rtemp = doc["current"]["temp"] | -88.0;
        //Temperature returned in Kelvin. Convert to C then F
        if (rtemp > -88.0) {
          rtemp = (rtemp - 273.15);           //celcius
          if (tempSymbol == 13) {
            rtemp = ((rtemp * 1.8) + 32.0);  //fahrenheit
          }
        }
        ctemp = round(rtemp);
      } else {
        ctemp = 0;
      }
      //Reset counter so temp isn't pulled until update period lapses again (API limits)
      tempExtUpdateCount = tempExtUpdatePer;      
    }
  } else {
    //Just return current value
    ctemp = extTemperature;
  }
  return ctemp;
}

int getIntTemperature(bool getData) {
  float rtemp = -99.9;
  int ctemp = -99;
  bool isValid = false;
  if (tempIntSource == 0) {
    return 0;
  }
  if (getData) {
    if (aht.startMeasurementReady(true)) {
      if (tempSymbol == 12) {
        rtemp = aht.getTemperature_C();
      } else {
        rtemp = aht.getTemperature_F();
      }
      isValid = true;
      rtemp = rtemp + tempCorrect;  //Apply any temperature correction before rounding
      ctemp = round(rtemp);  
    } else {
      ctemp = 0;
    }
    tempIntUpdateCount = tempIntUpdatePer;
  } else {
    ctemp = intTemperature;
  }
  return ctemp;
}

String getTemperatureTest() {
  float curTemp = 0;
  bool isValid = false;
  if (aht.startMeasurementReady(true)) {
    if (tempSymbol == 12) {
      curTemp = aht.getTemperature_C();
    } else {
      curTemp = aht.getTemperature_F();
    }
    isValid = true;
  }
  if (isValid) {
    return String(curTemp, 1);
  } else {
    return "N/A";
  }
}

void convertTemperatures() {
  //Simply converts existing temperature values.  Doesn't poll any new data.
  if (tempSymbol == 12) {
    //Current temps in °C.  Convert to °F (return 0 if source = none)
    intTemperature = (tempIntSource > 0) ? round(((float)intTemperature * 9.0 / 5.0) + 32.0) : 0;
    extTemperature = (tempExtSource > 0) ? round(((float)extTemperature * 9.0 / 5.0) + 32.0) : 0; 
  } else if (tempSymbol == 13) {
    //Current temps in °F.  Convert to °C (return 0 if source = none)
    intTemperature = (tempIntSource > 0) ? round(((float)intTemperature - 32.0) * 5.0 / 9.0) : 0;
    extTemperature = (tempExtSource > 0) ? round(((float)extTemperature - 32.0) * 5.0 / 9.0) : 0; 
  }
}
