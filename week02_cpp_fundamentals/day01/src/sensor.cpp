#include <cmath>

#include "sensor.hpp"

Status Sensor::setTemperature(float value) {

  if (!std::isfinite(value) || (value < -40.0f) || (value > 125.0f)) {
    return Status::STATUS_INVALID_ARGUMENT;
  }

  temperature = value;
  return Status::STATUS_OK;
}

float Sensor::getTemperature() const { return temperature; }