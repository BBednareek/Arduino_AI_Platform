#include "src/BlinkChannel/BlinkChannel.h"
#include "src/Tests/config_check.h"
#include "src/MeasurementRecorder/MeasurementRecorder.h"

static auto redDiode = BlinkChannel(RED_DIODE, RED_HALF_PERIOD_TICKS);
static auto greenDiode = BlinkChannel(GREEN_DIODE, GREEN_HALF_PERIOD_TICKS);
static auto yellowDiode = BlinkChannel(YELLOW_DIODE, YELLOW_HALF_PERIOD_TICKS);

static void updateAndRecord(BlinkChannel& diode, MeasurementRecorder& recorder) {
    const bool stateBeforeUpdate = diode.isOn();

    diode.onTick();

    if (const bool stateAfterUpdate = diode.isOn(); stateAfterUpdate != stateBeforeUpdate) {
        const std::uint32_t timestampUs = micros();

        const auto measurement = Measurement{timestampUs, diode.pinNumber(), stateAfterUpdate};

        static_cast<void>(recorder.push_back(measurement));
    }
}

static std::uint16_t tickCount = 0;

void setup() {
    redDiode.begin();
    yellowDiode.begin();
    greenDiode.begin();
}

void loop() {
    static auto measurementRecorder = MeasurementRecorder();

    if (tickCount < EXPERIMENT_TICKS) {
        delay(TICK_DURATION_MS);
        updateAndRecord(redDiode, measurementRecorder);
        updateAndRecord(yellowDiode, measurementRecorder);
        updateAndRecord(greenDiode, measurementRecorder);
        tickCount++;
    } else {
        //USB
    }


}

