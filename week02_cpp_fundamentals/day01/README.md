# Day 01 – Classes, Objects and Encapsulation

## 1. Overview

This lesson introduces the fundamentals of object-oriented programming in C++. A `Sensor` class is implemented to encapsulate temperature data and provide controlled access through public member functions.

The exercise focuses on class structure, constructors, access specifiers, member functions, and basic defensive programming.

## 2. Learning Objectives

- Understand the relationship between classes and objects.
- Use `private` and `public` access specifiers.
- Encapsulate data within a class.
- Initialize class members using a constructor and member initializer list.
- Implement public setter and getter methods.
- Use `const` member functions.
- Validate input before modifying object state.
- Write unit tests for class behaviour.

## 3. Requirements

- C++17-compatible compiler (GCC 13.3.0)
- CMake 3.28.3
- Ninja 1.11.1
- GoogleTest 1.14.0
- GDB 15.1
- AddressSanitizer (ASan)
- UndefinedBehaviorSanitizer (UBSan)

## 4. Project Structure

```text
week02_cpp_fundamentals/
└── day01/
    ├── CMakeLists.txt
    ├── include/
    │   └── sensor.hpp
    ├── src/
    │   └── sensor.cpp
    └── tests/
        └── test_sensor.cpp
```

## 5. Design and Implementation

### 5.1 Sensor Class

Implemented a `Sensor` class with a private temperature member.

The class provides public methods to update and retrieve the temperature, preventing direct external modification of its internal state.

### 5.2 Constructor

Implemented a default constructor using a member initializer list to initialize the temperature to `0.0f`.

### 5.3 Temperature Update

Implemented `setTemperature()` to validate incoming temperature values before updating the object's internal state.

Accepted temperature range:

- Minimum: -40.0 °C
- Maximum: 125.0 °C

The function returns an appropriate `Status` value depending on whether the input is valid.

### 5.4 Temperature Retrieval

Implemented `getTemperature()` as a `const` member function because retrieving the temperature does not modify the object's state.

### 5.5 Defensive Programming

Used `std::isfinite()` to reject NaN and infinity values before performing range validation.

Invalid input does not modify the previously stored temperature.

## 6. Build System

The project uses CMake and Ninja for configuration and compilation.

Configure the project:

```bash
cmake -S . -B build -G Ninja
```

Build the project:

```bash
cmake --build build
```

Run all unit tests:

```bash
ctest --test-dir build --output-on-failure
```

Run only Day01 tests:

```bash
ctest --test-dir build -R "SensorSetTemperatureTest" --output-on-failure
```

## 7. Unit Testing

GoogleTest is used to validate the `Sensor` class behaviour.

| Test Case | Description |
|---|---|
| `NormalTemperatureRanges` | Verifies valid positive and negative temperature values. |
| `DefaultInitialization` | Verifies that the constructor initializes temperature to 0.0 °C. |
| `AcceptsRangeBoundaries` | Verifies acceptance of -40.0 °C and 125.0 °C. |
| `RejectsOutOfRangeValuesWithoutChangingTemperature` | Verifies rejection of out-of-range values without modifying stored temperature. |
| `RejectsNonFiniteValues` | Verifies rejection of NaN and positive/negative infinity. |

**Day01 test results:** 5 tests passed.

**Complete project test results:** 49 tests passed (44 from Week01 and 5 from Week02 Day01).

## 8. Compiler Warnings and Sanitizer Testing

The project is compiled with the following warning flags:

- `-Wall`
- `-Wextra`
- `-Wpedantic`

AddressSanitizer and UndefinedBehaviorSanitizer were used to validate the project.

Configure the sanitizer build:

```bash
cmake -S . -B build-sanitize -G Ninja \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer" \
  -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
```

Build with sanitizers:

```bash
cmake --build build-sanitize
```

Run Day01 sanitizer tests:

```bash
ctest --test-dir build-sanitize -R "SensorSetTemperatureTest" --output-on-failure
```

Run the complete sanitizer test suite:

```bash
ctest --test-dir build-sanitize --output-on-failure
```

**Results:**
- Normal build: successful.
- Normal test suite: 49 tests passed.
- Sanitizer build: successful.
- ASan/UBSan test suite: all 49 tests passed.
- No sanitizer errors reported.

## 9. Key Takeaways

- Classes provide a way to organize data and behaviour together.
- Encapsulation protects internal object state.
- Constructors establish a valid initial object state.
- Member initializer lists initialize class members.
- `const` member functions communicate that an operation does not modify object state.
- Input validation helps maintain object integrity.
- Unit testing and sanitizers improve software reliability.

## 10. Completion Status

**Day01 – Classes, Objects and Encapsulation: Completed**

The `Sensor` class was implemented and tested successfully. All 49 project tests passed in both the normal and sanitizer builds.