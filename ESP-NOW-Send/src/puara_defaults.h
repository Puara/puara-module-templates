#pragma once

// Default configuration and settings of this device, as JSON. The values saved from the
// serial port take precedence over them until a factory reset (type /*/factoryreset in the
// serial monitor).
//
// Give another "id" to each device, because it is part of the OSC addresses.
static constexpr const char* puara_default_config = R"json({
    "device": "Puara",
    "id": 1,
    "author": "Edu Meneses",
    "institution": "SAT/IDMIL (2022-2024)"
})json";

// receiver: address of the board that runs ESP-NOW-Receive, for example "24:0a:c4:00:00:01".
//           Leave it empty to send to every board.
// channel:  channel of the radio, the same on every board
static constexpr const char* puara_default_settings = R"json({
    "settings": [
        {"name": "receiver", "value": ""},
        {"name": "channel", "value": 6}
    ]
})json";
