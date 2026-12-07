#include <Arduino.h>
#include <EasyButton.h>
#include <SPI.h>
#include <Wire.h>
#include <avr/wdt.h> 
#include <Servo.h>
#include "Throttle.h"
#include "PWMController.h"
#include "AnalogueController.h"

#define TRIGGER_SHIFT_DOWN 1 // Tap count for shift speed down
#define TRIGGER_SHIFT_UP   2 // Tap count for shift speed up
#define TRIGGER_SHIFT_MAX  3 // Tap count for shift speed to max speed
#define TRIGGER_RESPONSE_INTERVAL 300 // Trigger response time for multi click count
#define PIN_TRIGGER 2 // Arduino pin number where the trigger switch is connecteed

#define SPEED_COUNT 5 // Number of speeds to have
#define SPEED_START 4 // Default starting speed
#define SPEED_RESTARTMEMORY_INTERVAL 1550 // Elapsed time to restart at last used speed; TRIGGER_RESPONSE_INTERVAL is added to make total time
#define PIN_THROTTLE 5  // Arduino pin number where the throttle output voltage is connecteed 1-4v

Throttle t;

EasyButton button(PIN_TRIGGER);

void setup() {

    Serial.begin(115200);
    Serial.println(F("Serial output connected..."));

    // NOTE: Use of the watchdog feature requires new Opti bootloaded to be installed on clone Nano boards, it will crash if using the old bootloader
    Serial.println(F("Watchdog starting..."));
    wdt_disable();        // Disable the watchdog and wait for more than 2 seconds 
    delay(3000);          // Done so that the Arduino doesn't keep resetting infinitely in case of wrong configuration 
    wdt_enable(WDTO_8S);  // Enable the watchdog with a timeout of 2 seconds    
    Serial.println(F("Watchdog enabled..."));

    // Setup analogue pin for voltage output
    pinMode(PIN_TRIGGER, INPUT);
    
    // Initialize the button.
    button.begin();
    
    BaseController* c = new PWMController(SPEED_COUNT); // Implement using Chinese ESC with standard PWM signals
    //BaseController* c = new AnalogueController(SPEED_COUNT); // Implement using Chinese ebike with standard 1-4v signal

    // Initialise throttle
    t.begin(SPEED_COUNT, SPEED_START, SPEED_RESTARTMEMORY_INTERVAL, c);
}

void loop() {   
  
    // Read button state each loop
    button.read();
 
    unsigned long  loopEnd;
    bool coldStart = false;
    
    // Capture an initial trigger tap
    if (button.wasPressed()) {

      // Open throttle immediately to prevent loop delay
      if (!t.isOpen) {
        t.open();
        coldStart = true;
      }
      
      // Establish trigger loop start time
      loopEnd = millis() + TRIGGER_RESPONSE_INTERVAL;
 
      // Increment count to one for the first tap that entered this IF statement
      int count = 1;

      // Enter loop for new trigger taps; exit after response interval time or max shift count reached (no point holding loop longer than 3)
      while ( millis() < loopEnd && count < TRIGGER_SHIFT_MAX + 1) {
        
        // Read button state
        button.read();
        
        // Capture subsequent trigger taps
        if (button.wasPressed()) {
          // Extend loop interval response time
          loopEnd = loopEnd + TRIGGER_RESPONSE_INTERVAL;   

          // Increment trigger count       
          count++;
        }
      }

      // Action multi trigger tap
      switch (count)
      {
        case TRIGGER_SHIFT_DOWN: // Shift down        
          if (!coldStart) t.speedChange(-1); // Only shift down if in running mode - ie. not cold start
          break;          
        case TRIGGER_SHIFT_UP: // Shift up, ignoring double taps from cold start (just normal from cold)
          if (!coldStart) t.speedChange(1);
          break;             
        case TRIGGER_SHIFT_MAX: // Shift Max    
        default:
          // shift for 3+ multi taps
          if (count > 2) t.speedChange(SPEED_COUNT);
        break;
      }     
    }
    
    // Ultimately close throttle if button is release after the sequence loop is over ie. cancel previous state
    if (button.releasedFor(TRIGGER_RESPONSE_INTERVAL + 1) && t.isOpen) t.close();    

    // Reset watchdog
    wdt_reset();
}