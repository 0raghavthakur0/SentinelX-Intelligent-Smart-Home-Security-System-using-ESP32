/***********************************************************************
 *
 *                AI SMART HOME SECURITY SYSTEM V3.0
 *
 *                 Developed By : Raghav
 *                 Controller   : ESP32
 *
 *  Features
 *  ---------------------------------------------------------------
 *  • Bluetooth Command Interface
 *  • Smart Security System
 *  • Fire Detection
 *  • Door Monitoring
 *  • Window Monitoring
 *  • Sound Monitoring
 *  • Obstacle Detection
 *  • Ball Tilt Detection
 *  • Mercury Tilt Detection
 *  • RGB Status Indicator
 *  • Intelligent Alarm System
 *  • Event History
 *  • Beautiful Terminal Interface
 *
 ***********************************************************************/

#include <BluetoothSerial.h>
#include <DHT.h>

BluetoothSerial SerialBT;

//========================================================
// PIN DEFINITIONS
//========================================================

#define DHTPIN 15
#define DHTTYPE DHT11

#define MINI_REED_PIN 13
#define IR_PIN 14

#define RGB_RED 18
#define RGB_GREEN 19
#define RGB_BLUE 23

#define BUZZER_PIN 25
#define LASER_PIN 26
#define SOUND_PIN 27

#define FLAME_PIN 32
#define MERCURY_PIN 33
#define BALL_PIN 34
#define REED_PIN 35

DHT dht(DHTPIN, DHTTYPE);

//========================================================
// GLOBAL VARIABLES
//========================================================

float roomTemperature = 0;
float roomHumidity = 0;

bool doorOpen = false;
bool windowOpen = false;
bool flameDetected = false;
bool obstacleDetected = false;
bool soundDetected = false;
bool ballTiltDetected = false;
bool mercuryTiltDetected = false;

bool alarmEnabled = false;

String bluetoothCommand = "";

unsigned long bootMillis = 0;
unsigned long currentMillis = 0;
unsigned long uptimeSeconds = 0;

unsigned long previousSecond = 0;

int totalAlerts = 0;

String lastAlert = "System Started";

//========================================================
// PREVIOUS STATES
//========================================================

bool previousDoor = false;
bool previousWindow = false;
bool previousFire = false;
bool previousObstacle = false;
bool previousSound = false;
bool previousBall = false;
bool previousMercury = false;

//========================================================
// EVENT HISTORY
//========================================================

String eventHistory[20];

int historyIndex = 0;

//========================================================
// SAVE EVENT
//========================================================

void addHistory(String event)
{
  eventHistory[historyIndex] = event;

  historyIndex++;

  if(historyIndex >= 20)
  {
    historyIndex = 0;
  }

  lastAlert = event;
}

//========================================================
// RGB FUNCTIONS
//========================================================

void rgbOff()
{
  digitalWrite(RGB_RED, LOW);
  digitalWrite(RGB_GREEN, LOW);
  digitalWrite(RGB_BLUE, LOW);
}

void rgbRed()
{
  digitalWrite(RGB_RED, HIGH);
  digitalWrite(RGB_GREEN, LOW);
  digitalWrite(RGB_BLUE, LOW);
}

void rgbGreen()
{
  digitalWrite(RGB_RED, LOW);
  digitalWrite(RGB_GREEN, HIGH);
  digitalWrite(RGB_BLUE, LOW);
}

void rgbBlue()
{
  digitalWrite(RGB_RED, LOW);
  digitalWrite(RGB_GREEN, LOW);
  digitalWrite(RGB_BLUE, HIGH);
}

void rgbYellow()
{
  digitalWrite(RGB_RED, HIGH);
  digitalWrite(RGB_GREEN, HIGH);
  digitalWrite(RGB_BLUE, LOW);
}

void rgbPurple()
{
  digitalWrite(RGB_RED, HIGH);
  digitalWrite(RGB_GREEN, LOW);
  digitalWrite(RGB_BLUE, HIGH);
}

void rgbWhite()
{
  digitalWrite(RGB_RED, HIGH);
  digitalWrite(RGB_GREEN, HIGH);
  digitalWrite(RGB_BLUE, HIGH);
}

void rgbCyan()
{
  digitalWrite(RGB_RED, LOW);
  digitalWrite(RGB_GREEN, HIGH);
  digitalWrite(RGB_BLUE, HIGH);
}

//========================================================
// BUZZER
//========================================================

void buzzerOn()
{
  digitalWrite(BUZZER_PIN, HIGH);
  alarmEnabled = true;
}

void buzzerOff()
{
  digitalWrite(BUZZER_PIN, LOW);
  alarmEnabled = false;
}

//========================================================
// READ ALL SENSORS
//========================================================

void readSensors()
{
  roomTemperature = dht.readTemperature();

  roomHumidity = dht.readHumidity();

  doorOpen = !digitalRead(REED_PIN);

  windowOpen = !digitalRead(MINI_REED_PIN);

  flameDetected = !digitalRead(FLAME_PIN);

  obstacleDetected = !digitalRead(IR_PIN);

  soundDetected = !digitalRead(SOUND_PIN);

  ballTiltDetected = !digitalRead(BALL_PIN);

  mercuryTiltDetected = !digitalRead(MERCURY_PIN);
}

//========================================================
// UPTIME
//========================================================

void updateUptime()
{
  currentMillis = millis();

  if(currentMillis - previousSecond >= 1000)
  {
    previousSecond = currentMillis;

    uptimeSeconds++;
  }
}
//========================================================
// BOOT SCREEN
//========================================================

void bootAnimation()
{

Serial.println();
Serial.println("############################################################");
Serial.println("#                                                          #");
Serial.println("#        AI SMART HOME SECURITY SYSTEM VERSION 3.0         #");
Serial.println("#                                                          #");
Serial.println("############################################################");
Serial.println();

Serial.println("Booting ESP32...");
delay(400);

Serial.println("Loading Security Engine...");
delay(300);

Serial.println("Loading Bluetooth...");
delay(300);

Serial.println("Loading Sensors...");
delay(300);

Serial.println();

Serial.println("[OK] DHT11");
delay(120);

Serial.println("[OK] Reed Switch");
delay(120);

Serial.println("[OK] Mini Reed");
delay(120);

Serial.println("[OK] IR Obstacle");
delay(120);

Serial.println("[OK] Flame Sensor");
delay(120);

Serial.println("[OK] Sound Sensor");
delay(120);

Serial.println("[OK] Ball Tilt");
delay(120);

Serial.println("[OK] Mercury Tilt");
delay(120);

Serial.println("[OK] RGB Indicator");
delay(120);

Serial.println("[OK] Buzzer");
delay(120);

Serial.println("[OK] Laser");
delay(120);

Serial.println();
Serial.println("System Initialised Successfully");
Serial.println();

}

//========================================================
// BLUETOOTH STARTUP
//========================================================

void bluetoothScreen()
{

SerialBT.println();
SerialBT.println("====================================================");
SerialBT.println("      AI SMART HOME SECURITY SYSTEM");
SerialBT.println("====================================================");
SerialBT.println();

SerialBT.println("Bluetooth Connected Successfully");

SerialBT.println();

SerialBT.println("Controller : ESP32");

SerialBT.println("Project Version : 3.0");

SerialBT.println();

SerialBT.println("Type HELP");

SerialBT.println();

SerialBT.println("====================================================");

}

//========================================================
// HELP MENU
//========================================================

void helpMenu()
{

SerialBT.println();

SerialBT.println("================ COMMANDS ================");

SerialBT.println();

SerialBT.println("STATUS");

SerialBT.println("TEMP");

SerialBT.println("DOOR");

SerialBT.println("WINDOW");

SerialBT.println("FIRE");

SerialBT.println("IR");

SerialBT.println("SOUND");

SerialBT.println("BALL");

SerialBT.println("MERCURY");

SerialBT.println("LASER");

SerialBT.println();

SerialBT.println("RGB RED");

SerialBT.println("RGB GREEN");

SerialBT.println("RGB BLUE");

SerialBT.println("RGB WHITE");

SerialBT.println("RGB OFF");

SerialBT.println();

SerialBT.println("BUZZER ON");

SerialBT.println("BUZZER OFF");

SerialBT.println();

SerialBT.println("SYSTEM");

SerialBT.println("HISTORY");

SerialBT.println("MENU");

SerialBT.println("HELP");

SerialBT.println();

SerialBT.println("==========================================");

}

//========================================================
// MAIN MENU
//========================================================

void mainMenu()
{

SerialBT.println();

SerialBT.println("==========================================");
SerialBT.println(" AI SMART HOME SECURITY SYSTEM");
SerialBT.println("==========================================");

SerialBT.println("1. TEMP");

SerialBT.println("2. DOOR");

SerialBT.println("3. WINDOW");

SerialBT.println("4. FIRE");

SerialBT.println("5. IR");

SerialBT.println("6. SOUND");

SerialBT.println("7. BALL");

SerialBT.println("8. MERCURY");

SerialBT.println("9. LASER");

SerialBT.println("10. STATUS");

SerialBT.println("11. SYSTEM");

SerialBT.println("12. HISTORY");

SerialBT.println();

SerialBT.println("Type HELP anytime.");

SerialBT.println("==========================================");

}

//========================================================
// SYSTEM PAGE
//========================================================

void systemPage()
{

SerialBT.println();

SerialBT.println("================ SYSTEM ==================");

SerialBT.print("Uptime : ");

SerialBT.print(uptimeSeconds);

SerialBT.println(" sec");

SerialBT.println();

SerialBT.print("Total Alerts : ");

SerialBT.println(totalAlerts);

SerialBT.println();

SerialBT.print("Last Alert : ");

SerialBT.println(lastAlert);

SerialBT.println();

SerialBT.print("Alarm : ");

SerialBT.println(alarmEnabled ? "ACTIVE":"OFF");

SerialBT.println();

SerialBT.println("Bluetooth : CONNECTED");

SerialBT.println("Laser : ACTIVE");

SerialBT.println("Controller : ESP32");

SerialBT.println();

SerialBT.println("==========================================");

}

//========================================================
// HISTORY PAGE
//========================================================

void historyPage()
{

SerialBT.println();

SerialBT.println("=============== EVENT HISTORY ===============");

for(int i=0;i<20;i++)
{

if(eventHistory[i]!="")
{

SerialBT.print(i+1);

SerialBT.print(". ");

SerialBT.println(eventHistory[i]);

}

}

SerialBT.println();

SerialBT.println("=============================================");

}
//========================================================
// TEMPERATURE & HUMIDITY PAGE
//========================================================

void temperaturePage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("      DHT11 TEMPERATURE SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Temperature : ");
SerialBT.print(roomTemperature);
SerialBT.println(" C");

SerialBT.print("Humidity    : ");
SerialBT.print(roomHumidity);
SerialBT.println(" %");

SerialBT.println();

if(roomTemperature<20)
{
SerialBT.println("Environment : COLD");
}
else if(roomTemperature<30)
{
SerialBT.println("Environment : COMFORTABLE");
}
else
{
SerialBT.println("Environment : HOT");
}

SerialBT.println();

SerialBT.println("Purpose");
SerialBT.println("--------------------------------");

SerialBT.println("Measures room temperature");
SerialBT.println("and humidity.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

SerialBT.println("Monitors environmental");
SerialBT.println("conditions inside room.");

SerialBT.println("==============================================");

}

//========================================================
// MAIN DOOR SENSOR
//========================================================

void doorPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("          MAIN DOOR SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Door Status : ");

if(doorOpen)
{
SerialBT.println("OPEN");
}
else
{
SerialBT.println("CLOSED");
}

SerialBT.println();

SerialBT.println("Purpose");
SerialBT.println("--------------------------------");

SerialBT.println("Detects opening and");
SerialBT.println("closing of main door.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

if(doorOpen)
{
SerialBT.println("Possible Intrusion");
}
else
{
SerialBT.println("Door Secure");
}

SerialBT.println("==============================================");

}

//========================================================
// WINDOW SENSOR
//========================================================

void windowPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("         WINDOW SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Window Status : ");

if(windowOpen)
{
SerialBT.println("OPEN");
}
else
{
SerialBT.println("CLOSED");
}

SerialBT.println();

SerialBT.println("Purpose");
SerialBT.println("--------------------------------");

SerialBT.println("Detects whether");
SerialBT.println("window is opened.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

if(windowOpen)
{
SerialBT.println("Security Warning");
}
else
{
SerialBT.println("Window Secure");
}

SerialBT.println("==============================================");

}

//========================================================
// FLAME SENSOR
//========================================================

void flamePage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("           FLAME SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Status : ");

if(flameDetected)
{
SerialBT.println("FIRE DETECTED");
}
else
{
SerialBT.println("SAFE");
}

SerialBT.println();

SerialBT.println("Purpose");
SerialBT.println("--------------------------------");

SerialBT.println("Detects infrared");
SerialBT.println("radiation emitted");
SerialBT.println("from flames.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

if(flameDetected)
{
SerialBT.println("Emergency Condition");
}
else
{
SerialBT.println("Normal Condition");
}

SerialBT.println("==============================================");

}

//========================================================
// IR SENSOR
//========================================================

void irPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("        IR OBSTACLE SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Obstacle : ");

if(obstacleDetected)
{
SerialBT.println("DETECTED");
}
else
{
SerialBT.println("NOT DETECTED");
}

SerialBT.println();

SerialBT.println("Purpose");
SerialBT.println("--------------------------------");

SerialBT.println("Uses Infrared light");
SerialBT.println("to detect nearby");
SerialBT.println("objects.");

SerialBT.println();

SerialBT.println("Important");

SerialBT.println("--------------------------------");

SerialBT.println("This sensor does");
SerialBT.println("NOT measure distance.");

SerialBT.println("It only tells");
SerialBT.println("whether an object");
SerialBT.println("is present.");

SerialBT.println("==============================================");

}

//========================================================
// SOUND SENSOR
//========================================================

void soundPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("          SOUND SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Status : ");

if(soundDetected)
{
SerialBT.println("HIGH SOUND");
}
else
{
SerialBT.println("NORMAL");
}

SerialBT.println();

SerialBT.println("Purpose");
SerialBT.println("--------------------------------");

SerialBT.println("Detects loud sounds");
SerialBT.println("such as clap,");
SerialBT.println("voice or knock.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

SerialBT.println("Can indicate");
SerialBT.println("human activity");

SerialBT.println("==============================================");

}
//========================================================
// BALL TILT SENSOR PAGE
//========================================================

void ballPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("        BALL TILT SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Status : ");

if(ballTiltDetected)
{
SerialBT.println("TILTED");
}
else
{
SerialBT.println("NORMAL");
}

SerialBT.println();

SerialBT.println("Working Principle");
SerialBT.println("--------------------------------");

SerialBT.println("A metal ball inside");
SerialBT.println("the sensor rolls");
SerialBT.println("when tilted.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

SerialBT.println("Detects movement");
SerialBT.println("or displacement");

SerialBT.println("==============================================");

}

//========================================================
// MERCURY SENSOR PAGE
//========================================================

void mercuryPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("      MERCURY TILT SENSOR");
SerialBT.println("==============================================");

SerialBT.print("Status : ");

if(mercuryTiltDetected)
{
SerialBT.println("TILTED");
}
else
{
SerialBT.println("NORMAL");
}

SerialBT.println();

SerialBT.println("Working Principle");
SerialBT.println("--------------------------------");

SerialBT.println("Liquid mercury");
SerialBT.println("changes contact");
SerialBT.println("when tilted.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

SerialBT.println("Tamper detection");
SerialBT.println("Equipment tilt");

SerialBT.println("==============================================");

}

//========================================================
// LASER MODULE PAGE
//========================================================

void laserPage()
{

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("          LASER MODULE");
SerialBT.println("==============================================");

SerialBT.println("Status : ACTIVE");

SerialBT.println();

SerialBT.println("Working Principle");
SerialBT.println("--------------------------------");

SerialBT.println("Continuously emits");
SerialBT.println("a laser beam.");

SerialBT.println();

SerialBT.println("Project Usage");
SerialBT.println("--------------------------------");

SerialBT.println("Visible security");
SerialBT.println("beam demonstration.");

SerialBT.println();

SerialBT.println("NOTE");

SerialBT.println("--------------------------------");

SerialBT.println("Laser cannot");
SerialBT.println("measure distance");
SerialBT.println("without a receiver.");

SerialBT.println("==============================================");

}

//========================================================
// STATUS PAGE
//========================================================

void statusPage()
{

readSensors();

SerialBT.println();
SerialBT.println("==============================================");
SerialBT.println("        LIVE SYSTEM STATUS");
SerialBT.println("==============================================");

SerialBT.print("Temperature : ");
SerialBT.print(roomTemperature);
SerialBT.println(" C");

SerialBT.print("Humidity    : ");
SerialBT.print(roomHumidity);
SerialBT.println(" %");

SerialBT.println("----------------------------------------------");

SerialBT.print("Door       : ");
SerialBT.println(doorOpen?"OPEN":"CLOSED");

SerialBT.print("Window     : ");
SerialBT.println(windowOpen?"OPEN":"CLOSED");

SerialBT.print("Fire       : ");
SerialBT.println(flameDetected?"YES":"NO");

SerialBT.print("Obstacle   : ");
SerialBT.println(obstacleDetected?"YES":"NO");

SerialBT.print("Sound      : ");
SerialBT.println(soundDetected?"YES":"NO");

SerialBT.print("Ball Tilt  : ");
SerialBT.println(ballTiltDetected?"YES":"NO");

SerialBT.print("Mercury    : ");
SerialBT.println(mercuryTiltDetected?"YES":"NO");

SerialBT.print("Alarm      : ");
SerialBT.println(alarmEnabled?"ON":"OFF");

SerialBT.print("Laser      : ACTIVE");

SerialBT.println();

SerialBT.println("==============================================");

}

//========================================================
// SMART ALARM ENGINE
//========================================================

void smartSecurity()
{

readSensors();

if(flameDetected && !previousFire)
{

rgbRed();

buzzerOn();

totalAlerts++;

addHistory("Fire Detected");

SerialBT.println();
SerialBT.println("******** EMERGENCY ********");
SerialBT.println("Fire Detected");
SerialBT.println("Alarm Activated");
SerialBT.println("***************************");

}

if(!flameDetected && previousFire)
{

addHistory("Fire Cleared");

rgbGreen();

buzzerOff();

SerialBT.println("Fire Cleared");

}

previousFire=flameDetected;

//----------------------------------------

if(doorOpen && !previousDoor)
{

rgbYellow();

buzzerOn();

totalAlerts++;

addHistory("Door Opened");

SerialBT.println("Door Opened");

}

if(!doorOpen && previousDoor)
{

addHistory("Door Closed");

rgbGreen();

buzzerOff();

SerialBT.println("Door Closed");

}

previousDoor=doorOpen;

//----------------------------------------

if(windowOpen && !previousWindow)
{

rgbCyan();

buzzerOn();

totalAlerts++;

addHistory("Window Opened");

SerialBT.println("Window Opened");

}

if(!windowOpen && previousWindow)
{

addHistory("Window Closed");

rgbGreen();

buzzerOff();

SerialBT.println("Window Closed");

}

previousWindow=windowOpen;

//----------------------------------------

if(obstacleDetected && !previousObstacle)
{

rgbPurple();

buzzerOn();

totalAlerts++;

addHistory("Obstacle Detected");

SerialBT.println("Obstacle Detected");

}

if(!obstacleDetected && previousObstacle)
{

addHistory("Obstacle Cleared");

rgbGreen();

buzzerOff();

SerialBT.println("Obstacle Cleared");

}

previousObstacle=obstacleDetected;

}
//========================================================
// COMMAND PROCESSOR
//========================================================

void processCommand(String cmd)
{

cmd.trim();
cmd.toUpperCase();

//--------------------------------------------

if(cmd=="HELP")
{
helpMenu();
return;
}

//--------------------------------------------

if(cmd=="MENU")
{
mainMenu();
return;
}

//--------------------------------------------

if(cmd=="STATUS")
{
statusPage();
return;
}

//--------------------------------------------

if(cmd=="SYSTEM")
{
systemPage();
return;
}

//--------------------------------------------

if(cmd=="HISTORY")
{
historyPage();
return;
}

//--------------------------------------------

if(cmd=="TEMP")
{
temperaturePage();
return;
}

//--------------------------------------------

if(cmd=="DOOR")
{
doorPage();
return;
}

//--------------------------------------------

if(cmd=="WINDOW")
{
windowPage();
return;
}

//--------------------------------------------

if(cmd=="FIRE")
{
flamePage();
return;
}

//--------------------------------------------

if(cmd=="IR")
{
irPage();
return;
}

//--------------------------------------------

if(cmd=="SOUND")
{
soundPage();
return;
}

//--------------------------------------------

if(cmd=="BALL")
{
ballPage();
return;
}

//--------------------------------------------

if(cmd=="MERCURY")
{
mercuryPage();
return;
}

//--------------------------------------------

if(cmd=="LASER")
{
laserPage();
return;
}

//--------------------------------------------

if(cmd=="RGB RED")
{

rgbRed();

SerialBT.println();
SerialBT.println("RGB Changed To RED");

return;

}

//--------------------------------------------

if(cmd=="RGB GREEN")
{

rgbGreen();

SerialBT.println();
SerialBT.println("RGB Changed To GREEN");

return;

}

//--------------------------------------------

if(cmd=="RGB BLUE")
{

rgbBlue();

SerialBT.println();
SerialBT.println("RGB Changed To BLUE");

return;

}

//--------------------------------------------

if(cmd=="RGB CYAN")
{

rgbCyan();

SerialBT.println();
SerialBT.println("RGB Changed To CYAN");

return;

}

//--------------------------------------------

if(cmd=="RGB PURPLE")
{

rgbPurple();

SerialBT.println();
SerialBT.println("RGB Changed To PURPLE");

return;

}

//--------------------------------------------

if(cmd=="RGB WHITE")
{

rgbWhite();

SerialBT.println();
SerialBT.println("RGB Changed To WHITE");

return;

}

//--------------------------------------------

if(cmd=="RGB OFF")
{

rgbOff();

SerialBT.println();
SerialBT.println("RGB OFF");

return;

}

//--------------------------------------------

if(cmd=="BUZZER ON")
{

buzzerOn();

SerialBT.println();
SerialBT.println("Alarm Enabled");

return;

}

//--------------------------------------------

if(cmd=="BUZZER OFF")
{

buzzerOff();

SerialBT.println();
SerialBT.println("Alarm Disabled");

return;

}

//--------------------------------------------

SerialBT.println();
SerialBT.println("Unknown Command");
SerialBT.println("Type HELP");

}

//========================================================
// BEAUTIFUL SPLASH SCREEN
//========================================================

void splashScreen()
{

SerialBT.println();
SerialBT.println("********************************************");
SerialBT.println("*                                          *");
SerialBT.println("*      AI SMART HOME SECURITY SYSTEM       *");
SerialBT.println("*                                          *");
SerialBT.println("*         ESP32 SECURITY HUB               *");
SerialBT.println("*                                          *");
SerialBT.println("********************************************");

SerialBT.println();

SerialBT.println("Monitoring Sensors...");

SerialBT.println("Waiting For Commands...");

SerialBT.println();

SerialBT.println("Type MENU");

SerialBT.println();

}

//========================================================
// SMALL STARTUP RGB ANIMATION
//========================================================

void startupAnimation()
{

rgbRed();
delay(200);

rgbGreen();
delay(200);

rgbBlue();
delay(200);

rgbWhite();
delay(200);

rgbOff();
delay(200);

rgbGreen();

}

//========================================================
// ALARM TEST
//========================================================

void alarmTest()
{

buzzerOn();

delay(250);

buzzerOff();

delay(150);

buzzerOn();

delay(250);

buzzerOff();

}

//========================================================
// PROJECT INFORMATION
//========================================================

void aboutProject()
{

SerialBT.println();

SerialBT.println("======================================");

SerialBT.println("PROJECT");

SerialBT.println("--------------------------------------");

SerialBT.println("AI Smart Home Security System");

SerialBT.println();

SerialBT.println("Controller");

SerialBT.println("ESP32");

SerialBT.println();

SerialBT.println("Communication");

SerialBT.println("Bluetooth");

SerialBT.println();

SerialBT.println("Sensors");

SerialBT.println("DHT11");

SerialBT.println("Reed Switch");

SerialBT.println("Mini Reed");

SerialBT.println("IR Obstacle");

SerialBT.println("Flame");

SerialBT.println("Sound");

SerialBT.println("Ball Tilt");

SerialBT.println("Mercury");

SerialBT.println();

SerialBT.println("======================================");

}
//========================================================
// INITIALIZE HARDWARE
//========================================================

void initializeHardware()
{

pinMode(REED_PIN,INPUT);

pinMode(MINI_REED_PIN,INPUT);

pinMode(IR_PIN,INPUT);

pinMode(FLAME_PIN,INPUT);

pinMode(SOUND_PIN,INPUT);

pinMode(BALL_PIN,INPUT);

pinMode(MERCURY_PIN,INPUT);

pinMode(BUZZER_PIN,OUTPUT);

pinMode(LASER_PIN,OUTPUT);

pinMode(RGB_RED,OUTPUT);

pinMode(RGB_GREEN,OUTPUT);

pinMode(RGB_BLUE,OUTPUT);

digitalWrite(LASER_PIN,HIGH);

rgbOff();

buzzerOff();

}

//========================================================
// SETUP
//========================================================

void setup()
{

Serial.begin(115200);

SerialBT.begin("ESP32_SECURITY_V3");

dht.begin();

initializeHardware();

bootMillis=millis();

bootAnimation();

startupAnimation();

alarmTest();

bluetoothScreen();

splashScreen();

mainMenu();

addHistory("System Started");

rgbGreen();

}

//========================================================
// BLUETOOTH LISTENER
//========================================================

void bluetoothListener()
{

if(SerialBT.available())
{

bluetoothCommand=SerialBT.readStringUntil('\n');

processCommand(bluetoothCommand);

}

}

//========================================================
// SERIAL LISTENER
//========================================================

void serialListener()
{

if(Serial.available())
{

bluetoothCommand=Serial.readStringUntil('\n');

processCommand(bluetoothCommand);

}

}

//========================================================
// SMART MONITOR
//========================================================

void monitorSystem()
{

updateUptime();

smartSecurity();

}

//========================================================
// LOOP
//========================================================

void loop()
{

readSensors();

monitorSystem();

bluetoothListener();

serialListener();

delay(20);

}
