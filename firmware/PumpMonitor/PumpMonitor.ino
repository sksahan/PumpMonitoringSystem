/*
 * Project: IIoT Pump Monitoring System
 * Version: 0.3.0
 * Author: Sahan Kaushalya
 */

#include <Arduino.h>
#include <math.h>

// ================= PIN CONFIGURATION =================
constexpr uint8_t NTC_PIN = 34;
constexpr uint8_t VIBRATION_PIN = 19;

// ================= NTC CONFIGURATION =================
constexpr float SERIES_RESISTOR = 9730.0f;
constexpr float NOMINAL_RESISTANCE = 10000.0f;
constexpr float BETA = 3950.0f;
constexpr float REFERENCE_TEMP = 298.15f;
constexpr float SUPPLY_VOLTAGE = 3.3f;

// ================= TIMING =================
constexpr uint32_t SAMPLE_INTERVAL = 10;
constexpr uint32_t REPORT_INTERVAL = 1000;
constexpr uint32_t DEBOUNCE_US = 10000;

// ================= VARIABLES =================
uint32_t lastSampleTime = 0;
uint32_t lastReportTime = 0;

uint32_t voltageSum = 0;
uint32_t sampleCount = 0;

// ================= VIBRATION =================
volatile uint32_t vibrationCount = 0;
volatile uint32_t lastVibrationTime = 0;

portMUX_TYPE vibrationMux = portMUX_INITIALIZER_UNLOCKED;

// Interrupt service routine
void IRAM_ATTR vibrationISR() {

    uint32_t now = micros();

    portENTER_CRITICAL_ISR(&vibrationMux);

    if (now - lastVibrationTime >= DEBOUNCE_US) {
        vibrationCount++;
        lastVibrationTime = now;
    }

    portEXIT_CRITICAL_ISR(&vibrationMux);
}

// ================= TEMPERATURE =================
float calculateTemperature(float voltage) {

    if (voltage <= 0.05f || voltage >= 3.05f) {
        return NAN;
    }

    float resistance =
        SERIES_RESISTOR * voltage /
        (SUPPLY_VOLTAGE - voltage);

    float inverseTemp =
        (1.0f / REFERENCE_TEMP) +
        (logf(resistance / NOMINAL_RESISTANCE) / BETA);

    return (1.0f / inverseTemp) - 273.15f;
}

// ================= ADC SAMPLING =================
void sampleTemperature() {

    uint32_t now = millis();

    if (now - lastSampleTime >= SAMPLE_INTERVAL) {

        lastSampleTime = now;

        voltageSum += analogReadMilliVolts(NTC_PIN);
        sampleCount++;
    }
}

// ================= DATA REPORT =================
void reportSensorData() {

    uint32_t now = millis();

    if (now - lastReportTime < REPORT_INTERVAL) {
        return;
    }

    uint32_t elapsed = now - lastReportTime;
    lastReportTime = now;

    if (sampleCount == 0) {
        return;
    }

    float voltage =
        voltageSum / (sampleCount * 1000.0f);

    float temperature = calculateTemperature(voltage);

    voltageSum = 0;
    sampleCount = 0;

    // Safely read and reset vibration counter
    portENTER_CRITICAL(&vibrationMux);

    uint32_t events = vibrationCount;
    vibrationCount = 0;

    portEXIT_CRITICAL(&vibrationMux);

    float eventRate = events * 1000.0f / elapsed;

    Serial.print("Voltage: ");
    Serial.print(voltage, 3);

    Serial.print(" V | Temperature: ");

    if (isnan(temperature)) {
        Serial.print("SENSOR ERROR");
    } else {
        Serial.print(temperature, 2);
        Serial.print(" C");
    }

    Serial.print(" | Vibration: ");
    Serial.print(eventRate, 1);
    Serial.println(" events/s");
}

// ================= SETUP =================
void setup() {

    Serial.begin(115200);

    analogReadResolution(12);
    analogSetPinAttenuation(NTC_PIN, ADC_11db);

    pinMode(VIBRATION_PIN, INPUT);

    attachInterrupt(
        digitalPinToInterrupt(VIBRATION_PIN),
        vibrationISR,
        RISING
    );

    lastReportTime = millis();

    Serial.println("==================================");
    Serial.println("IIoT Pump Monitoring System");
    Serial.println("Firmware Version: 0.3.0");
    Serial.println("Temperature + Vibration Monitoring");
    Serial.println("==================================");
}

// ================= MAIN LOOP =================
void loop() {

    sampleTemperature();
    reportSensorData();
}
