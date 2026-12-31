#include "BlinkChannel.h"

BlinkChannel::BlinkChannel(const pin_size_t pinNumber, const uint8_t halfPeriodTicks) : pinNumber_(pinNumber), halfPeriodTicks_(halfPeriodTicks) {}
void BlinkChannel::begin() {
    isOn_ = false;
    elapsedTicks_ = 0;

    pinMode(pinNumber_, OUTPUT);
    digitalWrite(pinNumber_, LOW);
}

pin_size_t BlinkChannel::pinNumber() const noexcept { return pinNumber_; }

void BlinkChannel::onTick() {
    elapsedTicks_++;

    if (elapsedTicks_ >= halfPeriodTicks_) {
        isOn_ = !isOn_;
        digitalWrite(pinNumber_, isOn_ ? HIGH : LOW);
        elapsedTicks_ = 0;
    }

}
bool BlinkChannel::isOn() const {
    return isOn_;
}