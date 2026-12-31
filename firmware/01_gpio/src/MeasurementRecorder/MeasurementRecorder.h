#ifndef ARDUINO_AI_PLATFORM_MEASUREMENTRECORDER_H
#define ARDUINO_AI_PLATFORM_MEASUREMENTRECORDER_H

#include <cstddef>
#include <array>

#include "../Constants/constants.h"
#include "Entity/Measurement.h"

class MeasurementRecorder {
public:
    MeasurementRecorder() = default;
    MeasurementRecorder(const MeasurementRecorder&) = delete;
    MeasurementRecorder& operator=(const MeasurementRecorder&) = delete;

    [[nodiscard]] const Measurement* get(std::size_t index) const noexcept;

    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] static std::size_t capacity() noexcept;

    [[nodiscard]] bool push_back(const Measurement& measurement) noexcept;
    [[nodiscard]] bool full() const noexcept;
    [[nodiscard]] bool overflow() const noexcept;

    void clear();

private:
    static constexpr std::size_t CAPACITY_ = bufferCapacity;
    std::array<Measurement, CAPACITY_> buffer_ = {};
    std::size_t count_ = 0;
    bool overflow_ = false;
};
#endif //ARDUINO_AI_PLATFORM_MEASUREMENTRECORDER_H