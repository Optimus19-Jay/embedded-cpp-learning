#include <gtest/gtest.h>
#include <limits>

#include "sensor.hpp"

TEST(SensorSetTemperatureTest, NormalTemperatureRanges) {
  Sensor sensor;

  ASSERT_EQ(sensor.setTemperature(25.05f), Status::STATUS_OK);
  EXPECT_FLOAT_EQ(sensor.getTemperature(), 25.05f);

  ASSERT_EQ(sensor.setTemperature(-25.50f), Status::STATUS_OK);
  EXPECT_FLOAT_EQ(sensor.getTemperature(), -25.50f);
}

TEST(SensorSetTemperatureTest, DefaultInitialization) {
  Sensor sensor;

  EXPECT_FLOAT_EQ(sensor.getTemperature(), 0.0f);
}

TEST(SensorSetTemperatureTest, AcceptsRangeBoundaries) {
  Sensor sensor;

  ASSERT_EQ(sensor.setTemperature(-40.0f), Status::STATUS_OK);
  EXPECT_FLOAT_EQ(sensor.getTemperature(), -40.0f);

  ASSERT_EQ(sensor.setTemperature(125.0f), Status::STATUS_OK);
  EXPECT_FLOAT_EQ(sensor.getTemperature(), 125.0f);
}

TEST(SensorSetTemperatureTest,
     RejectsOutOfRangeValuesWithoutChangingTemperature) {
  Sensor sensor;

  ASSERT_EQ(sensor.setTemperature(20.0f), Status::STATUS_OK);

  EXPECT_EQ(sensor.setTemperature(-40.1f), Status::STATUS_INVALID_ARGUMENT);
  EXPECT_FLOAT_EQ(sensor.getTemperature(), 20.0f);

  EXPECT_EQ(sensor.setTemperature(125.1f), Status::STATUS_INVALID_ARGUMENT);
  EXPECT_FLOAT_EQ(sensor.getTemperature(), 20.0f);
}

TEST(SensorSetTemperatureTest, RejectsNonFiniteValues) {
  Sensor sensor;
  const float invalid_values[] = {
      std::numeric_limits<float>::quiet_NaN(),
      std::numeric_limits<float>::infinity(),
      -std::numeric_limits<float>::infinity(),
  };

  for (float value : invalid_values) {
    EXPECT_EQ(sensor.setTemperature(value), Status::STATUS_INVALID_ARGUMENT);
    EXPECT_FLOAT_EQ(sensor.getTemperature(), 0.0f);
  }
}