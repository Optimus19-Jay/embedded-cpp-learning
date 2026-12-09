# Week 01 – C++ Fundamentals

## Overview

This week focuses on building a foundation in modern C++ through practical exercises related to embedded software development.

The goal is to understand fundamental C++ concepts and apply them to small firmware-oriented examples.

## Learning Objectives

By the end of this week, the objectives are to:

- Understand the basic structure of a C++ program.
- Work with variables, data types, and type safety.
- Understand `enum class` and scoped enumerations.
- Use structures to represent firmware and sensor data.
- Understand pointers, references, and `const` correctness.
- Perform safe pointer handling and null-pointer validation.
- Separate declarations and implementations using header and source files.
- Organize code into reusable modules.
- Build projects using CMake and Ninja.
- Write unit tests using GoogleTest.
- Use compiler warnings and sanitizers for validation.
- Work with C-style arrays and `std::array` for fixed-size data storage.
- Implement safe array indexing and fixed-size buffer operations.
- Understand C-style strings and null termination.
- Use string handling functions such as strlen() and strncmp().
- Perform safe numeric conversion using strtof().
- Handle conversion errors, floating-point overflow, and underflow.
- Apply defensive input validation and error handling.
- Integrate independently developed C++ modules.
- Understand CMake target dependencies and static library reuse.
- Implement error propagation between software modules.
- Develop and test an end-to-end sensor data processing pipeline.

## Lessons

| Lesson | Topic | Status |
|---|---|---|
| Day 01 | Firmware Configuration Management | Completed |
| Day 02 | Pointers, References and Pointer Safety | Completed |
| Day 03 | Arrays and Fixed-Size Sensor Buffers | Completed |
| Day 04 | C++ Strings and Safe Character Buffers | Completed |
| Day 05 | Sensor Data Pipeline Integration | Completed |

## Concepts Practised

### C++ Fundamentals

- Structures and member variables.
- Fixed-width integer types using `<cstdint>`.
- Scoped enumerations using `enum class`.
- Functions returning status values.
- References and `const` correctness.
- Pointers, addresses, and dereferencing.
- `nullptr` and null-pointer validation.
- Local constants using `constexpr`.
- C-style arrays and `std::array`.
- Fixed-size storage and compile-time capacity.
- Zero-based array indexing.
- Array size and bounds validation.
- Passing arrays and structures by reference and constant reference.
- Output reference parameters.
- Buffer capacity and boundary checks.
- C-style strings and null termination ('\0').
- String length calculation using std::strlen().
- String prefix comparison using std::strncmp().
- Pointer arithmetic and pointer-to-pointer parameters.
- Numeric conversion using std::strtof().
- Conversion end-pointer validation.
- Scientific notation for floating-point values.
- Floating-point range error handling using errno and ERANGE.
- Error propagation between functions.
- Reusing existing module interfaces.
- Integrating parsing and fixed-size buffer operations.
- Preserving buffer state when processing fails.

### Project Organization

- Header and source file separation.
- Shared headers under `common/include`.
- Static library creation.
- Executable linking.
- Lesson-level CMake configuration.
- Organizing independent lesson modules.
- Integrating lesson modules into the root CMake project.
- Linking dependent static libraries using CMake.
- Reusing existing libraries instead of duplicating implementation code.

### Testing and Validation

- GoogleTest fixtures using `TEST_F`.
- GoogleTest test cases using `TEST`.
- Testing valid and invalid inputs.
- Boundary-value testing.
- Pointer safety testing.
- Running tests through CTest.
- Compiler warnings and sanitizer builds.
- Testing fixed-size sensor buffers.
- Testing buffer-full conditions.
- Testing valid, unpopulated, and out-of-capacity indexes.
- Verifying output parameters remain unchanged after failed operations.
- Testing string length and prefix validation.
- Testing positive, negative, and zero temperature conversion.
- Testing non-numeric input and trailing invalid characters.
- Testing floating-point overflow and underflow.
- Integration testing across multiple modules.
- Testing error propagation and buffer preservation.
- Testing valid and invalid messages when buffers are full or partially filled.

## Development Environment

The development environment and tool versions are documented in the root README.

## Weekly Progress

| Area | Progress |
|---|---|
| Day 01 implementation | Completed |
| Day 01 unit tests | 9 passed |
| Day 02 implementation | Completed |
| Day 02 unit tests | 2 passed |
| Day 03 implementation | Completed |
| Day 03 unit tests | 7 passed |
| Day 04 implementation | Completed |
| Day 04 unit tests | 18 passed |
| Day 05 implementation | Completed |
| Day 05 unit tests | 8 passed |
| Normal build | Successful |
| Total registered tests | 44 passed |
| ASan and UBSan validation | Successful |

AddressSanitizer (ASan) and UndefinedBehaviorSanitizer (UBSan) validation was completed successfully for all 44 registered tests.

Progress is tracked through the individual lesson directories. Each lesson has its own README documenting its requirements, implementation, architecture, and test coverage.

## Next Steps

- Review and consolidate the concepts learned throughout Week01.
- Continue with Week02 and build on the C++ fundamentals established during this week.
- Explore more advanced C++ features relevant to embedded software development.
- Continue applying modular design, defensive programming, and automated testing in practical firmware-oriented exercises.