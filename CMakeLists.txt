cmake_minimum_required(VERSION 2.4)

add_subdirectory(src)

option(TESTS_ENABLED "Whether tests should be compiled" off)
if(TESTS_ENABLED)
    add_subdirectory(tests)
    add_custom_target(check
        COMMAND ctest
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/tests)
endif(TESTS_ENABLED)
