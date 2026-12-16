#include <Arduino.h>

constexpr uint8_t VIBRATION_PIN = 19;

volatile uint32_t transitions = 0;

void IRAM_ATTR detectChange() {
    transitions++;
}

void setup() {
    Serial.begin(115200);

    pinMode(VIBRATION_PIN, INPUT);

    attachInterrupt(
        digitalPinToInterrupt(VIBRATION_PIN),
        detectChange,
        CHANGE
    );

    Serial.println("SW-420 Vibration Test");
    Serial.println("Firmware V0.2.0");
}

void loop() {
    static uint32_t previousCount = 0;

    uint32_t currentCount = transitions;
    uint32_t changes = currentCount - previousCount;

    previousCount = currentCount;

    Serial.print("Signal: ");
    Serial.print(digitalRead(VIBRATION_PIN));

    Serial.print(" | Transitions/sec: ");
    Serial.println(changes);

    delay(1000);
}
