#include <cstring>
#include <gtest/gtest.h>

#include "sensor_message.hpp"

TEST(SensorMessageGetMessageLengthTest, NullPointer) {
  std::size_t message_length = 100;

  Status status = get_message_length(nullptr, message_length);

  ASSERT_EQ(status, Status::STATUS_NULL_POINTER);
  EXPECT_EQ(message_length, 0u);
}

TEST(SensorMessageGetMessageLengthTest, ValidMessage) {
  const char *message = "TEMP:25.5";
  std::size_t message_length = 0;

  Status status = get_message_length(message, message_length);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_EQ(message_length, std::strlen(message));
}

TEST(SensorMessageGetMessageLengthTest, EmptyMessage) {
  const char *message = "";
  std::size_t message_length = 100;

  Status status = get_message_length(message, message_length);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_EQ(message_length, 0u);
}

TEST(SensorMessageValidateSensorMessageTest, NullPointer) {
  Status status = validate_sensor_message(nullptr);

  ASSERT_EQ(status, Status::STATUS_NULL_POINTER);
}

TEST(TestSensorMessageValidateSensorMessageTest, ValidMessage) {
  const char *message = "TEMP:25.5";
  Status status = validate_sensor_message(message);

  ASSERT_EQ(status, Status::STATUS_OK);
}

TEST(SensorMessageValidateSensorMessageTest, InvalidMessage) {
  const char *message = "HUM:25.5";
  Status status = validate_sensor_message(message);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
}

TEST(SensorMessageValidateSensorMessageTest, ShortMessage) {
  const char *message = "TEMP";
  Status status = validate_sensor_message(message);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
}

TEST(SensorMessageValidateSensorMessageTest, MissingValue) {
  const char *message = "TEMP:";
  Status status = validate_sensor_message(message);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
}

TEST(SensorMessageValidateSensorMessageTest, NonNumericValue) {
  const char *message = "TEMP:ABC";
  Status status = validate_sensor_message(message);

  ASSERT_EQ(status, Status::STATUS_OK);
}

TEST(SensorMessageParseTemperatureTest, NullPointer) {
  float temperature = 0.0f;
  Status status = parse_temperature(nullptr, temperature);

  ASSERT_EQ(status, Status::STATUS_NULL_POINTER);
}

TEST(SensorMessageParseTemperatureTest, ValidPostiveTemperature) {
  const char *message = "TEMP:25.5";
  float temperature = 0.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_FLOAT_EQ(temperature, 25.5f);
}

TEST(SensorMessageParseTemperatureTest, ValidNegativeTemperature) {
  const char *message = "TEMP:-5.5";
  float temperature = 0.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_FLOAT_EQ(temperature, -5.5f);
}

TEST(SensorMessageParseTemperatureTest, NonNumericTemperature) {
  const char *message = "TEMP:ABC";
  float temperature = 99.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
  EXPECT_FLOAT_EQ(temperature, 99.0f);
}

TEST(SensorMessageParseTemperatureTest, NumericTemperatureWithExtraCharacters) {
  const char *message = "TEMP:25.5ABC";
  float temperature = 99.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
  EXPECT_FLOAT_EQ(temperature, 99.0f);
}

TEST(SensorMessageParseTemperatureTest, ValidZeroTemperature) {
  const char *message = "TEMP:0.0";
  float temperature = 90.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_FLOAT_EQ(temperature, 0.0f);
}

TEST(SensorMessageParseTemperatureTest, InvalidTemperature) {
  const char *message = "TEMP:";
  float temperature = 99.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
  EXPECT_FLOAT_EQ(temperature, 99.0f);
}

TEST(SensorMessageParseTemperatureTest, TemperatureOverflow) {
  const char *message = "TEMP:1e39";
  float temperature = 99.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_ERROR);
  EXPECT_FLOAT_EQ(temperature, 99.0f);
}

TEST(SensorMessageParseTemperatureTest, TemperatureUnderflow) {
  const char *message = "TEMP:-1e46";
  float temperature = 99.0f;

  Status status = parse_temperature(message, temperature);

  ASSERT_EQ(status, Status::STATUS_ERROR);
  EXPECT_FLOAT_EQ(temperature, 99.0f);
}