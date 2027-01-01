#include "src/BlinkChannel/BlinkChannel.h"
#include "src/Communication/CommandParser.h"
#include "src/Tests/config_check.h"
#include "src/MeasurementRecorder/MeasurementRecorder.h"
#include "src/Experiment/ExperimentState.h"

static auto redDiode = BlinkChannel(RED_DIODE, RED_HALF_PERIOD_TICKS);
static auto greenDiode = BlinkChannel(GREEN_DIODE, GREEN_HALF_PERIOD_TICKS);
static auto yellowDiode = BlinkChannel(YELLOW_DIODE, YELLOW_HALF_PERIOD_TICKS);

static void sendHeader(const MeasurementRecorder &measurementRecorder) {
    Serial.print("BEGIN,");
    Serial.print(measurementRecorder.size());
    Serial.print(',');
    Serial.println(measurementRecorder.overflow());
    Serial.println("timestamp_us,pin,state");
}

static void sendMeasurement(const Measurement &measurement) {
    Serial.print(measurement.timestampUs);
    Serial.print(',');
    Serial.print(measurement.pinNumber);
    Serial.print(',');
    Serial.println(measurement.state);
}

static void sendFooter(const std::size_t transmissionIndex) {
    Serial.print("END,");
    Serial.println(transmissionIndex);
}

static void updateAndRecord(BlinkChannel& diode, MeasurementRecorder& recorder) {
    const bool stateBeforeUpdate = diode.isOn();

    diode.onTick();

    if (const bool stateAfterUpdate = diode.isOn(); stateAfterUpdate != stateBeforeUpdate) {
        const std::uint32_t timestampUs = micros();

        const auto measurement = Measurement{timestampUs, diode.pinNumber(), stateAfterUpdate};

        static_cast<void>(recorder.push_back(measurement));
    }
}

static void processCommandByte(ExperimentState &state, CommandParser &parser, const int dataByte) {
    switch (parser.consume(static_cast<char> (dataByte))) {
        case CommandResult::READ:
            state = ExperimentState::TRANSMITTING;
            break;
        case CommandResult::INCOMPLETE:
        case CommandResult::INVALID:
        case CommandResult::BUFFER_OVERFLOW:
            break;
    }
}

static void updateExperiment(MeasurementRecorder &measurementRecorder, ExperimentState &state) {
    switch (state) {
        case ExperimentState::RECORDING: {
            static std::uint16_t tickCount = 0;

            if (tickCount < EXPERIMENT_TICKS) {
                delay(TICK_DURATION_MS);
                updateAndRecord(redDiode, measurementRecorder);
                updateAndRecord(yellowDiode, measurementRecorder);
                updateAndRecord(greenDiode, measurementRecorder);
                tickCount++;
            } else state = ExperimentState::WAITING_FOR_HOST;
            break;
        }

        case ExperimentState::WAITING_FOR_HOST: {
            static auto parser = CommandParser();
            if (Serial.available() > 0) {
                if (const int dataByte = Serial.read(); dataByte >= 0) {
                    processCommandByte(state, parser, dataByte);
                }
            }
            break;
        }
        case ExperimentState::TRANSMITTING: {
            static std::size_t transmissionIndex = 0;
            static bool headerSent = false;

            if (!headerSent) {
                sendHeader(measurementRecorder);
                headerSent = true;
            }

            if (transmissionIndex < measurementRecorder.size()) {
                if (const auto* toSend = measurementRecorder.get(transmissionIndex); toSend != nullptr) {
                    sendMeasurement(*toSend);
                    transmissionIndex++;
                }
            } else {
                sendFooter(transmissionIndex);
                state = ExperimentState::FINISHED;
            }


            break;
        }
        case ExperimentState::FINISHED: {

            break;
        }
        case ExperimentState::WAITING_FOR_START:
            if (digitalRead(BUTTON) == LOW)
                state = ExperimentState::RECORDING;
            break;
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(BUTTON, INPUT_PULLUP);
    redDiode.begin();
    yellowDiode.begin();
    greenDiode.begin();
}

void loop() {
    static auto measurementRecorder = MeasurementRecorder();
    static auto state = ExperimentState::WAITING_FOR_START;

    updateExperiment(measurementRecorder, state);
}

