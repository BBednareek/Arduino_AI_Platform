#include "src/BlinkChannel/BlinkChannel.h"
#include "src/Tests/config_check.h"

static auto redDiode = BlinkChannel(RED_DIODE, RED_HALF_PERIOD_TICKS);
static auto greenDiode = BlinkChannel(GREEN_DIODE, GREEN_HALF_PERIOD_TICKS);
static auto yellowDiode = BlinkChannel(YELLOW_DIODE, YELLOW_HALF_PERIOD_TICKS);

void setup() {
    redDiode.begin();
    yellowDiode.begin();
    greenDiode.begin();
}

void loop() {
    delay(TICK_DURATION_MS);

    redDiode.onTick();
    yellowDiode.onTick();
    greenDiode.onTick();
}