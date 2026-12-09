#include "sensor_pipeline.hpp"
#include "sensor_message.hpp"

Status process_sensor_message(SensorBuffer &buffer, const char *message) {
  if (message == nullptr) {
    return Status::STATUS_NULL_POINTER;
  }

  float temperature = 0.0f;

  Status status = parse_temperature(message, temperature);
  if (status != Status::STATUS_OK) {
    return status;
  }

  return add_reading(buffer, temperature);
}