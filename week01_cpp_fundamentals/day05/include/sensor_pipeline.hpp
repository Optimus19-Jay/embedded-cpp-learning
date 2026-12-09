#ifndef SENSOR_PIPELINE_HPP
#define SENSOR_PIPELINE_HPP

#include "sensor_buffer.hpp"

Status process_sensor_message(SensorBuffer &buffer, const char *message);

#endif