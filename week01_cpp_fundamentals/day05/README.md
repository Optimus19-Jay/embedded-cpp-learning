# Day05 – Sensor Data Pipeline Integration

## Overview

Day05 integrates the fixed-size sensor buffer developed in Day03 with the sensor message parser developed in Day04.

The exercise implements a sensor data pipeline that receives temperature messages, validates and parses them, and stores successfully parsed readings in a fixed-size buffer.

Example input messages:

- `TEMP:25.0`
- `TEMP:-5.0`

## Learning Objectives

- Integrate independently developed C++ modules.
- Reuse existing static libraries.
- Understand dependencies between CMake targets.
- Apply references and pointers across module interfaces.
- Implement error propagation.
- Preserve buffer state when processing fails.
- Write integration tests using GoogleTest.

## Design and Implementation

### process_sensor_message()

Public interface:

`Status process_sensor_message(SensorBuffer &buffer, const char *message);`

Responsibilities:

1. Check the input message pointer.
2. Parse the temperature using `parse_temperature()`.
3. Propagate parsing errors without modifying the buffer.
4. Store the parsed temperature using `add_reading()`.
5. Return the status from the buffer insertion operation.

### Processing Flow

`Sensor message → Temperature parsing → Buffer insertion`

The buffer is modified only after successful parsing.

### Error Handling

| Condition | Expected status |
|---|---|
| Null message pointer | `STATUS_NULL_POINTER` |
| Invalid numeric input | `STATUS_INVALID_ARGUMENT` |
| Full sensor buffer | `STATUS_BUFFER_FULL` |
| Successful processing | `STATUS_OK` |

## Module Dependencies

Day05 reuses the existing libraries:

- `sensor_buffer` – Day03
- `sensor_message` – Day04

The `sensor_pipeline` library links both dependencies through CMake.

## Unit and Integration Testing

GoogleTest verifies the combined behaviour of the parser and buffer.

Test coverage includes:

- Null pointer handling.
- Positive temperature processing.
- Negative temperature processing.
- Invalid non-numeric temperature.
- Full buffer with valid input.
- Full buffer with invalid input.
- Partially filled buffer with invalid input.
- Partially filled buffer with valid input.

**Total Day05 tests: 8**

## Build and Testing

Configure and build:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

Run Day05 tests:

```bash
ctest --test-dir build -R "SensorPipeline" --output-on-failure
```

Run the complete Week01 test suite:

```bash
ctest --test-dir build --output-on-failure
```

## Sanitizer Testing

The complete Week01 project was tested with:

- AddressSanitizer (ASan)
- UndefinedBehaviorSanitizer (UBSan)

All 44 tests passed with sanitizers enabled.

## Key Takeaways

- Existing C++ modules can be reused through static library dependencies.
- Separating parsing from storage improves modularity.
- Error propagation preserves meaningful failure information.
- Invalid messages must not modify the sensor buffer.
- Integration tests verify the behaviour of multiple modules working together.

## Completion Status

**Day05 – Sensor Data Pipeline Integration: Completed**

- [x] Sensor pipeline interface implemented.
- [x] Parser integrated with the sensor buffer.
- [x] Error propagation implemented.
- [x] Eight integration tests passed.
- [x] Full Week01 test suite: 44 tests passed.
- [x] AddressSanitizer testing passed.
- [x] UndefinedBehaviorSanitizer testing passed.