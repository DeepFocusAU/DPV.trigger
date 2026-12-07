#include "PWMController.h"

/// @brief Initialise the class, taking in speed count (presumably from throttle)
/// @param speedCount 
void PWMController::begin(int speedCount) { 

   _speedCount = speedCount;
   _esc.attach(_pin);
   _esc.writeMicroseconds(1500); // arm with neutral timing
   delay (2000);    // Wait 2 seconds for arming process   
}

/// @brief Send PWM signal to ESC
/// @param speed 
void PWMController::open(int speed) { 

   // Note: To future devs, map() results in big jump between 3-4 gear, and small jump between 4-5
   int val = map(speed, 1, _speedCount, 1650, 2000); // Less than 1650-1700 is effectively useless underwater, no thrust at all

   // MVP Solution: In water testing for 5 speed count, for my diving, provided desired hardcoded values for ESC
   // Config: 7S battery, N19 motor
   // TODO: Refactor hardcoded values into input variations for class
   if (_speedCount == 5) {

      switch (speed) {
            case 1: val = 1650; break; // Super slow - just hold position in slight current
            case 2: val = 1750; break; // Slow speed - mild progression forward
            case 3: val = 1825; break; // Slow cruise speed for tech config
            case 4: val = 1885; break; // Good cruise speed for tech config
            case 5: val = 2000; break; // Max speed
      }
   }
   
   _esc.writeMicroseconds(val);

   // Write PWM value to serial
   Serial.print("PWM open; Speed: ");
   Serial.print(speed);
   Serial.print("; PWM: ");
   Serial.println(val);          
}

/// @brief Set ESC to neutral / zero RPM
void PWMController::close() { 

   int i = _esc.readMicroseconds();

   while (i > 1500) {  
      i = i - 1;

      // Ramp down speed
      _esc.writeMicroseconds(i);   
      delayMicroseconds(50);
   }

   Serial.println("PWM closed");
}