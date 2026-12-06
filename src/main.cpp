
#include <Arduino.h>


constexpr uint8_t LDR_PIN = 4;
constexpr uint8_t RELAY_PIN = 16;
constexpr int THRESHOLD_DARK = 1500;
constexpr int THRESHOLD_LIGHT = 2700;
bool relayEnabled = false;

void setup() {
    Serial.begin(115200);

    analogReadResolution(12);
    digitalWrite(RELAY_PIN, LOW);
    pinMode(RELAY_PIN, OUTPUT);

    Serial.println("Light controller started");
}

void loop() {
    int adcValue = analogRead(LDR_PIN);

    if (adcValue < THRESHOLD_DARK) {
        relayEnabled = true;
    }
    else if (adcValue > THRESHOLD_LIGHT) {
        relayEnabled = false;
    }

    // Control external BC547 transistor
    digitalWrite(RELAY_PIN, relayEnabled ? HIGH : LOW);

    Serial.print("ADC: ");
    Serial.print(adcValue);

    Serial.print(" | Relay: ");
    Serial.println(relayEnabled ? "ON" : "OFF");

    delay(500);
}
