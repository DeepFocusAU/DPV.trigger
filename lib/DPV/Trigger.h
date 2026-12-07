/*
  Trigger.h - Library for reading a binary DPV trigger (finger pull trigger or twist grip switch)
  and turning it into multi-tap gestures.

  A "tap" is: trigger released (rolled off), then engaged again (pulled / twisted on).
  The off phase and the on phase of each tap are timed separately:
    - released longer than releaseTimeout => trigger is "let go"; any unfinished gesture is discarded
    - held on for settleTime after the last tap => gesture is complete and reported once by gesture()
*/
#ifndef Trigger_h
#define Trigger_h

#include <Arduino.h>
#include <EasyButton.h>

class Trigger
{
  public:
    Trigger(uint8_t pin, uint8_t debounceTime, unsigned long releaseTimeout, unsigned long settleTime);

    void begin();

    /// Read the switch; call once at the start of every loop, then query the methods below
    void read();

    /// True on the read where the trigger went from released to engaged
    bool wasEngaged();

    /// Completed gesture tap count, returned once when the gesture settles; 0 otherwise
    int gesture();

    /// True while the trigger has been released for longer than the release timeout
    bool isLetGo();

  private:
    EasyButton _button;
    unsigned long _releaseTimeout;
    unsigned long _settleTime;
    bool _engaged = false;
    int _tapCount = 0;
};

#endif
