project(libnfi)

if(UNIX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pipe -Wall -Werror")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -ggdb -O0")
    set(CMAKE_CXX_FLAGS_RELEASE
        "${CMAKE_CXX_FLAGS_RELEASE} -fomit-frame-pointer -03")
endif(UNIX)

include_directories(./include)

set(libnfi_sources
    BinarySearchList.cpp
    EncryptedContentList.cpp
    StringUtils.cpp
    WildcardContentList.cpp
    CACHE INTERNAL "")

set(libnfi_headers
    include/BinarySearchList.h
    include/ContentList.h
    include/EncryptedContentList.h
    include/StringUtils.h
    include/WildcardContentList.h
    CACHE INTERNAL "")

add_library(nfi
    ${libnfi_sources}
    ${libnfi_headers})

install(TARGETS nfi DESTINATION lib)
install(FILES
    ${libnfi_headers}
    DESTINATION include/libnfi)
