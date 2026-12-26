/*
 * Project: IIoT Pump Monitoring System
 * Module: I2C Scanner
 * Author: Sahan Kaushalya
 */

#include <Arduino.h>
#include <Wire.h>

// I2C pin configuration
constexpr uint8_t SDA_PIN = 21;
constexpr uint8_t SCL_PIN = 22;

void scanI2C() {

    uint8_t deviceCount = 0;

    Serial.println("Scanning I2C bus...");

    for (uint8_t address = 8; address < 120; address++) {

        Wire.beginTransmission(address);

        uint8_t error = Wire.endTransmission();

        if (error == 0) {

            Serial.printf(
                "Device found at address: 0x%02X\n",
                address
            );

            deviceCount++;
        }
    }

    if (deviceCount == 0) {
        Serial.println("No I2C devices found.");
    }

    Serial.printf("Total devices: %d\n", deviceCount);

    Serial.println("----------------------------");
}

void setup() {

    Serial.begin(115200);

    Wire.begin(SDA_PIN, SCL_PIN);

    Wire.setClock(100000);

    delay(1000);

    Serial.println("Pump Monitoring System");
    Serial.println("I2C Scanner Initialized");
}

void loop() {

    scanI2C();

    delay(3000);
}
