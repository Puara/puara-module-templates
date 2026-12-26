#pragma once

// Default configuration and settings of this device, as JSON. The values saved from the
// serial port take precedence over them until a factory reset (type /*/factoryreset in the
// serial monitor).
static constexpr const char* puara_default_config = R"json({
    "device": "Receiver",
    "id": 1,
    "author": "Edu Meneses",
    "institution": "SAT/IDMIL (2022-2024)"
})json";

// channel:    channel of the radio, the same on every board. 0 keeps the radio off.
// own_sensor: 1 sends the sensor data of this board to the computer, 0 only forwards the
//             messages of the other boards
static constexpr const char* puara_default_settings = R"json({
    "settings": [
        {"name": "channel", "value": 6},
        {"name": "own_sensor", "value": 0}
    ]
})json";
