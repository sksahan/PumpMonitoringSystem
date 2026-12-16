/*
 * Project: IIoT Pump Monitoring System
 * Version: 0.1.0
 * Author: Sahan Kaushalya
 * Sensor: 10K B3950 NTC Thermistor
 */

#include <Arduino.h>
#include <math.h>

// Pin configuration
constexpr uint8_t NTC_PIN = 34;

// Sensor configuration
constexpr float SERIES_RESISTOR = 9730.0f;
constexpr float NOMINAL_RESISTANCE = 10000.0f;
constexpr float BETA = 3950.0f;
constexpr float REFERENCE_TEMP = 298.15f;
constexpr float SUPPLY_VOLTAGE = 3.3f;

// Sampling configuration
constexpr int SAMPLE_COUNT = 30;

// Read averaged ADC voltage
float readVoltage() {
    uint32_t total = 0;

    for (int i = 0; i < SAMPLE_COUNT; i++) {
        total += analogReadMilliVolts(NTC_PIN);
        delay(5);
    }

    return total / (SAMPLE_COUNT * 1000.0f);
}

// Calculate NTC resistance
float calculateResistance(float voltage) {
    return SERIES_RESISTOR * voltage /
           (SUPPLY_VOLTAGE - voltage);
}

// Convert resistance to Celsius
float calculateTemperature(float resistance) {
    float inverseTemp =
        (1.0f / REFERENCE_TEMP) +
        (logf(resistance / NOMINAL_RESISTANCE) / BETA);

    return (1.0f / inverseTemp) - 273.15f;
}

void setup() {
    Serial.begin(115200);

    analogReadResolution(12);
    analogSetPinAttenuation(NTC_PIN, ADC_11db);

    delay(1000);

    Serial.println("================================");
    Serial.println("IIoT Pump Monitoring System");
    Serial.println("Firmware Version: 0.1.0");
    Serial.println("NTC Temperature Sensor Test");
    Serial.println("================================");
}

void loop() {
    float voltage = readVoltage();

    if (voltage <= 0.05f) {
        Serial.println("[ERROR] Low voltage - check sensor");
    }
    else if (voltage >= 3.05f) {
        Serial.println("[ERROR] High voltage - check sensor");
    }
    else {
        float resistance = calculateResistance(voltage);
        float temperature = calculateTemperature(resistance);

        Serial.printf(
            "Voltage: %.3f V | Resistance: %.2f Ohm | "
            "Temperature: %.2f C\n",
            voltage, resistance, temperature
        );
    }

    delay(1000);
}
