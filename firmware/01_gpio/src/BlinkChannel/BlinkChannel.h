#ifndef ARDUINO_AI_PLATFORM_BLINKCHANNEL_H
#define ARDUINO_AI_PLATFORM_BLINKCHANNEL_H
#include <Arduino.h>

class BlinkChannel {
public:
    BlinkChannel(const BlinkChannel&) = delete;
    BlinkChannel(pin_size_t pinNumber, uint8_t halfPeriodTicks);
    BlinkChannel& operator=(const BlinkChannel&) = delete;

    [[nodiscard]] pin_size_t pinNumber() const noexcept;

    void begin();
    void onTick();
    [[nodiscard]] bool isOn() const;

private:
    const pin_size_t pinNumber_;
    const uint8_t halfPeriodTicks_;
    uint8_t elapsedTicks_ = 0;
    bool isOn_ = false;
};

#endif //ARDUINO_AI_PLATFORM_BLINKCHANNEL_H