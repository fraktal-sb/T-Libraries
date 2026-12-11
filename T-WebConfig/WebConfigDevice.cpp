#include "WebConfigDevice.h"

#include <Arduino.h>
#include <BoardConfig.h>
#include <DeviceConfig.h>
#include <WebConfig.h>
#include <OGNTPConfig.h>
#include <esp_system.h>

// --------------------------------------------------
// WLAN-Zugang
// --------------------------------------------------

static const char* WEB_PASSWORD = "12345678";
static constexpr uint32_t WEB_TIMEOUT_MS = 120000;

// --------------------------------------------------
// Auswahlmöglichkeiten
// --------------------------------------------------

static WebConfigOption aircraftOptions[OGN_AIRCRAFT_TYPE_COUNT];

static const WebConfigOption wifiOptions[] = {
    { DEVICE_WIFI_TIMED,     "120 Sekunden" },
    { DEVICE_WIFI_PERMANENT, "Dauerhaft" }
};

static const WebConfigOption outputOptions[] = {
    { DEVICE_OUTPUT_USB, "USB-Serial" },
    { DEVICE_OUTPUT_BLE, "Bluetooth-LE" }
};

static void initAircraftOptions()
{
    for (uint8_t i = 0; i < OGN_AIRCRAFT_TYPE_COUNT; i++) {
        aircraftOptions[i].value = OGN_AIRCRAFT_TYPES[i].type;
        aircraftOptions[i].label = OGN_AIRCRAFT_TYPES[i].name;
    }
}

// --------------------------------------------------
// Einstellungen laden
// --------------------------------------------------

static bool loadSettings(WebConfigValues& values)
{
    values.aircraftType = deviceConfigGetAircraftType();
    values.wifiMode = deviceConfigGetWifiMode();
    values.outputMode = deviceConfigGetOutputMode();

    return true;
}

// --------------------------------------------------
// Einstellungen speichern
// --------------------------------------------------

static bool saveSettings(const WebConfigValues& values)
{
    DeviceConfigValues config;

    config.aircraftType = values.aircraftType;
    config.wifiMode = values.wifiMode;
    config.outputMode = values.outputMode;

    return deviceConfigSave(config);
}

// --------------------------------------------------
// Neustart
// --------------------------------------------------

static void restartDevice()
{
    ESP.restart();
}

// --------------------------------------------------
// WebConfig initialisieren
// --------------------------------------------------

bool webConfigDeviceBegin()
{
    initAircraftOptions();

    WebConfigConfig config = {};

    config.title = BOARD_NAME;
    config.ssid = BOARD_SSID;
    config.password = WEB_PASSWORD;
    config.wifiTimeoutMs = WEB_TIMEOUT_MS;
    config.wifiTimedValue = DEVICE_WIFI_TIMED;

    config.aircraftTypes = aircraftOptions;
    config.aircraftTypeCount = OGN_AIRCRAFT_TYPE_COUNT;

    config.wifiModes = wifiOptions;
    config.wifiModeCount =
        sizeof(wifiOptions) / sizeof(wifiOptions[0]);

    config.outputModes = outputOptions;
    config.outputModeCount =
        sizeof(outputOptions) / sizeof(outputOptions[0]);

    config.loadSettings = loadSettings;
    config.saveSettings = saveSettings;
    config.restart = restartDevice;

    bool ok = webConfigBegin(config);

    if (ok) {
        Serial.println("# WLAN Access Point gestartet");
        Serial.printf("# SSID: %s\n", BOARD_SSID);
        Serial.println("# Einstellungen: http://192.168.4.1");

        if (deviceConfigGetWifiMode() == DEVICE_WIFI_TIMED) {
            Serial.println("# WLAN wird nach 120 Sekunden abgeschaltet");
        } else {
            Serial.println("# WLAN bleibt dauerhaft eingeschaltet");
        }
    } else {
        Serial.println("# WLAN Access Point konnte nicht gestartet werden");
    }

    return ok;
}

// --------------------------------------------------
// Hauptschleife
// --------------------------------------------------

void webConfigDeviceLoop()
{
    webConfigLoop();
}

bool webConfigDeviceActive()
{
    return webConfigActive();
}
