add_library(sensor_message STATIC
    src/sensor_message.cpp
)

target_include_directories(sensor_message
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/common/include
)

target_compile_options(sensor_message
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

find_package(GTest REQUIRED)

include(GoogleTest)

add_executable(sensor_message_tests
    tests/test_sensor_message.cpp
)

target_link_libraries(sensor_message_tests
    PRIVATE
        sensor_message
        GTest::gtest_main
)

target_compile_options(sensor_message_tests
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

gtest_discover_tests(sensor_message_tests)
