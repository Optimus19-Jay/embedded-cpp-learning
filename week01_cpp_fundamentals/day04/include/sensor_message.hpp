#ifndef SENSOR_MESSAGE_HPP
#define SENSOR_MESSAGE_HPP

#include <cstddef>

#include "status.hpp"

Status get_message_length(const char *message, std::size_t &message_length);

Status validate_sensor_message(const char *message);

Status parse_temperature(const char *message, float &temperature);

#endif