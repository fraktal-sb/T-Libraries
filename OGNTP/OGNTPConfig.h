#pragma once

#include <stdint.h>
#include <WiFi.h>

// OGN address type: 0=random, 1=ICAO, 2=FLARM, 3=OGN
constexpr uint8_t OGN_ADDR_RANDOM = 0;
constexpr uint8_t OGN_ADDR_ICAO   = 1;
constexpr uint8_t OGN_ADDR_FLARM  = 2;
constexpr uint8_t OGN_ADDR_OGN    = 3;

// Aircraft types
enum OGNAircraftType : uint8_t {
    OGN_AIRCRAFT_UNKNOWN         = 0,
    OGN_AIRCRAFT_GLIDER          = 1,
    OGN_AIRCRAFT_TOW_PLANE       = 2,
    OGN_AIRCRAFT_HELICOPTER      = 3,
    OGN_AIRCRAFT_PARACHUTE       = 4,
    OGN_AIRCRAFT_DROP_PLANE      = 5,
    OGN_AIRCRAFT_HANG_GLIDER     = 6,
    OGN_AIRCRAFT_PARAGLIDER      = 7,
    OGN_AIRCRAFT_POWERED_AIRCRAFT = 8,
    OGN_AIRCRAFT_JET             = 9,
    OGN_AIRCRAFT_UFO              = 10,
    OGN_AIRCRAFT_BALLOON          = 11,
    OGN_AIRCRAFT_AIRSHIP          = 12,
    OGN_AIRCRAFT_UAV              = 13,
    OGN_AIRCRAFT_STATIC_OBJECT    = 14
};

// Zentrale Aircraft-Type-Tabelle
struct OGNAircraftTypeInfo {
    OGNAircraftType type;
    const char* name;
};

constexpr OGNAircraftTypeInfo OGN_AIRCRAFT_TYPES[] = {
    { OGN_AIRCRAFT_UNKNOWN,          "Unknown" },
    { OGN_AIRCRAFT_GLIDER,            "Glider" },
    { OGN_AIRCRAFT_TOW_PLANE,         "Tow Plane" },
    { OGN_AIRCRAFT_HELICOPTER,        "Helicopter" },
    { OGN_AIRCRAFT_PARACHUTE,         "Parachute" },
    { OGN_AIRCRAFT_DROP_PLANE,        "Drop Plane" },
    { OGN_AIRCRAFT_HANG_GLIDER,       "Hang Glider" },
    { OGN_AIRCRAFT_PARAGLIDER,        "Paraglider" },
    { OGN_AIRCRAFT_POWERED_AIRCRAFT,  "Powered Aircraft" },
    { OGN_AIRCRAFT_JET,               "Jet" },
    { OGN_AIRCRAFT_UFO,               "UFO" },
    { OGN_AIRCRAFT_BALLOON,           "Balloon" },
    { OGN_AIRCRAFT_AIRSHIP,           "Airship" },
    { OGN_AIRCRAFT_UAV,               "UAV" },
    { OGN_AIRCRAFT_STATIC_OBJECT,     "Static Object" }
};

constexpr uint8_t OGN_AIRCRAFT_TYPE_COUNT =
    sizeof(OGN_AIRCRAFT_TYPES) / sizeof(OGN_AIRCRAFT_TYPES[0]);

// ---- Tracker configuration ----
constexpr uint8_t OGN_DEVICE_ADDR_TYPE = OGN_ADDR_RANDOM;
constexpr uint8_t OGN_DEVICE_AIRCRAFT_TYPE = OGN_AIRCRAFT_PARAGLIDER;

inline uint32_t getOGNDeviceAddress()
{
    uint8_t mac[6];
    WiFi.macAddress(mac);

    // 24-Bit-Adresse aus den letzten drei MAC-Bytes
    uint32_t address =
        ((uint32_t)mac[3] << 16) |
        ((uint32_t)mac[4] << 8)  |
        (uint32_t)mac[5];

    // 0x000000 vermeiden
    if (address == 0) {
        address = 1;
    }

    return address & 0xFFFFFF;
}
