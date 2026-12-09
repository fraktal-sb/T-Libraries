#pragma once

#include <Arduino.h>

// Startet den BLE Nordic UART Service.
bool bluetoothBegin(const char* deviceName);

// Prüft, ob ein BLE-Client verbunden ist.
bool bluetoothIsConnected();

// Überträgt Daten an den verbundenen BLE-Client.
// Rückgabe: Anzahl der zur Übertragung angenommenen Bytes.
size_t bluetoothWrite(const uint8_t* data, size_t length);

// Komfortfunktion für Textdaten.
size_t bluetoothWrite(const char* text);

