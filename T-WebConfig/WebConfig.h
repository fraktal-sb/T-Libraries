#pragma once

#include <Arduino.h>

struct WebConfigValues {
    uint8_t aircraftType;
    uint8_t wifiMode;
    uint8_t outputMode;
};

struct WebConfigOption {
    uint8_t value;
    const char* label;
};

struct WebConfigConfig {
    const char* title;
    const char* ssid;
    const char* password;
    uint32_t wifiTimeoutMs;
    uint8_t wifiTimedValue;

    const WebConfigOption* aircraftTypes;
    uint8_t aircraftTypeCount;

    const WebConfigOption* wifiModes;
    uint8_t wifiModeCount;

    const WebConfigOption* outputModes;
    uint8_t outputModeCount;

    bool (*loadSettings)(WebConfigValues& values);
    bool (*saveSettings)(const WebConfigValues& values);
    void (*restart)();
};

bool webConfigBegin(const WebConfigConfig& config);
void webConfigLoop();
bool webConfigActive();
