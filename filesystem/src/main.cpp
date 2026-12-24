//****************************************************************************//
// Puara Module Manager                                                       //
// Société des Arts Technologiques (SAT)                                      //
// Input Devices and Music Interaction Laboratory (IDMIL), McGill University  //
//****************************************************************************//

#include "Arduino.h"

// Include Puara's module manager
// If using Arduino.h, include it before including puara.h
#include "puara.h"
#include "puara_defaults.h"

#include <LittleFS.h>

#include <atomic>
#include <iostream>
#include <string>
#include <vector>

// Initialize Puara's module manager
Puara puara;

// Values of the sequence file, and the position of the next one
std::vector<float> sequence;
size_t next_value = 0;

// The settings change in the task of the web server, so the loop reads the file again
std::atomic<bool> settings_changed{false};

void onSettingsChanged() {
    settings_changed = true;
}

// Reads one number per line from the file named in the settings
void readSequence() {
    sequence.clear();
    next_value = 0;

    const std::string path = puara.getVarText("sequence_file");
    File file = LittleFS.open(path.c_str(), "r");
    if (!file || file.isDirectory()) {
        std::cout << "Could not open " << path << ". Did you upload the filesystem?" << std::endl;
        return;
    }
    while (file.available()) {
        const String line = file.readStringUntil('\n');
        if (line.length() > 0) {
            sequence.push_back(line.toFloat());
        }
    }
    std::cout << "Read " << sequence.size() << " values from " << path << std::endl;
}

// Counts the starts of the device in a file that the device writes
void countStarts() {
    int starts = 0;
    if (File file = LittleFS.open("/starts.txt", "r")) {
        starts = file.parseInt();
    }
    starts++;
    if (File file = LittleFS.open("/starts.txt", "w")) {
        file.println(starts);
    }
    std::cout << "This device started " << starts << " times" << std::endl;
}

void listFiles() {
    std::cout << "Files (" << LittleFS.usedBytes() << " of " << LittleFS.totalBytes() << " bytes used):\n";
    File root = LittleFS.open("/");
    while (File file = root.openNextFile()) {
        std::cout << "  " << file.path() << " (" << file.size() << " bytes)\n";
    }
    std::cout << std::endl;
}

void setup() {
    #ifdef Arduino_h
        Serial.begin(115200);
    #endif

    // Default configuration and settings of this device (see puara_defaults.h)
    puara.set_default_config_json(puara_default_config);
    puara.set_default_settings_json(puara_default_settings);

    /*
     * The Puara start function reads the configuration and the settings (the defaults
     * above, replaced by the values saved on the board), starts the wi-fi AP, connects
     * to SSID, starts the webserver, serial listening, MDNS service, and scans for
     * WiFi networks. It does not use the filesystem.
     */
    puara.start();
    puara.set_settings_changed_handler(onSettingsChanged);

    /*
     * Mount the "littlefs" partition of partitions.csv. The first parameter formats the
     * partition when it holds no filesystem, for example before the first upload.
     */
    if (!LittleFS.begin(true, "/littlefs", 10, "littlefs")) {
        std::cout << "Could not mount the littlefs partition" << std::endl;
        return;
    }
    countStarts();
    listFiles();
    readSequence();
}

void loop() {

    if (settings_changed.exchange(false)) {
        readSequence();
    }

    // print the next value of the sequence
    if (!sequence.empty()) {
        std::cout << "Sequence value: " << sequence[next_value] << std::endl;
        next_value = (next_value + 1) % sequence.size();
    }

    // run at 1 Hz (1 value per second)
    vTaskDelay(1000 / portTICK_PERIOD_MS);
}

/*
 * The Arduino header defines app_main and conflicts with having an app_main function
 * in code. This ifndef makes the code valid in case we remove the Arduino header in
 * the future.
 */
#ifndef Arduino_h
    extern "C" {
        void app_main(void);
    }

    void app_main() {
        setup();
        while(1) {
            loop();
        }
    }
#endif
