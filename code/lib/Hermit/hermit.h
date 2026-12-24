#ifndef hermit_h
#define hermit_h

#include <Arduino.h>

// Lantern: a plain LED switched by an NPN transistor
#define LANTERN_PIN             2

// Battery: 2S pack through a divider, 10k to the pack and 4.7k to GND
#define BATTERY_PIN             1
#define BATTERY_DIVIDER         ((10.0 + 4.7) / 4.7)
#define BATTERY_FULL_VOLTS      8.4
#define BATTERY_EMPTY_VOLTS     6.4
#define BATTERY_MIN_VALID_VOLTS 4.0     // Below this the divider is probably not fitted

// INMP441 I2S microphone, with L/R tied to GND (left channel)
#define MIC_WS_PIN              48
#define MIC_SCK_PIN             47
#define MIC_SD_PIN              21
#define MIC_SAMPLE_RATE         16000

// Starts the lantern flicker and the microphone, each in its own task,
// so they keep going while a gait blocks the main loop.
void hermitBegin();

float readBatteryVolts();

// 0 to 100, or -1 when there is no usable reading.
// Linear in voltage, so it is only a rough guide to the charge left.
int batteryPercentFromVolts(float volts);

// Loudness of the last 64 ms in dB relative to full scale:
// 0 is the loudest possible, about -26 is 94 dB SPL, -120 means no signal.
float readSoundLevel();

// Battery and sound level as JSON
String hermitStatusJson();

#endif
