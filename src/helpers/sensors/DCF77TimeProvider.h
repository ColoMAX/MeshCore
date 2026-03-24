#pragma once

#include "TimeProvider.h"

#include <DCF77.h>
#include <RTClib.h>
#include <helpers/RefCountedDigitalPin.h>

#ifndef DCF_PIN
#ifdef PIN_DCF_PIN
#define DCF_PIN PIN_DCF_PIN
#else
#define DCF_PIN (-1)
#endif
#endif

class DCF77TimeProvider : public TimeProvider {

  DCF77 dcf;
  mesh::RTCClock *_clock;
  RefCountedDigitalPin *_peripher_power;
  int _pin_en;
  long next_check = 0;

public:
  DCF77TimeProvider(mesh::RTCClock *clock = NULL, int pin_en = DCF_PIN,
                    RefCountedDigitalPin *peripher_power = NULL)
      : dcf(pin_en, digitalPinToInterrupt(pin_en)), _pin_en(pin_en), _clock(clock),
        _peripher_power(peripher_power) {

    if (_pin_en != -1) {
      pinMode(_pin_en, INPUT_PULLUP);
    }
  }

  void begin() override {
    if (_peripher_power) _peripher_power->claim();
    dcf.Start();
  }

  void stop() override {
    dcf.Stop();
    if (_peripher_power) _peripher_power->release();
  }

  bool isEnabled() override { return true; }

  void syncTime() override { TimeProvider::syncTime(); }

  long getTimestamp() override {
    // TODO determine if we need ot use this or UTC time, or something else?? to update the RTC clock
    // (setCurrentTime).
    return dcf.getTime();
  }
  void reset() override {}

  void loop() override {

    if (millis() > next_check) {
      next_check = millis() + 1000;
      if (_time_sync_needed) {
        if (_clock != NULL) {
          long time = getTimestamp();
          if (time != 0) _clock->setCurrentTime(time);
          _time_sync_needed = false;
        }
      }
    }
  }
};
