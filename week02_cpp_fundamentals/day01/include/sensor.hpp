#ifndef SENSOR_HPP
#define SENSOR_HPP

#include "status.hpp"

class Sensor {
private:
  float temperature;

public:
  Sensor() : temperature(0.0f) {}

  Status setTemperature(float value);
  float getTemperature() const;
};

#endif