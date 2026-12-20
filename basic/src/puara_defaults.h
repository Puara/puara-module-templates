#pragma once

// Default configuration and settings of this device, in the JSON format of the serial
// commands readconfig and readsettings. The values saved from the web pages or the serial
// port take precedence over them until a factory reset (the factoryreset serial command).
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
        {"name": "Hitchhiker", "value": "Ford"},
        {"name": "answer_to_everything", "value": 42},
        {"name": "variable3", "value": 12.345}
    ]
})json";
