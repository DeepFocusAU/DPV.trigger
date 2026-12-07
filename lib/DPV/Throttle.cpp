#include "Throttle.h"

/// @brief Setup throttle with base controller
/// @param speedCount 
/// @param speedStart 
/// @param speedRestartMemoryTime 
/// @param ctl Abstract variable to allow controller implementaton to be chosen at calling class (presumably main.cpp in arduino context)
void Throttle::begin(int speedCount, int speedStart, unsigned long speedRestartMemoryTime, BaseController *ctl) { 
     
        _speedCount = speedCount;
        _speed = _speedStart = speedStart;
        _speedRestartMemoryTime = speedRestartMemoryTime;
        _ctl = ctl;

        _ctl->begin(_speedCount);       
}

/// @brief Opens throttle, passing impelemntation to controller
void Throttle::open() { 

        // Reset last speed if under restart time 
        if (millis() < _lastCloseTime + _speedRestartMemoryTime) {
                _lastCloseTime = 0;
                _speed = _lastSpeed;    
        }

        _ctl->open(_speed);    

        isOpen = true; 
}

/// @brief Close throttle
void Throttle::close() {   
        
        Serial.println("Throttle closed");
        isOpen = false; 

        _ctl->close();

        _lastCloseTime = millis();
        _lastSpeed = _speed;
        _speed = _speedStart;
}

/// @brief Get currently set speed, noting this is set speed/gear and must be combined with isOpen to read 'running speed'
/// @return currently set speed
int Throttle::getSpeed() { 
        
        return _speed;
}

/// @brief Speeds are index from 1 not 0
/// @param shift 
void Throttle::speedChange(int shift) { 

        Serial.print("Shift: ");
        Serial.println(shift);
        
        // Shift zero is ignored
        if (shift != 0) _speed = _speed + shift;
        
        // Speed cannot be greater than max count
        if (_speed > _speedCount) _speed = _speedCount;

        // Speed cannot be less than zero
        if (_speed < 1) _speed = 1;

        // If open, apply speed change
        if (isOpen) open();
}

