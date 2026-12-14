add_library(sensor STATIC
    src/sensor.cpp
)

target_include_directories(sensor
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/common/include
)

target_compile_options(sensor
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

find_package(GTest REQUIRED)

include(GoogleTest)

add_executable(sensor_tests
    tests/test_sensor.cpp
)

target_link_libraries(sensor_tests
    PRIVATE
        sensor
        GTest::gtest_main
)

target_compile_options(sensor_tests
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

gtest_discover_tests(sensor_tests)