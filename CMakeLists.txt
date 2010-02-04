cmake_minimum_required(VERSION 2.6)

project(libnfi)

set(CPACK_PACKAGE_VERSION_MAJOR "1")
set(CPACK_PACKAGE_VERSION_MINOR "0")
set(CPACK_PACKAGE_VERSION_PATCH "0")

set(CPACK_SOURCE_GENERATOR "TGZ")
set(CPACK_SOURCE_PACKAGE_FILE_NAME "${PROJECT_NAME}-${CPACK_PACKAGE_VERSION_MAJOR}.${CPACK_PACKAGE_VERSION_MINOR}.${CPACK_PACKAGE_VERSION_PATCH}")

set(CPACK_PACKAGE_CONTACT "NetFilter Support Team <support@netfilter.com.br>")
set(CPACK_DEBIAN_PACKAGE_NAME "libnfi-dev")
set(CPACK_DEBIAN_PACKAGE_SECTION "devel")
set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "i386")
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION "A library to interact with the NetFilter content lists.")

include(CPack)

add_subdirectory(src)

option(TESTS_ENABLED "Whether tests should be compiled" off)
if(TESTS_ENABLED)
    add_subdirectory(tests)
    add_custom_target(check
        COMMAND ctest
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/tests)
endif(TESTS_ENABLED)
