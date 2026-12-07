/*
  PWMController.h - Library for representing a PWMController, implementing BaseController. 
  Specifically this has been built with PWM esc in mind
  Created by Damien Siviero, 30 Aug 2023
*/
#ifndef PWMController_h
#define PWMController_h

#include <Arduino.h>
#include <Servo.h>
#include "BaseController.h"


class PWMController : public BaseController {
   public:
      virtual void begin(int speedCount);
      virtual void open(int speed);
      virtual void close();
      
      PWMController(int pin) {  
         _pin = pin;
      }

   private:
      int _pin;
      int _speedCount;
      Servo _esc;
};


#endif