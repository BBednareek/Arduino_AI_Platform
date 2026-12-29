#include "config_check.h"

static void singleDiodeWorking(const pin_size_t pinNumber) {
    digitalWrite(pinNumber, HIGH);
    delay(DELAY_DURATION_MS);
    digitalWrite(pinNumber, LOW);
}

static void allDiodesWorking() {
    digitalWrite(RED_DIODE, HIGH);
    digitalWrite(GREEN_DIODE, HIGH);
    digitalWrite(YELLOW_DIODE, HIGH);

    delay(DELAY_DURATION_MS);
}

static void noneDiodeWorking() {
    digitalWrite(RED_DIODE, LOW);
    digitalWrite(GREEN_DIODE, LOW);
    digitalWrite(YELLOW_DIODE, LOW);
    delay(DELAY_DURATION_MS);
}

void setup() {
    pinMode(YELLOW_DIODE, OUTPUT);
    pinMode(GREEN_DIODE, OUTPUT);
    pinMode(RED_DIODE, OUTPUT);

    digitalWrite(YELLOW_DIODE, LOW);
    digitalWrite(GREEN_DIODE, LOW);
    digitalWrite(RED_DIODE, LOW);
}

void loop() {
    singleDiodeWorking(RED_DIODE);
    singleDiodeWorking(YELLOW_DIODE);
    singleDiodeWorking(GREEN_DIODE);
    allDiodesWorking();
    noneDiodeWorking();
}