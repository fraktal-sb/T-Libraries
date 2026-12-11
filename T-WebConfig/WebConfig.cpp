#include "WebConfig.h"

#include <WiFi.h>
#include <WebServer.h>
#include <stdlib.h>

static WebServer webServer(80);

static WebConfigConfig settings;
static uint32_t wifiStartMillis = 0;
static bool initialized = false;
static bool wifiStopped = false;

static bool optionExists(
    const WebConfigOption* options,
    uint8_t count,
    uint8_t value
)
{
    for (uint8_t i = 0; i < count; i++) {
        if (options[i].value == value) {
            return true;
        }
    }

    return false;
}

static bool parseValue(
    const String& input,
    uint8_t& value
)
{
    if (input.length() == 0) {
        return false;
    }

    char* endPointer = nullptr;

    long parsed = strtol(input.c_str(), &endPointer, 10);

    if (endPointer == input.c_str() ||
        *endPointer != '\0' ||
        parsed < 0 ||
        parsed > 255) {
        return false;
    }

    value = (uint8_t)parsed;
    return true;
}

static void addOptions(
    String& page,
    const char* name,
    const char* label,
    const WebConfigOption* options,
    uint8_t count,
    uint8_t currentValue
)
{
    page += F("<div class='section'><label><b>");
    page += label;
    page += F("</b></label><select name='");
    page += name;
    page += F("'>");

    for (uint8_t i = 0; i < count; i++) {
        page += F("<option value='");
        page += String(options[i].value);
        page += F("'");

        if (options[i].value == currentValue) {
            page += F(" selected");
        }

        page += F(">");
        page += options[i].label;
        page += F("</option>");
    }

    page += F("</select></div>");
}

static void handleRoot()
{
    WebConfigValues values;

    if (!settings.loadSettings(values)) {
        webServer.send(500, "text/plain", "Einstellungen nicht lesbar");
        return;
    }

    String page;
    page.reserve(4000);

    page += F(
        "<!DOCTYPE html>"
        "<html lang='de'><head>"
        "<meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width,initial-scale=1'>"
        "<title>"
    );

    page += settings.title;

    page += F(
        "</title><style>"
        "body{font-family:Arial,sans-serif;max-width:480px;"
        "margin:30px auto;padding:15px;background:#f2f2f2;}"
        ".box{background:white;padding:22px;border-radius:10px;}"
        "h2{margin-top:0;color:#333;}"
        "select,button{width:100%;padding:12px;margin-top:12px;"
        "font-size:16px;box-sizing:border-box;}"
        "button{background:#2878c8;color:white;border:0;border-radius:5px;}"
        ".saved{color:green;font-weight:bold;}"
        ".section{margin-top:22px;}"
        ".hint{font-size:13px;color:#666;margin-top:8px;}"
        "</style></head><body><div class='box'><h2>"
    );

    page += settings.title;

    page += F(
        "</h2><p>Geräteeinstellungen</p>"
    );

    page += F("<form id='settings' action='/save' method='POST'>");

    addOptions(
        page, "aircraft_type", "Aircraft type",
        settings.aircraftTypes, settings.aircraftTypeCount,
        values.aircraftType
    );

    addOptions(
        page, "wifi_mode", "WLAN-Betrieb",
        settings.wifiModes, settings.wifiModeCount,
        values.wifiMode
    );

    addOptions(
        page, "output_mode", "Datenausgabe",
        settings.outputModes, settings.outputModeCount,
        values.outputMode
    );

    page += F(
        "<p class='hint'>Eine Änderung wird nach einem Neustart wirksam.</p>"
        "<button type='submit'>Speichern</button>"
        "</form></div></body></html>"
    );

    webServer.send(200, "text/html; charset=utf-8", page);
}

static void handleSave()
{
    if (!webServer.hasArg("aircraft_type") ||
        !webServer.hasArg("wifi_mode") ||
        !webServer.hasArg("output_mode")) {

        webServer.send(400, "text/plain", "Einstellung fehlt");
        return;
    }

    WebConfigValues values;

    if (!parseValue(webServer.arg("aircraft_type"), values.aircraftType) ||
        !parseValue(webServer.arg("wifi_mode"), values.wifiMode) ||
        !parseValue(webServer.arg("output_mode"), values.outputMode)) {

        webServer.send(400, "text/plain", "Ungueltiger Wert");
        return;
    }

    if (!optionExists(settings.aircraftTypes,
                      settings.aircraftTypeCount,
                      values.aircraftType) ||
        !optionExists(settings.wifiModes,
                      settings.wifiModeCount,
                      values.wifiMode) ||
        !optionExists(settings.outputModes,
                      settings.outputModeCount,
                      values.outputMode)) {

        webServer.send(400, "text/plain", "Ungueltige Einstellung");
        return;
    }

    if (!settings.saveSettings(values)) {
        webServer.send(500, "text/plain", "Speichern fehlgeschlagen");
        return;
    }

    webServer.send(
        200,
        "text/html; charset=utf-8",
        "<!DOCTYPE html><html lang='de'><head>"
        "<meta charset='UTF-8'>"
        "<meta name='viewport' content='width=device-width,initial-scale=1'>"
        "</head><body style='font-family:Arial;text-align:center;margin-top:50px;'>"
        "<h2>Einstellungen gespeichert</h2>"
        "<p>Das Board wird neu gestartet ...</p>"
        "</body></html>"
    );

    delay(1000);

    if (settings.restart) {
        settings.restart();
    }
}

bool webConfigBegin(const WebConfigConfig& config)
{
    settings = config;

    if (!settings.loadSettings ||
        !settings.saveSettings ||
        !settings.restart ||
        !settings.aircraftTypes ||
        !settings.wifiModes ||
        !settings.outputModes ||
        settings.aircraftTypeCount == 0 ||
        settings.wifiModeCount == 0 ||
        settings.outputModeCount == 0) {
        return false;
    }

    WiFi.mode(WIFI_AP);

    IPAddress ip(192, 168, 4, 1);
    IPAddress gateway(192, 168, 4, 1);
    IPAddress subnet(255, 255, 255, 0);

    WiFi.softAPConfig(ip, gateway, subnet);

    if (!WiFi.softAP(settings.ssid, settings.password)) {
        WiFi.mode(WIFI_OFF);
        return false;
    }

    webServer.on("/", HTTP_GET, handleRoot);
    webServer.on("/save", HTTP_POST, handleSave);

    webServer.onNotFound([]() {
        webServer.send(404, "text/plain", "Seite nicht gefunden");
    });

    webServer.begin();

    wifiStartMillis = millis();
    wifiStopped = false;
    initialized = true;

    return true;
}

void webConfigLoop()
{
    if (!initialized || wifiStopped) {
        return;
    }

    webServer.handleClient();

    if (millis() - wifiStartMillis >= settings.wifiTimeoutMs) {

        WebConfigValues values;

        if (settings.loadSettings(values) && values.wifiMode == settings.wifiTimedValue) {
            webServer.stop();
            WiFi.softAPdisconnect(true);
            WiFi.mode(WIFI_OFF);
            wifiStopped = true;
        }
    }
}

bool webConfigActive()
{
    return initialized && !wifiStopped;
}
