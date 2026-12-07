#include "Trigger.h"

/// @param pin Arduino pin the trigger switch is connected to (switch to ground, internal pull-up used)
/// @param debounceTime Switch debounce in ms
/// @param releaseTimeout Released longer than this (ms) => trigger let go, unfinished gesture discarded
/// @param settleTime Held on this long (ms) after the last tap => gesture complete
Trigger::Trigger(uint8_t pin, uint8_t debounceTime, unsigned long releaseTimeout, unsigned long settleTime)
        : _button(pin, debounceTime),
          _releaseTimeout(releaseTimeout),
          _settleTime(settleTime) { }

void Trigger::begin() {

        _button.begin(); // Configures the pin as INPUT_PULLUP
}

void Trigger::read() {

        _button.read();

        _engaged = _button.wasPressed();
        if (_engaged) _tapCount++;

        // Let go: drop any gesture that was not completed
        if (isLetGo()) _tapCount = 0;
}

bool Trigger::wasEngaged() {

        return _engaged;
}

int Trigger::gesture() {

        if (_tapCount == 0 || !_button.pressedFor(_settleTime)) return 0;

        int count = _tapCount;
        _tapCount = 0;
        return count;
}

bool Trigger::isLetGo() {

        return _button.releasedFor(_releaseTimeout);
}
