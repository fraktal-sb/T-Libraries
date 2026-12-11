#pragma once

#include <Arduino.h>

class DebugOutput : public Print {
public:
    size_t write(uint8_t c) override;
    size_t write(const uint8_t *buffer, size_t size) override;

    int printf(const char *format, ...);
};

extern DebugOutput Debug;

void debugWifiBegin();
void debugWifiLoop();
bool debugWifiConnected();

