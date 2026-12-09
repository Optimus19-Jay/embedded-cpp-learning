# Day04 – C++ Strings and Safe Character Buffers

## Overview

Day04 focuses on C-style string handling, safe character buffer processing, input validation, and numeric conversion in C++.

The practical exercise implements a sensor message parser that processes UART-style temperature messages such as:

- `TEMP:25.5`
- `TEMP:-5.5`
- `TEMP:0.0`

The parser validates incoming messages, extracts temperature values, and handles invalid input and floating-point range errors.

## Learning Objectives

- Understand C-style strings and null termination (`'\0'`).
- Use `const char*` for read-only string parameters.
- Understand `std::size_t` for string lengths.
- Use `std::strlen()` and `std::strncmp()`.
- Understand pointer arithmetic and pointer-to-pointer parameters.
- Use references as output parameters.
- Convert strings into floating-point values using `std::strtof()`.
- Detect incomplete conversions and trailing invalid characters.
- Handle floating-point overflow and underflow using `errno` and `ERANGE`.
- Apply defensive input validation and error handling.
- Write unit tests using GoogleTest.

## Requirements

- C++17
- CMake
- Ninja
- GCC/G++
- GoogleTest
- AddressSanitizer (ASan)
- UndefinedBehaviorSanitizer (UBSan)

## Project Structure

```text
day04/
├── CMakeLists.txt
├── README.md
├── include/
│   └── sensor_message.hpp
├── src/
│   └── sensor_message.cpp
└── tests/
    └── test_sensor_message.cpp
```

## Design and Implementation

### get_message_length()

Calculates the length of a C-style string using `std::strlen()`.

Function responsibilities:
- Checks for null pointers.
- Sets the output length to zero for a null pointer.
- Returns `STATUS_NULL_POINTER` for invalid pointers.
- Stores the calculated string length through a reference parameter.
- Returns `STATUS_OK` on success.

### validate_sensor_message()

Validates the structure of incoming temperature messages.

Expected message prefix: `TEMP:`

Function responsibilities:
- Checks for null pointers.
- Retrieves the message length.
- Ensures that the message contains at least one character after the prefix.
- Uses `std::strncmp()` to compare the first five characters.
- Rejects messages with an invalid prefix or insufficient length.

Numeric validation is intentionally handled separately by `parse_temperature()`.

### parse_temperature()

Extracts and converts the temperature value from a validated sensor message.

Uses `std::strtof()` to convert the numeric portion into a `float`.

Function responsibilities:
- Validates the input message.
- Uses pointer arithmetic (`message + 5`) to access the temperature portion.
- Uses the `end` pointer returned by `std::strtof()` to identify where conversion stopped.
- Detects cases where no characters were converted.
- Rejects trailing invalid characters.
- Uses `errno` and `ERANGE` to detect floating-point range errors.
- Updates the output temperature only after successful conversion.

### Error Handling

The implementation uses the shared `Status` enum from `common/include/status.hpp`.

| Condition | Status |
|---|---|
| Null pointer | `STATUS_NULL_POINTER` |
| Invalid message format | `STATUS_INVALID_ARGUMENT` |
| Invalid numeric input | `STATUS_INVALID_ARGUMENT` |
| Floating-point overflow/underflow | `STATUS_ERROR` |
| Successful operation | `STATUS_OK` |

## Build System

Day04 is integrated into the root CMake project using:

```cmake
add_subdirectory(week01_cpp_fundamentals/day04)
```

The module builds a static library named `sensor_message` and a GoogleTest executable named `sensor_message_tests`.

Build commands:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Unit Testing

GoogleTest is used to verify the functionality of the sensor message parser.

Test coverage includes:

- Null pointer handling.
- Valid and empty strings.
- String length calculation.
- Valid and invalid message prefixes.
- Messages shorter than the required prefix.
- Missing temperature values.
- Positive and negative temperatures.
- Zero temperature.
- Non-numeric temperature input.
- Trailing invalid characters.
- Floating-point overflow.
- Floating-point underflow.
- Output parameter preservation when parsing fails.

**Total Day04 tests: 18**

Run Day04 tests:

```bash
ctest --test-dir build -R "SensorMessage" --output-on-failure
```

Run the complete Week01 test suite:

```bash
ctest --test-dir build --output-on-failure
```

## Compiler Warnings and Sanitizer Testing

Compiler warnings enabled:

- `-Wall`
- `-Wextra`
- `-Wpedantic`

AddressSanitizer and UndefinedBehaviorSanitizer are used to detect memory-related errors and undefined behaviour.

Configure the sanitizer build:

```bash
cmake -S . -B build-sanitize -G Ninja \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
```

Build and run tests:

```bash
cmake --build build-sanitize
ctest --test-dir build-sanitize --output-on-failure
```

## Key Takeaways

- C-style strings use null termination to mark the end of a string.
- `std::size_t` is the appropriate type for representing string lengths.
- Pointer arithmetic provides access to specific positions in a character buffer.
- References provide a convenient mechanism for output parameters.
- `std::strtof()` supports numeric conversion, including scientific notation.
- The end pointer helps detect incomplete conversions and trailing characters.
- `errno` and `ERANGE` help identify floating-point range errors.
- Separating message validation from numeric conversion improves modularity.
- Output parameters should remain unchanged when an operation fails.

## Completion Status

**Day04 – C++ Strings and Safe Character Buffers: Completed**

- [x] Sensor message length calculation
- [x] Sensor message validation
- [x] Temperature parsing
- [x] Error handling and input validation
- [x] Unit tests implemented
- [x] All 18 Day04 tests passed
- [x] Full Week01 test suite: 36 tests passed
- [x] AddressSanitizer testing passed
- [x] UndefinedBehaviorSanitizer testing passed
