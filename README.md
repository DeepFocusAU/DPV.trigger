# DPV Trigger: multi-speed controller for brushed DPV motors

Arduino firmware that turns a single on/off DPV trigger into a multi-speed throttle. Tap the trigger
to shift between 5 preset speeds while running. Let go and the motor stops.

<a href="https://www.facebook.com/reel/1110032619962721"><img src="docs/images/demo-video-poster.jpg" alt="Demo video: tapping the trigger to shift through 5 speeds on the PWM ESC" width="300"></a>

▶ **[Watch the demo video](https://www.facebook.com/reel/1110032619962721)**: 5-speed configuration on
the PWM ESC, with the serial monitor showing each shift and the resulting pulse width.

## How it works

A two-part speed control solution for older DPVs with brushed motors (Silent Submersion, Gavin and
similar):

1. **Throttle logic:** a 5 V Arduino Nano reads the stock trigger and interprets taps as speed shifts,
   in a similar way to the Dive Xtras Cuda.
2. **Motor speed controller:** the Arduino sends a throttle signal to an off-the-shelf high-current
   brushed motor controller. Two types are supported:
   - a **digital PWM ESC**, as used in the RC world
   - an **analogue speed controller**, as used in ebike conversions

Both controller types are cheap (roughly $30–50 online), and the budget options have worked well in
testing so far. Higher-end units can be used too. Speeds and timings are user configurable in code.

| PWM ESC (RC style) | Analogue ebike controller |
|---|---|
| <img src="docs/images/pwm-esc.jpg" alt="Brushed PWM ESC with heatsink, wired into the DPV" width="300"> | <img src="docs/images/analogue-ebike-controller.jpg" alt="Analogue brushed ebike motor controller" width="300"> |
| In-water tested. Works well, but is fairly noisy. | Bench tested. Noticeably quieter, so a good candidate once water testing is done. |

> As with any DIY mod, untested gear doesn't belong at the back of a cave. Prove it in open water first.

Originally shared on the [Scooter Divers of the world](https://www.facebook.com/groups/168612873872/posts/10159565939123873/)
Facebook group.

Built for a **Silent Submersion N19 lithium upgrade** (7S battery), driving the stock N19 motor
through an off-the-shelf 7S-compatible ESC.

> Independent hobby project, not affiliated with or endorsed by Silent Submersion.
> Modifying a DPV is at your own risk. Test on the bench and in shallow water before relying on it.

## Target hardware: brushed motor controllers, not VESC

This project targets **brushed motor controllers** (ESCs), such as those that drive the N19's
brushed motor. These controllers typically **aren't VESC compatible**: there is no VESC protocol,
configuration tool or telemetry. They take a plain RC servo pulse (or analogue throttle) signal,
and this firmware generates it.

| Controller | Status |
|---|---|
| **Brushed ESC, RC PWM input, 7S compatible** (AliExpress): `LINK TO BE ADDED` | **In-water tested.** Used on the N19 lithium upgrade. |
| Ebike controller with 1–4 V analogue throttle input | **Bench tested only.** Worked on the bench but has **never been tested in water**. |

## Hardware

- Arduino Nano (ATmega328P) with the **Optiboot ("new") bootloader**. Clone Nanos with the old
  bootloader must be reflashed first, or a watchdog reset leaves the board resetting forever.
- Trigger: any **binary (on/off) switch** wired from pin **D2** to **GND**. The internal pull-up is
  used, so no resistor is needed. Supported types:
  - finger pull trigger / push button
  - motorcycle-style twist grip with an on/off switch (not a variable Hall-effect throttle)
- Throttle output on pin **D5**, sharing ground with the controller:
  - **PWM ESC:** standard RC servo signal, 1500 µs neutral
  - **Analogue ebike controller:** `analogWrite` PWM on D5 (about 980 Hz), not a smoothed DC voltage

## Using it

| Situation | Action | Result |
|---|---|---|
| Stopped | Engage trigger | Motor starts at the start speed (4), or the last used speed if restarted within about 2 s of stopping |
| Stopped | 3 quick taps | Starts at max speed |
| Running | 1 tap | Speed down one step |
| Running | 2 taps | Speed up one step |
| Running | 3 taps | Max speed |
| Running | Let go | Motor stops after the release timeout, ramping down smoothly on the PWM ESC |

A **tap** is: release (or roll off) the trigger, then engage it again. A shift is applied once the
trigger has been held steadily after the last tap. Speed is clamped between 1 and 5.

### Speeds (PWM ESC, 7S, N19 motor, tuned in water)

| Speed | Pulse | Use |
|---|---|---|
| 1 | 1650 µs | Hold position in slight current |
| 2 | 1750 µs | Slow, mild progression |
| 3 | 1825 µs | Slow cruise, tech config |
| 4 | 1885 µs | Cruise, tech config (default start) |
| 5 | 2000 µs | Max |

Below about 1650–1700 µs the N19 produces effectively no thrust underwater. Values are in
`lib/DPV/PWMController.cpp`. Analogue controller values are in `lib/DPV/AnalogueController.cpp`.

## Configuration

All settings are at the top of `src/main.cpp`.

| Setting | Options / default | Notes |
|---|---|---|
| `TRIGGER_TYPE` | `TRIGGER_TYPE_PULL`, `TRIGGER_TYPE_TWIST` (default) | Selects the timing profile below |
| `CONTROLLER_TYPE` | `CONTROLLER_TYPE_PWM` (default), `CONTROLLER_TYPE_ANALOGUE` | Analogue is bench tested only |
| `TRIGGER_SHIFT_DOWN` / `UP` / `MAX` | 1 / 2 / 3 taps | Swap DOWN and UP to put your most used shift on a single tap |
| `SPEED_COUNT`, `SPEED_START` | 5, 4 | The tuned speed tables apply only when `SPEED_COUNT` is 5 |
| `SPEED_RESTARTMEMORY_INTERVAL` | 1550 ms | Restart within this time after the motor stops resumes the last speed |

### Trigger timing

The off phase and the on phase of each tap are timed separately, so slower movements such as a
wrist roll-off on a twist grip still register as taps.

| | Pull trigger | Twist grip |
|---|---|---|
| `TRIGGER_RELEASE_TIMEOUT`: released longer than this stops the motor | 300 ms | 450 ms |
| `TRIGGER_SETTLE_TIME`: held this long after the last tap applies the shift | 300 ms | 500 ms |

If taps are missed, raise `TRIGGER_SETTLE_TIME` first. It only delays the shift. Keep
`TRIGGER_RELEASE_TIMEOUT` short, because it is also how long the motor runs on after you let go.

## Safety behaviour

- **Letting go stops the motor** after the release timeout.
- **A broken trigger wire reads as released**, so the motor stops.
- **Watchdog (8 s):** if the firmware freezes, the board resets. During the reset the ESC loses
  its signal and stops. After reboot (about 2 s for ESC arming) the motor stays off until the
  trigger is released and engaged again, even if it was held through the reset.
- The reset cause (watchdog or brown-out) is printed on the serial monitor at boot.

## Building and flashing

Requires [PlatformIO](https://platformio.org/) (VS Code extension or CLI).

```sh
pio run                 # build
pio run -t upload       # flash the Nano
pio device monitor      # serial monitor, 115200 baud: shows gestures, speeds and reset cause
```

## Code layout

| Path | Purpose |
|---|---|
| `src/main.cpp` | Configuration, gesture to speed mapping, main loop, watchdog |
| `lib/DPV/Trigger.*` | Trigger switch reading and tap gesture detection |
| `lib/DPV/Throttle.*` | Speed state, shifting and restart memory |
| `lib/DPV/BaseController.*` | Controller interface |
| `lib/DPV/PWMController.*` | RC PWM ESC output (arming, speed table, ramp-down) |
| `lib/DPV/AnalogueController.*` | Ebike analogue throttle output |
