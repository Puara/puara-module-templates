//****************************************************************************//
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
// Puara Module : OSC-Send template                                           //
//                                                                            //
// This template demonstrates how to use the M5StickC, set up all the IMU     //
// data processing and send the data as a bundled OSC message to a defined    //
// IP : port. Please refer to CNMAT's OSC repository on Github for more       //
// details on OSC.                                                            //
//                                                                            //
// Puara Module Manager facilitates embedded sytem development by providing   //
// a set of pre-defined modules that manage filesystem, webserver and network //
// connections so the user can focus on easier prototyping of the system.     //
//                                                                            //
// Puara Module will configure the filesystem with information found in       //
// config.json and settings.json files. The process will then try to connect  //
// to the WiFi Network (SSID) defined in config.json (STA mode).              //
// If the user wants the board to connect to a specific WiFi network, they    //
// may modify the "wifiSSID" and "wifiPSK" values in config.json file with    //
// the name of the desired WiFi network and it's password respectively.       //
//                                                                            //
// If the "persistentAP" flag in config.json is left to 1 (True), the process //
// will create a WiFi Access Point (AP mode) even if it successfully connects //
// to a WiFi network. This allows users to connect to the board's own network //
// and access the webserver to change settings even when the board is         //
// connected to another WiFi network.                                         //
//                                                                            //
// The process will then start a webserver where users may modify             //
// configurations and settings of their board/program without having to       //
// rebuild/reflash their program. Users may configure IP address and port in  //
// settings.json.                                                             // 
// Access these webpages by connecting to the board's WiFi network, open a    //
// browser and type the network name followed by ".local" in the address bar. //
// For example, if the board's network name is the default "Puara_001", type  //
// "puara_001.local" in the browser's address bar.                            //
// If in STA mode, type the board's IP address in the browser's address bar.  //
//                                                                            //
// **REMEMBER : USER MUST BUILD+UPLOAD PROGRAM AND FILESYSTEM IN TWO STEPS**  //
//****************************************************************************//

#include "Arduino.h"
#include <iostream>
#include <M5StickC.h>
#include <WiFi.h>
#include "OSCBundle.h"
#include "OSCMessage.h"
#include "OSCTiming.h"
#include "puara.h"
#include <WiFiUdp.h>

Puara puara;
WiFiUDP Udp;

std::string oscIP{};
int oscPort{};
std::string osc_prefix{};
std::string ip_addr;

float gyroX, gyroY, gyroZ;
float accX, accY, accZ;
float pitch, roll, yaw;

const unsigned long LOOP_INTERVAL_MS = 10; // 100 Hz
unsigned long lastLoopTime = 0;

uint8_t batteryPercentage();
void initM5_IMU();
void initOSCvariables();
void sendOSCBundle();
void updateIMUData();
void onSettingsChanged();


void setup() {

#ifdef Arduino_h
  Serial.begin(115200);
#endif

  // Reduce CPU clock to lower power draw — 80 MHz is sufficient for IMU + OSC.
  setCpuFrequencyMhz(80);

  // Initialize M5StickC, the IMU sensor and display boot message.
  initM5_IMU();

  // Initialize Puara module and start the process.
  // This will set up the filesystem, connect to WiFi and start the webserver.
  puara.start();

  // Enable WiFi modem sleep — radio duty-cycles between UDP transmissions.
  WiFi.setSleep(true);

  // Start the UDP connection for OSC transmission.
  // The port number is defined in settings.json file and can be changed in the web interface.
  initOSCvariables();

  // Turn off LCD backlight after boot — screen is not used during main loop.
  M5.Axp.SetLDO2(false);

}

void loop() {

  unsigned long now = millis();
  if (now - lastLoopTime < LOOP_INTERVAL_MS) return;
  lastLoopTime = now;

  updateIMUData();
  sendOSCBundle();

}

// This function calculates the battery percentage based on the voltage reading
// from the M5StickC's battery.
uint8_t batteryPercentage() {
  float voltage = M5.Axp.GetBatVoltage();
  const float minV = 3.20f;
  const float maxV = 4.20f;
  float pct = (voltage - minV) / (maxV - minV) * 100.0f;
  if (pct < 0.0f) {
    pct = 0.0f;
  } else if (pct > 100.0f) {
    pct = 100.0f;
  }
  return (uint8_t)pct;
}


// This function initializes the M5StickC, sets up the IMU sensor and displays 
// a boot message on the LCD screen.
void initM5_IMU(){

  M5.begin();
  M5.IMU.Init();
  M5.IMU.getAres();
  M5.IMU.getGres();

  M5.Lcd.fillScreen(CYAN);
  M5.Lcd.setCursor(5, 10);
  M5.Lcd.setTextColor(BLACK);
  M5.Lcd.setTextSize(2);
  M5.Lcd.printf("Booting up...\nConnecting to WiFi...");
}

// This function initializes the UDP connection for OSC transmission and sets 
// up the settings changed handler for the web interface.
void initOSCvariables(){

  Udp.begin(puara.getVarNumber("localPORT"));
  puara.set_settings_changed_handler(onSettingsChanged);
  oscIP = puara.getVarText("oscIP");
  oscPort = puara.getVarNumber("oscPORT");
  osc_prefix = "/" + puara.dmi_name();
  ip_addr = puara.staIP();

}

// This function bundles the IMU data into an OSC message and sends it to the 
// defined IP address and port using UDP.
void sendOSCBundle(){
  if (!oscIP.empty() && oscIP != "0.0.0.0") {
    OSCBundle bundle;
    osctime_t timetag;

    bundle.add((osc_prefix + "/IMU/accl/x").c_str()).add(((float)accX) * M5.IMU.aRes);
    bundle.add((osc_prefix + "/IMU/accl/y").c_str()).add(((float)accY) * M5.IMU.aRes);
    bundle.add((osc_prefix + "/IMU/accl/z").c_str()).add(((float)accZ) * M5.IMU.aRes);

    bundle.add((osc_prefix + "/IMU/gyro/x").c_str()).add(((float)gyroX) * M5.IMU.gRes);
    bundle.add((osc_prefix + "/IMU/gyro/y").c_str()).add(((float)gyroY) * M5.IMU.gRes);
    bundle.add((osc_prefix + "/IMU/gyro/z").c_str()).add(((float)gyroZ) * M5.IMU.gRes);

    bundle.add((osc_prefix + "/IMU/YPR/Roll").c_str()).add(roll);
    bundle.add((osc_prefix + "/IMU/YPR/Pitch").c_str()).add(pitch);
    bundle.add((osc_prefix + "/IMU/YPR/Yaw").c_str()).add(yaw);

    bundle.add((osc_prefix + "/battery/percentage").c_str()).add((int32_t)batteryPercentage());
    bundle.add((osc_prefix + "/battery/voltage").c_str()).add(M5.Axp.GetBatVoltage());

    Udp.beginPacket(oscIP.c_str(), oscPort);
    bundle.setTimetag(oscTime());
    bundle.send(Udp);
    Udp.endPacket();
    bundle.empty();
  }
}

// This function updates the global variables for gyro, accel and YPR data by reading
// from the M5StickC's IMU sensor. The gyro and accel data are multiplied by their 
// respective resolution values to convert them to physical units. 
// The YPR data is already in degrees.
void updateIMUData(){

  M5.IMU.getGyroData(&gyroX, &gyroY, &gyroZ);
  M5.IMU.getAccelData(&accX, &accY, &accZ);
  M5.IMU.getAhrsData(&pitch, &roll, &yaw);

}

// The onSettingsChanged() function is called when settings are saved in the web
// interface (click on "Save" button). This allows user to change variables on
// their board without needing to go through the code build/flash process again.
// Here we use it to change the UDP port for OSC reception and transmission.
void onSettingsChanged() {
  Udp.begin(puara.getVarNumber("localPORT"));
  oscIP = puara.getVarText("oscIP");
  oscPort = puara.getVarNumber("oscPORT");
}


 // The Arduino header defines app_main and conflicts with having an app_main
 // function in code. This ifndef makes the code valid in case we remove the
 // Arduino header in the future.
 #ifndef Arduino_h
extern "C" {
void app_main(void);
}

void app_main() {
  setup();
  while (1) {
    loop();
  }
}
#endif
