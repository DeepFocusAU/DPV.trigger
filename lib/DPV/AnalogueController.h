/*
  AnalogueController.h - Library for representing a AnalogueController, implementing BaseController. 
  Specifically this has been build for use with 1-4v analoguye ebike controller
  Created by Damien Siviero, 30 Aug 2023
*/
#ifndef AnalogueController_h
#define AnalogueController_h

#include <Arduino.h>
#include "BaseController.h"


class AnalogueController : public BaseController {
   public:
      virtual void begin(int speedCount);
      virtual void open(int speed);
      virtual void close();
      
      AnalogueController(int pin) {  
         _pin = pin;
      }

   private:
      int _pin;
      int _speedCount;
};


#endif