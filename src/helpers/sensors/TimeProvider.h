#pragma once

#include "Mesh.h"

class TimeProvider {
protected:
  bool _time_sync_needed = true;

public:
  virtual void syncTime() { _time_sync_needed = true; }
  virtual bool waitingTimeSync() { return _time_sync_needed; }
  virtual long getTimestamp() = 0;
  virtual void reset() = 0;
  virtual void begin() = 0;
  virtual void stop() = 0;
  virtual void loop() = 0;
  virtual bool isEnabled() = 0;
};
