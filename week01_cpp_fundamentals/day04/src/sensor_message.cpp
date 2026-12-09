#include <cerrno>
#include <cstdlib>
#include <cstring>

#include "sensor_message.hpp"

Status get_message_length(const char *message, std::size_t &message_length) {
  if (message == nullptr) {
    message_length = 0;
    return Status::STATUS_NULL_POINTER;
  }

  message_length = std::strlen(message);
  return Status::STATUS_OK;
}

Status validate_sensor_message(const char *message) {
  if (message == nullptr) {
    return Status::STATUS_NULL_POINTER;
  }

  std::size_t message_length;
  Status status = get_message_length(message, message_length);
  if (status != Status::STATUS_OK) {
    return status;
  }
  if (message_length > 5) {
    if (std::strncmp(message, "TEMP:", 5) != 0) {
      return Status::STATUS_INVALID_ARGUMENT;
    }
    return Status::STATUS_OK;
  }
  return Status::STATUS_INVALID_ARGUMENT;
}

Status parse_temperature(const char *message, float &temperature) {
  if (message == nullptr) {
    return Status::STATUS_NULL_POINTER;
  }

  Status status = validate_sensor_message(message);
  if (status != Status::STATUS_OK) {
    return status;
  }

  char *end = nullptr;
  float parsed_value = 0.0f;
  errno = 0;

  parsed_value = std::strtof(message + 5, &end);
  if (errno == ERANGE) {
    return Status::STATUS_ERROR;
  }
  if (end == message + 5) {
    return Status::STATUS_INVALID_ARGUMENT;
  }
  if (*end != '\0') {
    return Status::STATUS_INVALID_ARGUMENT;
  }

  temperature = parsed_value;
  return Status::STATUS_OK;
}