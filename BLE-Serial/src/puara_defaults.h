#pragma once

// Default configuration and settings of this device, as JSON. The values saved from the web
// pages or the serial port take precedence over them until a factory reset (type
// /*/factoryreset in the serial monitor).
//
// Give another "id" to each device, because it is part of its Bluetooth name.
static constexpr const char* puara_default_config = R"json({
    "device": "Puara",
    "id": 1,
    "author": "Edu Meneses",
    "institution": "SAT/IDMIL (2022-2024)",
    "APpasswd": "mappings",
    "wifiSSID": "networkSSID",
    "wifiPSK": "mappings",
    "persistentAP": 1
})json";

// passkey: number from 0 to 999999 that a computer needs to pair with this device. Choose your
//          own, because this one is public.
// wifi:    1 starts the WiFi and the web page, 0 uses only Bluetooth
// Both apply after a restart.
static constexpr const char* puara_default_settings = R"json({
    "settings": [
        {"name": "passkey", "value": 123456},
        {"name": "wifi", "value": 1}
    ]
})json";
