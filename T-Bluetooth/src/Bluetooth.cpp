
#include "Bluetooth.h"
#include <NimBLEDevice.h>

// Nordic UART Service UUIDs
static const char* NUS_SERVICE_UUID =
    "6E400001-B5A3-F393-E0A9-E50E24DCCA9E";

static const char* NUS_RX_UUID =
    "6E400002-B5A3-F393-E0A9-E50E24DCCA9E";

static const char* NUS_TX_UUID =
    "6E400003-B5A3-F393-E0A9-E50E24DCCA9E";

// BLE characteristics
static NimBLECharacteristic* txCharacteristic = nullptr;

// Connection state
static volatile bool bleConnected = false;

// BLE server callbacks
class BluetoothServerCallbacks : public NimBLEServerCallbacks {

    void onConnect(NimBLEServer* server,
                   NimBLEConnInfo& connInfo) override
    {
        bleConnected = true;
    }

    void onDisconnect(NimBLEServer* server,
                      NimBLEConnInfo& connInfo,
                      int reason) override
    {
        bleConnected = false;
        NimBLEDevice::startAdvertising();
    }
};

static BluetoothServerCallbacks serverCallbacks;

// Start BLE service
bool bluetoothBegin(const char* deviceName)
{
    if (deviceName == nullptr || deviceName[0] == '\0') {
        return false;
    }

    NimBLEDevice::init(deviceName);

    NimBLEServer* server = NimBLEDevice::createServer();
    if (server == nullptr) {
        return false;
    }

    server->setCallbacks(&serverCallbacks);

    NimBLEService* service =
        server->createService(NUS_SERVICE_UUID);

    if (service == nullptr) {
        return false;
    }

    // TX: T-Beam -> XCSoar
    txCharacteristic = service->createCharacteristic(
        NUS_TX_UUID,
        NIMBLE_PROPERTY::NOTIFY
    );

    // RX: XCSoar -> T-Beam
    service->createCharacteristic(
        NUS_RX_UUID,
        NIMBLE_PROPERTY::WRITE |
        NIMBLE_PROPERTY::WRITE_NR
    );

    service->start();

    NimBLEAdvertising* advertising =
        NimBLEDevice::getAdvertising();

    // Service-UUID im Advertising bekanntgeben
    if (!advertising->addServiceUUID(NUS_SERVICE_UUID)) {
        return false;
    }

    // Gerätenamen in die Scan-Response aufnehmen
    advertising->enableScanResponse(true);

    if (!advertising->setName(deviceName)) {
        return false;
    }

    if (!advertising->start()) {
        return false;
    }

    return true;
}

// Check BLE connection
bool bluetoothIsConnected()
{
    return bleConnected;
}

// Send binary data
size_t bluetoothWrite(const uint8_t* data, size_t length)
{
    if (!bleConnected || txCharacteristic == nullptr || data == nullptr) {
        return 0;
    }

    constexpr size_t CHUNK_SIZE = 20;
    size_t sent = 0;

    while (sent < length) {
        size_t chunk = length - sent;

        if (chunk > CHUNK_SIZE) {
            chunk = CHUNK_SIZE;
        }

        txCharacteristic->setValue(data + sent, chunk);
        txCharacteristic->notify();

        sent += chunk;
        delay(1);
    }

    return sent;
}

// Send text
size_t bluetoothWrite(const char* text)
{
    if (text == nullptr) {
        return 0;
    }

    return bluetoothWrite(
        reinterpret_cast<const uint8_t*>(text),
        strlen(text)
    );
}

