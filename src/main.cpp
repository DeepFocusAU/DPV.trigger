#include <Arduino.h>
#include <avr/wdt.h>
#include "Throttle.h"
#include "Trigger.h"
#include "PWMController.h"
#include "AnalogueController.h"

// ============================================================================
// Configuration
// ============================================================================

// --- Trigger hardware --------------------------------------------------------
#define TRIGGER_TYPE_PULL  1 // Finger pull trigger / push button: quick, short taps
#define TRIGGER_TYPE_TWIST 2 // Motorcycle-style twist grip with on/off switch: slower wrist roll-off and twist back on

#define TRIGGER_TYPE TRIGGER_TYPE_TWIST // <-- Select trigger hardware

// Timing per trigger type. The off phase and the on phase of each tap are timed separately,
// so one full tap (release + engage again) can take up to RELEASE_TIMEOUT + SETTLE_TIME.
//   TRIGGER_RELEASE_TIMEOUT: released longer than this => motor stops, unfinished gesture discarded.
//                            This is also the motor run-on after letting go: keep it short.
//   TRIGGER_SETTLE_TIME:     held on this long after the last tap => gesture applied.
//                            Only adds shift latency, no safety cost: raise first if taps are missed.
#if TRIGGER_TYPE == TRIGGER_TYPE_PULL
  #define TRIGGER_RELEASE_TIMEOUT 300
  #define TRIGGER_SETTLE_TIME     300
  #define TRIGGER_DEBOUNCE        35
#elif TRIGGER_TYPE == TRIGGER_TYPE_TWIST
  #define TRIGGER_RELEASE_TIMEOUT 450
  #define TRIGGER_SETTLE_TIME     500
  #define TRIGGER_DEBOUNCE        35
#else
  #error "Unknown TRIGGER_TYPE"
#endif

#define PIN_TRIGGER 2 // Arduino pin the trigger switch is connected to (switch to ground)

// --- Gesture mapping: number of taps for each action --------------------------
// Swap DOWN and UP to put the most used shift on a single tap.
#define TRIGGER_SHIFT_DOWN 1 // Taps to shift speed down
#define TRIGGER_SHIFT_UP   2 // Taps to shift speed up
#define TRIGGER_SHIFT_MAX  3 // Taps (or more) to shift to max speed

// --- Motor controller ---------------------------------------------------------
#define CONTROLLER_TYPE_PWM       1 // ESC with standard servo PWM signal
#define CONTROLLER_TYPE_ANALOGUE  2 // Ebike controller with 1-4v throttle signal

#define CONTROLLER_TYPE CONTROLLER_TYPE_PWM // <-- Select motor controller

#define PIN_THROTTLE 5 // Arduino pin the throttle output (ESC PWM or 1-4v) is connected to

// --- Speeds -------------------------------------------------------------------
#define SPEED_COUNT 5 // Number of speeds
#define SPEED_START 4 // Default starting speed
#define SPEED_RESTARTMEMORY_INTERVAL 1550 // Restart within this time (ms) after motor stop resumes the last used speed

// ============================================================================

Throttle t;
Trigger trigger(PIN_TRIGGER, TRIGGER_DEBOUNCE, TRIGGER_RELEASE_TIMEOUT, TRIGGER_SETTLE_TIME);

bool coldStart = false; // Gesture in progress began by starting the motor from stopped

void setup() {

    Serial.begin(115200);
    Serial.println(F("Serial output connected..."));

    // NOTE: Use of the watchdog feature requires new Opti bootloaded to be installed on clone Nano boards, it will crash if using the old bootloader
    Serial.println(F("Watchdog starting..."));
    wdt_disable();        // Disable the watchdog and wait for more than 2 seconds
    delay(3000);          // Done so that the Arduino doesn't keep resetting infinitely in case of wrong configuration
    wdt_enable(WDTO_8S);  // Enable the watchdog with a timeout of 8 seconds
    Serial.println(F("Watchdog enabled..."));

    trigger.begin();

#if CONTROLLER_TYPE == CONTROLLER_TYPE_PWM
    BaseController* c = new PWMController(PIN_THROTTLE);
#elif CONTROLLER_TYPE == CONTROLLER_TYPE_ANALOGUE
    BaseController* c = new AnalogueController(PIN_THROTTLE);
#else
    #error "Unknown CONTROLLER_TYPE"
#endif

    t.begin(SPEED_COUNT, SPEED_START, SPEED_RESTARTMEMORY_INTERVAL, c);
}

/// @brief Apply a completed tap gesture
void applyGesture(int taps) {

    Serial.print(F("Gesture: "));
    Serial.print(taps);
    Serial.println(coldStart ? F(" (cold start)") : F(""));

    if (taps >= TRIGGER_SHIFT_MAX) {
        t.speedChange(SPEED_COUNT);             // Max speed, from running or cold start
    } else if (!coldStart) {                    // From cold start, fewer taps just run at the start/remembered speed
        if (taps == TRIGGER_SHIFT_DOWN) t.speedChange(-1);
        else if (taps == TRIGGER_SHIFT_UP) t.speedChange(1);
    }

    coldStart = false;
}

void loop() {

    // Read trigger each loop; nothing below blocks, so every edge is seen
    trigger.read();

    // Start the motor immediately on a cold start, no waiting for the gesture to finish
    if (trigger.wasEngaged() && !t.isOpen) {
        t.open();
        coldStart = true;
    }

    int taps = trigger.gesture();
    if (taps > 0) applyGesture(taps);

    // Let go: stop the motor (the trigger discards any unfinished gesture itself)
    if (t.isOpen && trigger.isLetGo()) {
        t.close();
        coldStart = false;
    }

    wdt_reset();
}
