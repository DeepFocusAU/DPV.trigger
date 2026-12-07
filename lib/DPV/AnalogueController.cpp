#include "AnalogueController.h"

/// @brief Initialise the class, taking in speed count (presumably from throttle)
/// @param speedCount 
void AnalogueController::begin(int speedCount) { 

   _speedCount = speedCount;
   
   pinMode(_pin, OUTPUT); 
}

/// @brief Send PWM signal to ESC
/// @param speed 
void AnalogueController::open(int speed) { 
   
   // PWM: 1v = 55; 4v = 204 (though 220 seemed to read 4.0v actual, 204 only reads 3.7)
   int val = map(speed, 1, _speedCount, 100, 220);

   // MVP Solution: In water testing for 5 speed count, for my diving, provided desired hardcoded values for cheapo ebike controller
   // Config: 7S battery, N19 motor
   // TODO: Refactor hardcoded values into input variations for class
   if (_speedCount == 5) {

      switch (speed) {
            case 1: val = 100; break; // Super slow - just hold position in slight current
            case 2: val = 130; break; // Slow speed - mild progression forward
            case 3: val = 165; break; // Good cruise speed for tech config
            case 4: val = 175; break; // Faster
            case 5: val = 220; break; // Max speed
      }
   }
   analogWrite(_pin, val);

   // Write PWM value to serial
   Serial.print("Analogue open; Speed: ");
   Serial.print(speed);
   Serial.print("; PWM Volts: ");
   Serial.println(val);          
}

/// @brief Set ESC to neutral / zero RPM
void AnalogueController::close() { 
 
   // Set ouptut to zero
   analogWrite(_pin, 0);
}