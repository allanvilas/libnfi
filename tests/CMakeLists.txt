enable_testing()

if(CMAKE_COMPILER_IS_GNUCXX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -pipe")
    set(CMAKE_CXX_FLAGS_RELEASE
        "${CMAKE_CXX_FLAGS_RELEASE} -fomit-frame-pointer -O3")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -ggdb")
endif(CMAKE_COMPILER_IS_GNUCXX)

include_directories(${libnfi_SOURCE_DIR}/src/include ${CMAKE_BINARY_DIR}/tests)
link_directories(${libnfi_BINARY_DIR})

set(TESTS_DATA_DIR ${CMAKE_SOURCE_DIR}/tests/data CACHE INTERNAL "")
configure_file(${CMAKE_SOURCE_DIR}/tests/config.h.in
    ${CMAKE_BINARY_DIR}/tests/config.h)

add_executable(simple simple.cpp)
target_link_libraries(simple nfi)
add_test(simple_test simple)
