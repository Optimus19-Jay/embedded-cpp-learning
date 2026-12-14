# Week 02 – Intermediate C++ for Embedded Development

## Overview

This week focuses on object-oriented programming and intermediate C++ concepts through practical exercises related to embedded software development.

The goal is to understand how to design reusable, maintainable, and reliable C++ components using classes, objects, encapsulation, constructors, destructors, and resource management.

## Learning Objectives

By the end of this week, the objectives are to:

- Understand classes and objects.
- Apply encapsulation using public and private access control.
- Understand constructors and member initializer lists.
- Understand object initialization and lifetime.
- Implement getters and setters with controlled access to internal state.
- Apply const correctness to class member functions.
- Understand destructors and object cleanup.
- Understand stack and heap allocation.
- Learn Resource Acquisition Is Initialization (RAII).
- Understand resource ownership and lifetime management.
- Explore copy and move semantics.
- Apply defensive programming in object-oriented designs.
- Organize reusable C++ classes into separate header and source files.
- Build and integrate class-based components using CMake.
- Write automated unit tests using GoogleTest.
- Apply object-oriented design to practical embedded firmware scenarios.

## Lessons

| Lesson | Topic | Status |
|---|---|---|
| Day 01 | Classes, Objects and Encapsulation | Completed |
| Day 02 | Constructors, Destructors and Object Lifetime | Planned |
| Day 03 | RAII and Resource Management | Planned |
| Day 04 | Copy and Move Semantics | Planned |
| Day 05 | Practical Embedded C++ Integration | Planned |

## Concepts Practised

### C++ Fundamentals

- Classes and objects.
- Public and private access specifiers.
- Encapsulation and data hiding.
- Default constructors.
- Parameterized constructors.
- Member initializer lists.
- Member initialization order.
- Default member initializers.
- Getters and setters.
- Const member functions.
- Object initialization and state management.
- Destructors and object lifetime.
- Stack and heap allocation.
- RAII and resource ownership.
- Copy constructors and copy assignment.
- Move constructors and move assignment.
- Defensive programming and input validation.
- Floating-point validation using `std::isfinite()`.

### Project Organization

- Header and source file separation.
- Class declarations and member function definitions.
- Reusable class interfaces.
- Organizing independent lesson modules.
- Lesson-level CMake configuration.
- Static library creation and linking.
- Integrating lesson modules into the root CMake project.
- Reusing shared components across lessons.

### Testing and Validation

- GoogleTest test cases using `TEST`.
- Testing constructors and default initialization.
- Testing getters and setters.
- Testing valid and invalid inputs.
- Boundary-value testing.
- Floating-point validation.
- Testing NaN and infinity.
- Verifying object state preservation after failed operations.
- Testing object lifetime and destructor behaviour.
- Testing resource management and cleanup.
- Testing copy and move operations.
- Running tests through CTest.
- Compiler warnings and sanitizer validation.

## Development Environment

The development environment and tool versions are documented in the root README.

The project continues using:

- C++17
- GCC
- CMake
- Ninja
- GoogleTest
- GDB
- AddressSanitizer (ASan)
- UndefinedBehaviorSanitizer (UBSan)

## Weekly Progress

| Area | Progress |
|---|---|
| Day 01 implementation | Completed |
| Day 01 unit tests | 5 passed |
| Day 02 implementation | Planned |
| Day 02 unit tests | TBD |
| Day 03 implementation | Planned |
| Day 03 unit tests | TBD |
| Day 04 implementation | Planned |
| Day 04 unit tests | TBD |
| Day 05 implementation | Planned |
| Day 05 unit tests | TBD |
| Normal build | Successful |
| Total registered tests | 49 passed |
| ASan and UBSan validation | 49 passed |

Day01 tests cover:
- Default temperature initialization.
- Normal positive and negative temperature values.
- Accepted temperature boundaries.
- Rejection of out-of-range values.
- Rejection of NaN and infinity.
- Preservation of the previous valid temperature after invalid updates.

## Next Steps

- Explore constructors and destructors in greater depth.
- Understand object lifetime and initialization.
- Practise RAII and resource management.
- Learn copy and move semantics.
- Apply object-oriented design to practical embedded firmware components.
- Continue applying modular design, defensive programming, and automated testing.
