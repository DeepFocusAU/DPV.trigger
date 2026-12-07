/*
  Throttle.h - Library for representing a DPV Throttle / trigger
  Created by Damien Siviero, 30 July 2023
*/
#ifndef Throttle_h
#define Throttle_h

#include <Arduino.h>
#include <Servo.h>
#include "BaseController.h"

class Throttle 
{
  public:
    void open();
    void close();
    void begin(int speedCount, int speedStart, unsigned long speedRestartMemoryTime, BaseController* ctl);
    int getSpeed();
    void speedChange(int shift);    
    bool isOpen = false;

  private:
    int _speed;
    int _speedStart;
    int _speedCount;
    int _pin;    
    BaseController* _ctl;
    
    int _lastSpeed = 0;
    unsigned long  _lastCloseTime = 0;
    unsigned long  _speedRestartMemoryTime = 10000; // Initialize at max millis to ensure first tap is always less
};

#endif
