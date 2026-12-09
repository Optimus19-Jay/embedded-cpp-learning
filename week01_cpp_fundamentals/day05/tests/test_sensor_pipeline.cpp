#include <cstddef>
#include <gtest/gtest.h>

#include "sensor_pipeline.hpp"

TEST(SensorPipelineProcessSensorMessageTest, NullPointer) {
  SensorBuffer buffer = {};

  Status status = process_sensor_message(buffer, nullptr);

  ASSERT_EQ(status, Status::STATUS_NULL_POINTER);
}

TEST(SensorPipelineProcessSensorMessageTest, ValidPositiveTemperature) {
  SensorBuffer buffer = {};
  const char *message = "TEMP:25.0";

  Status status = process_sensor_message(buffer, message);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_EQ(buffer.counter, 1u);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[0], 25.0f);
}

TEST(SensorPipelineProcessSensorMessageTest, ValidNegativeTemperature) {
  SensorBuffer buffer = {};
  const char *message = "TEMP:-5.0";

  Status status = process_sensor_message(buffer, message);

  ASSERT_EQ(status, Status::STATUS_OK);
  EXPECT_EQ(buffer.counter, 1u);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[0], -5.0f);
}

TEST(SensorPipelineProcessSensorMessageTest, InvalidNonNumericTemperature) {
  SensorBuffer buffer = {};
  const char *message = "TEMP:ABC";

  Status status = process_sensor_message(buffer, message);

  ASSERT_EQ(status, Status::STATUS_INVALID_ARGUMENT);
  EXPECT_EQ(buffer.counter, 0u);
}

TEST(SensorPipelineProcessSensorMessageTest, BufferFullWithValidTemperature) {
  SensorBuffer buffer = {};
  const char *messages[] = {"TEMP:20.0", "TEMP:25.0", "TEMP:-5.0", "TEMP:23.05",
                            "TEMP:29.50"};

  for (const char *message : messages) {
    ASSERT_EQ(process_sensor_message(buffer, message), Status::STATUS_OK);
  }

  EXPECT_EQ(buffer.counter, SensorBuffer::CAPACITY);
  EXPECT_EQ(process_sensor_message(buffer, "TEMP:25.0"),
            Status::STATUS_BUFFER_FULL);
  EXPECT_EQ(buffer.counter, SensorBuffer::CAPACITY);

  const float expected[] = {20.0f, 25.0f, -5.0f, 23.05f, 29.50f};

  for (std::size_t i = 0; i < SensorBuffer::CAPACITY; ++i) {
    EXPECT_FLOAT_EQ(buffer.temperature_buffer[i], expected[i]);
  }
}

TEST(SensorPipelineProcessSensorMessageTest, BufferFullWithInvalidTemperature) {
  SensorBuffer buffer = {};
  const char *messages[] = {"TEMP:20.0", "TEMP:25.0", "TEMP:-5.0", "TEMP:23.05",
                            "TEMP:29.50"};

  for (const char *message : messages) {
    ASSERT_EQ(process_sensor_message(buffer, message), Status::STATUS_OK);
  }

  EXPECT_EQ(buffer.counter, SensorBuffer::CAPACITY);
  EXPECT_EQ(process_sensor_message(buffer, "TEMP:ABC"),
            Status::STATUS_INVALID_ARGUMENT);
  EXPECT_EQ(buffer.counter, SensorBuffer::CAPACITY);

  const float expected[] = {20.0f, 25.0f, -5.0f, 23.05f, 29.50f};

  for (std::size_t i = 0; i < SensorBuffer::CAPACITY; ++i) {
    EXPECT_FLOAT_EQ(buffer.temperature_buffer[i], expected[i]);
  }
}

TEST(SensorPipelineProcessSensorMessageTest,
     PartiallyFilledBufferWithInvalidTemperature) {
  SensorBuffer buffer = {};
  const char *messages[] = {"TEMP:20.0", "TEMP:25.0"};

  for (const char *message : messages) {
    ASSERT_EQ(process_sensor_message(buffer, message), Status::STATUS_OK);
  }

  EXPECT_EQ(process_sensor_message(buffer, "TEMP:ABC"),
            Status::STATUS_INVALID_ARGUMENT);
  EXPECT_EQ(buffer.counter, 2u);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[0], 20.0f);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[1], 25.0f);
}

TEST(SensorPipelineProcessSensorMessageTest,
     PartiallyFilledBufferWithValidTemperature) {
  SensorBuffer buffer = {};
  const char *messages[] = {"TEMP:20.0", "TEMP:25.0"};

  for (const char *message : messages) {
    ASSERT_EQ(process_sensor_message(buffer, message), Status::STATUS_OK);
  }

  EXPECT_EQ(process_sensor_message(buffer, "TEMP:-5.0"), Status::STATUS_OK);
  EXPECT_EQ(buffer.counter, 3u);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[0], 20.0f);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[1], 25.0f);
  EXPECT_FLOAT_EQ(buffer.temperature_buffer[2], -5.0f);
}
