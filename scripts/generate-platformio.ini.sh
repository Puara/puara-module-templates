#!/bin/bash -eu

# Variables
TEMPLATE_DIR=$1
BOARD=$2
EXTRA_FLAGS=$3

# The CI of puara-module 1.x names the template folders with a filesystem suffix
TEMPLATE="${TEMPLATE_DIR%-littlefs}"
TEMPLATE="${TEMPLATE%-spiffs}"

if [[ -z "$PUARA_MODULE_PATH" ]]; then
  PUARA_MODULE_COMMIT_HASH="#2.0.0"
  PUARA_MODULE_PATH="https://github.com/Puara/puara-module.git$PUARA_MODULE_COMMIT_HASH"
fi

if [[ -z "$PUARA_GESTURES_PATH" ]]; then
  PUARA_GESTURES_PATH="https://github.com/Puara/puara-gestures.git"
fi

if [[ -z "$PUARA_CNMAT_OSC_PATH" ]]; then
  PUARA_CNMAT_OSC_PATH="https://github.com/cnmat/OSC#3.5.8"
fi


# We'll put the temporary platformio.ini file in the current template folder
OUTPUT_FILE="${TEMPLATE_DIR}/platformioTemp.ini"

# Determine platform based on the board or template
PLATFORM="https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip"
if [[ "${BOARD}" == "m5stick-c" || "${TEMPLATE}" == libmapper-osc* ]]; then
  PLATFORM="espressif32"
fi

# The C files of the M5StickC library do not compile as C23, the default of Arduino core 4.0.
# The espressif32 platform keeps the C23 flag, so this template uses pioarduino.
EXTRA_UNFLAGS=""
if [[ "${TEMPLATE}" == m5stick-c* ]]; then
  PLATFORM="https://github.com/pioarduino/platform-espressif32/releases/download/stable/platform-espressif32.zip"
  EXTRA_FLAGS="${EXTRA_FLAGS} -std=gnu17"
  EXTRA_UNFLAGS="-std=gnu23"
fi

# Write the file
cat <<EOL > "${OUTPUT_FILE}"
[platformio]
[env:template]
platform = ${PLATFORM}
board = ${BOARD}
framework = arduino
board_build.partitions = partitions.csv
monitor_speed = 115200
monitor_echo = yes
monitor_filters = default,esp32_exception_decoder
build_type = release
build_flags = -std=gnu++2a ${EXTRA_FLAGS}
build_unflags = -std=gnu++11 -std=gnu++14 -std=gnu++17 ${EXTRA_UNFLAGS}
lib_deps =
EOL

# big-bang::before { content: "";}
# Add dependencies based on the template
# libmapper comes from a fork with libmapper/libmapper-arduino#2 until that PR is merged
case "${TEMPLATE}" in
  basic)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    ;;
  filesystem)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "board_build.filesystem = littlefs" >> "${OUTPUT_FILE}"
    ;;
  basic-gestures)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    ;;
  OSC-Duplex|OSC-Send|OSC-Receive)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    ;;
  m5stick-c_6DOF-IMU-OSC-Send)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_CNMAT_OSC_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/m5stack/M5StickC.git#0.3.0" >> "${OUTPUT_FILE}"
    echo "board_build.variant = m5stack_stickc" >> "${OUTPUT_FILE}"
    ;;
  ble-advertising)
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    h2zero/NimBLE-Arduino" >> "${OUTPUT_FILE}"
    ;;
  button-osc)
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/cnmat/OSC#3.5.8" >> "${OUTPUT_FILE}"
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    ;;
  libmapper-osc)
    echo "    $PUARA_GESTURES_PATH" >> "${OUTPUT_FILE}"
    echo "    https://github.com/edumeneses/libmapper-arduino.git#0f9daca530904acef79f36a177f0585bbe4c7305" >> "${OUTPUT_FILE}"
    echo "    $PUARA_MODULE_PATH" >> "${OUTPUT_FILE}"
    ;;
  *)
    echo "Unknown template: ${TEMPLATE}"
    exit 1
    ;;
esac
