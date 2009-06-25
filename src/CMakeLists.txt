if(CMAKE_COMPILER_IS_GNUCXX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -pipe")
    set(CMAKE_CXX_FLAGS_RELEASE
        "${CMAKE_CXX_FLAGS_RELEASE} -fomit-frame-pointer -O3")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -ggdb")
endif(CMAKE_COMPILER_IS_GNUCXX)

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
