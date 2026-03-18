cmake_minimum_required(VERSION 3.1)

set(EXE_NAME tsptests)
project("${EXE_NAME}")
set(CMAKE_BUILD_TYPE "Debug")

if( NOT "${ECMAKE}" STREQUAL "" )
    include( "${ECMAKE}" )
endif()
        
add_executable(${EXE_NAME} "tsptests.cpp")

set_target_properties(${EXE_NAME} PROPERTIES
    CXX_STANDARD 14
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
    POSITION_INDEPENDENT_CODE ON
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_link_libraries(${EXE_NAME} PRIVATE pthread)
