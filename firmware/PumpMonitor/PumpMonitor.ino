/*
 * Project : IIoT Pump Monitoring System
 * Version : 0.4.0
 * Author  : Sahan Kaushalya
 * Board   : ESP32 DevKit V1
 */

#include <Arduino.h>
#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <math.h>
#include <string.h>

// ================= PIN CONFIGURATION =================

constexpr uint8_t NTC_PIN = 34;
constexpr uint8_t VIBRATION_PIN = 19;

constexpr uint8_t SDA_PIN = 21;
constexpr uint8_t SCL_PIN = 22;

// ================= NTC CONFIGURATION =================

constexpr float SUPPLY_MV = 3300.0f;
constexpr float SERIES_OHMS = 9730.0f;
constexpr float R25 = 10000.0f;
constexpr float BETA = 3950.0f;

// ================= TIMING =================

constexpr uint32_t SAMPLE_MS = 10;
constexpr uint32_t REPORT_MS = 1000;
constexpr uint32_t DEBOUNCE_US = 10000;

// ================= LCD CONFIGURATION =================

hd44780_I2Cexp lcd;

bool lcdReady = false;

char previousRows[2][17] = {};

// ================= SENSOR VARIABLES =================

uint32_t lastSample = 0;
uint32_t lastReport = 0;

uint32_t sumMV = 0;
uint32_t samples = 0;

// ================= VIBRATION VARIABLES =================

portMUX_TYPE vibrationMux =
    portMUX_INITIALIZER_UNLOCKED;

volatile uint32_t events = 0;
volatile uint32_t lastEdge = 0;

volatile bool firstEdge = true;

// ================= VIBRATION INTERRUPT =================

void IRAM_ATTR vibrationISR() {

    const uint32_t now = micros();

    portENTER_CRITICAL_ISR(&vibrationMux);

    if (firstEdge || now - lastEdge >= DEBOUNCE_US) {

        firstEdge = false;
        lastEdge = now;
        ++events;
    }

    portEXIT_CRITICAL_ISR(&vibrationMux);
}

// ================= LCD ROW UPDATE =================

void writeRow(uint8_t row, const char *message) {

    if (!lcdReady || row >= 2) {
        return;
    }

    char padded[17];

    snprintf(
        padded,
        sizeof(padded),
        "%-16.16s",
        message
    );

    // Skip unchanged LCD content
    if (strcmp(previousRows[row], padded) == 0) {
        return;
    }

    lcd.setCursor(0, row);
    lcd.print(padded);

    memcpy(
        previousRows[row],
        padded,
        sizeof(padded)
    );
}

// ================= LCD INITIALIZATION =================

void initializeLCD() {

    Wire.begin(SDA_PIN, SCL_PIN);

    Wire.setClock(100000);

    int status = lcd.begin(16, 2);

    if (status != 0) {

        Serial.printf(
            "LCD error %d. Serial monitoring continues.\n",
            status
        );

        return;
    }

    lcdReady = true;

    lcd.backlight();

    writeRow(0, "  PUMP MONITOR");
    writeRow(1, " Firmware V0.4.0");

    Serial.println("LCD ready");
}

// ================= TEMPERATURE CALCULATION =================

float temperatureC(float mv) {

    // Detect out-of-range ADC readings
    if (mv <= 150.0f || mv >= 3050.0f) {
        return NAN;
    }

    // Voltage divider equation
    const float resistance =
        SERIES_OHMS * mv / (SUPPLY_MV - mv);

    // Beta parameter equation
    const float inverseK =
        1.0f / 298.15f +
        logf(resistance / R25) / BETA;

    // Kelvin to Celsius
    return 1.0f / inverseK - 273.15f;
}

// ================= ADC SAMPLING =================

void sampleTemperature(uint32_t now) {

    if (now - lastSample < SAMPLE_MS) {
        return;
    }

    lastSample = now;

    sumMV += analogReadMilliVolts(NTC_PIN);

    ++samples;
}

// ================= SENSOR DATA REPORT =================

void reportSensorData(uint32_t now) {

    const uint32_t elapsed = now - lastReport;

    if (elapsed < REPORT_MS || samples == 0) {
        return;
    }

    lastReport = now;

    // Read vibration counter safely
    portENTER_CRITICAL(&vibrationMux);

    const uint32_t count = events;

    events = 0;

    portEXIT_CRITICAL(&vibrationMux);

    // Calculate average voltage
    const float mv = float(sumMV) / samples;

    // Reset sampling variables
    sumMV = 0;
    samples = 0;

    // Calculate temperature and event rate
    const float temp = temperatureC(mv);

    const float rate =
        count * 1000.0f / elapsed;

    char line[32];

    // Serial voltage output
    Serial.printf(
        "Voltage: %.3f V | Temperature: ",
        mv / 1000.0f
    );

    // Temperature display
    if (isfinite(temp)) {

        snprintf(
            line,
            sizeof(line),
            "Temp:%6.2f C",
            temp
        );

        Serial.printf("%.2f C", temp);

    } else {

        snprintf(
            line,
            sizeof(line),
            "NTC ERROR"
        );

        Serial.print("ADC OUT OF RANGE");
    }

    writeRow(0, line);

    // Vibration display
    snprintf(
        line,
        sizeof(line),
        "Vib:%5.1f evt/s",
        rate
    );

    writeRow(1, line);

    // Serial vibration output
    Serial.printf(
        " | Vibration: %.1f events/s\n",
        rate
    );
}

// ================= SETUP =================

void setup() {

    Serial.begin(115200);

    Serial.println("Pump Monitor V0.4.0");

    initializeLCD();

    // ADC configuration
    analogReadResolution(12);

    analogSetPinAttenuation(
        NTC_PIN,
        ADC_11db
    );

    // Vibration sensor configuration
    pinMode(VIBRATION_PIN, INPUT);

    lastReport = lastSample = millis();

    attachInterrupt(
        digitalPinToInterrupt(VIBRATION_PIN),
        vibrationISR,
        RISING
    );
}

// ================= MAIN LOOP =================

void loop() {

    const uint32_t now = millis();

    sampleTemperature(now);

    reportSensorData(now);

    delay(1);
}
