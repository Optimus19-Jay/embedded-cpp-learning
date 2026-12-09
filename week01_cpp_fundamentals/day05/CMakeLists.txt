add_library(sensor_pipeline STATIC
    src/sensor_pipeline.cpp
)

target_include_directories(sensor_pipeline
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/common/include
)

target_link_libraries(sensor_pipeline
    PUBLIC
        sensor_buffer
        sensor_message
)

target_compile_options(sensor_pipeline
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

find_package(GTest REQUIRED)

include(GoogleTest)

add_executable(sensor_pipeline_tests
    tests/test_sensor_pipeline.cpp
)

target_link_libraries(sensor_pipeline_tests
    PRIVATE
        sensor_pipeline
        GTest::gtest_main
)

target_compile_options(sensor_pipeline_tests
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

gtest_discover_tests(sensor_pipeline_tests)