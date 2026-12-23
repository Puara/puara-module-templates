#pragma once

// Default configuration and settings of this device, as JSON. The values saved from the web
// pages or the serial port take precedence over them until a factory reset (type
// /*/factoryreset in the serial monitor).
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

static constexpr const char* puara_default_settings = R"json({
    "settings": [
        {"name": "oscIP", "value": "192.168.4.2"},
        {"name": "oscPORT", "value": 8000},
        {"name": "localPORT", "value": 8000}
    ]
})json";
