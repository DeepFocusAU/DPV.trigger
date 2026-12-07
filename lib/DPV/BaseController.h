/*
  BaseController.h - Library for representing an abstract BaseController 
  Created by Damien Siviero, 30 Aug 2023
*/
#ifndef BaseController_h
#define BaseController_h

#include <Arduino.h>

class BaseController {

  public:

   virtual void begin(int speedCount);
   virtual void open(int speed);  // Needs to be implemented by each subclass
   virtual void close();  // Needs to be implemented by each subclass
   
};


#endif