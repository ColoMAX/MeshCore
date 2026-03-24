#pragma once

#include "Mesh.h"
#include "TimeProvider.h"

class LocationProvider : public TimeProvider {
public:
  virtual bool isValid() = 0;
  virtual long getLatitude() = 0;
  virtual long getLongitude() = 0;
  virtual long getAltitude() = 0;
  virtual long satellitesCount() = 0;
  virtual void sendSentence(const char *sentence);
};
