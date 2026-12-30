#include "MeasurementRecorder.h"

bool MeasurementRecorder::overflow() const noexcept { return overflow_; }
bool MeasurementRecorder::full() const noexcept { return count_ == CAPACITY_; }

std::size_t MeasurementRecorder::size() const noexcept { return count_; }
std::size_t MeasurementRecorder::capacity() const noexcept { return CAPACITY_; }

void MeasurementRecorder::clear() {
    overflow_ = false;
    count_ = 0;
}

bool MeasurementRecorder::push_back(const Measurement& measurement) noexcept {
    if (full()) {
        overflow_ = true;
        return false;
    }

    buffer_[count_] = measurement;
    count_++;

    return true;
}

const Measurement *MeasurementRecorder::get(const std::size_t index) const noexcept {
    if (size() <= index) return nullptr;

    return &buffer_[index];
}
