#include "../../DebugConfig.h"
#include "DebugWiFi.h"

#include <stdarg.h>
#include <stdio.h>

#if DEBUG
#include <WiFi.h>

#include "../GNSS/GNSS.h"


static constexpr uint16_t DEBUG_PORT = 23;

static WiFiServer debugServer(DEBUG_PORT);
static WiFiClient debugClient;

#endif

DebugOutput Debug;


// --------------------------------------------------
// Einzelnes Zeichen ausgeben
// --------------------------------------------------

size_t DebugOutput::write(uint8_t value)
{
    return write(&value, 1);
}


// --------------------------------------------------
// Datenblock ausgeben
// --------------------------------------------------

size_t DebugOutput::write(
    const uint8_t *buffer,
    size_t size
)
{
#if DEBUG

    if (size == 0 || !debugClient.connected()) {
        return 0;
    }

    return debugClient.write(buffer, size);

#else

    (void)buffer;
    (void)size;

    return 0;

#endif
}


// --------------------------------------------------
// Formatierte Ausgabe
// --------------------------------------------------

int DebugOutput::printf(
    const char *format,
    ...
)
{
    char buffer[256];

    va_list args;
    va_start(args, format);

    int length = vsnprintf(
        buffer,
        sizeof(buffer),
        format,
        args
    );

    va_end(args);

    if (length <= 0) {
        return length;
    }

    size_t count = length;

    if (count >= sizeof(buffer)) {
        count = sizeof(buffer) - 1;
    }

    write(
        reinterpret_cast<const uint8_t *>(buffer),
        count
    );

    return length;
}


// --------------------------------------------------
// WLAN Access Point starten
// --------------------------------------------------

void debugWifiBegin()
{
#if DEBUG

    // Der WLAN-Access-Point wird bereits von WebConfig gestartet.
    // Hier wird nur der TCP-Debug-Server aktiviert.
    debugServer.begin();

    Debug.println();
    Debug.println("[DEBUG] TCP-Debug gestartet");
    Debug.printf("[DEBUG] TCP Port: %u\n", DEBUG_PORT);

#endif
}


// --------------------------------------------------
// TCP-Verbindung bedienen
// --------------------------------------------------

// --------------------------------------------------
// TCP-Verbindung bedienen und PPS-Testbefehle lesen
// --------------------------------------------------

void debugWifiLoop()
{
#if DEBUG

    if (debugClient && !debugClient.connected()) {
        debugClient.stop();
    }

    if (!debugClient.connected()) {

        WiFiClient incoming = debugServer.available();

        if (incoming) {

            debugClient = incoming;

            debugClient.println();
            debugClient.println(
                "================================"
            );
            debugClient.println(
                " T-Beam WLAN Debug"
            );
            debugClient.println(
                "================================"
            );
            debugClient.println();
            debugClient.println("P = PPS-Ausfall simulieren");
            debugClient.println("R = PPS wiederherstellen");
            debugClient.println();
        }
    }

    // Eingehende Testbefehle verarbeiten
    while (debugClient.connected() && debugClient.available()) {

        char command = debugClient.read();

        if (command == 'P' || command == 'p') {

            gnssPpsTestSet(true);

            Debug.println(
                "[PPS TEST] PPS-Ausfall simuliert"
            );
        }
        else if (command == 'R' || command == 'r') {

            gnssPpsTestSet(false);

            Debug.println(
                "[PPS TEST] PPS wieder freigegeben"
            );
        }
    }

#endif
}

bool debugWifiConnected()
{
#if DEBUG
    return debugClient.connected();
#else
    return false;
#endif
}
