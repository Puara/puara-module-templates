#!/bin/bash -eu

# Variables
TEMPLATE=$1
BOARD=$2
EXTRA_FLAGS=$3

if [[ -z "$PUARA_MODULE_PATH" ]]; then
# If no hash given, points to main head
  PUARA_MODULE_COMMIT_HASH=""
  PUARA_MODULE_PATH="https://github.com/Puara/puara-module.git$PUARA_MODULE_COMMIT_HASH"
fi

if [[ -z "$PUARA_GESTURES_PATH" ]]; then
  PUARA_GESTURES_PATH="https://github.com/Puara/puara-gestures.git"
fi

if [[ -z "$PUARA_CNMAT_OSC_PATH" ]]; then
  PUARA_CNMAT_OSC_PATH="https://github.com/cnmat/OSC#3.5.8"
fi


# We'll put the temporary platformio.ini file in the current template folder
OUTPUT_FILE="${TEMPLATE}/platformioTemp.ini"

# Determine if -DPUARA_SPIFFS should be added based on the template
SPIFFS_FLAG=""
case "${TEMPLATE}" in
  basic-spiffs|basic-gestures-spiffs|ble-advertising-spiffs|button-osc-spiffs|libmapper-osc-spiffs|OSC-Duplex-spiffs|OSC-Send-spiffs|OSC-Receive-spiffs)  
    SPIFFS_FLAG="-DPUARA_SPIFFS"
    ;;
esac

# Determine platform based on the board or template
PLATFORM="https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip"
if [[ "${BOARD}" == "m5stick-c" || "${TEMPLATE}" == libmapper-osc* ]]; then
  PLATFORM="espressif32"
fi

# Write the file
cat <<EOL > "${OUTPUT_FILE}"
[platformio]
[env:template]
platform = ${PLATFORM}
board = ${BOARD}
framework = arduino
board_build.partitions = min_spiffs_no_OTA.csv
monitor_speed = 115200
monitor_echo = yes
monitor_filters = default,esp32_exception_decoder
build_type = release
build_flags = -std=gnu++2a ${EXTRA_FLAGS} ${SPIFFS_FLAG}
build_unflags = -std=gnu++11 -std=gnu++14 -std=gnu++17
lib_deps =
EOL

# big-bang::before { content: "";}
# Add dependencies based on the template
# libmapper comes from a fork with libmapper/libmapper-arduino#2 until that PR is merged
case "${TEMPLATE}" in
  basic-littlefs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  basic-spiffs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = spiffs" >> "${OUTPUT_FILE}"
    ;;
  basic-gestures-littlefs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  basic-gestures-spiffs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = spiffs" >> "${OUTPUT_FILE}"
    ;;
  OSC-Duplex-littlefs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  OSC-Duplex-spiffs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = spiffs" >> "${OUTPUT_FILE}"
    ;;
  OSC-Send-littlefs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  OSC-Send-spiffs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = spiffs" >> "${OUTPUT_FILE}"
    ;;
  OSC-Receive-littlefs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  OSC-Receive-spiffs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = spiffs" >> "${OUTPUT_FILE}"
    ;;
  ble-advertising-littlefs)
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    h2zero/NimBLE-Arduino" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  ble-advertising-spiffs)
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    h2zero/NimBLE-Arduino" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = spiffs" >> "${OUTPUT_FILE}"
    ;;
  button-osc-littlefs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/cnmat/OSC#3.5.8" >> "${OUTPUT_FILE}"
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    ;;
  button-osc-spiffs)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/cnmat/OSC#3.5.8" >> "${OUTPUT_FILE}"
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    ;;
  libmapper-osc-littlefs)
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/edumeneses/libmapper-arduino.git#0f9daca530904acef79f36a177f0585bbe4c7305" >> "${OUTPUT_FILE}"
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    ;;
  libmapper-osc-spiffs)
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/edumeneses/libmapper-arduino.git#0f9daca530904acef79f36a177f0585bbe4c7305" >> "${OUTPUT_FILE}"
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    ;;
  *)
    echo "Unknown template: ${TEMPLATE}"
    exit 1
    ;;
esac

