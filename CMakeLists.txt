cmake_minimum_required(VERSION 3.29)
project(example_blink)

# Create the executable application
# 'adapnex_executable' handles toolchains and dependencies automatically.
adapnex_executable(example_blink main.cpp main_task.cpp)

# Enable unit testing for this project
enable_testing()

# Register the test suite
# This sets up the target for running automated unit tests.
adapnex_tests(example_blink_tests main_test.cpp main_task.cpp)