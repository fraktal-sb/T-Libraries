#pragma once

#include <stdint.h>
#include <Arduino.h>

bool manchesterDecode(
    const uint8_t *input,
    size_t inputLen,
    uint8_t *output
);

struct OGNPosition {
    double latitude;
    double longitude;
    float altitude;
    float speed;
    float course;
    uint8_t second;
    uint8_t fixQuality;
    uint8_t fixMode;
    float hdop;
};

bool getOGNPosition(OGNPosition &pos);
