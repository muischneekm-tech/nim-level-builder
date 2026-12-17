cmake_minimum_required(VERSION 3.16)
project(nim-level-builder LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Locate Geode SDK
if(DEFINED ENV{GEODE_DIR})
  set(GEODE_DIR "$ENV{GEODE_DIR}")
endif()

if(NOT DEFINED GEODE_DIR OR NOT EXISTS "${GEODE_DIR}/loader/include/Geode/Geode.hpp")
  message(FATAL_ERROR "Geode SDK not found. Set GEODE_DIR environment variable.")
endif()

set(GEODE_INCLUDE_DIR "${GEODE_DIR}/loader/include")
set(GEODE_LIB_DIR "${GEODE_DIR}/bin/6.1.0")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include ${GEODE_INCLUDE_DIR} ${GEODE_INCLUDE_DIR}/Geode/cocos/include)

# Sources
set(SOURCES
    src/main.cpp
    src/NIMClient.cpp
    src/LevelBuilder.cpp
    src/LevelGenerator.cpp
)

add_library(nim-level-builder SHARED ${SOURCES})

target_link_libraries(nim-level-builder PRIVATE "${GEODE_LIB_DIR}/Geode.lib")

if(WIN32)
  target_link_libraries(nim-level-builder PRIVATE ws2_32 crypt32 winhttp)
endif()

set_target_properties(nim-level-builder PROPERTIES
    PREFIX ""
    SUFFIX ".dll"
    OUTPUT_NAME "nim-level-builder"
)

add_custom_command(TARGET nim-level-builder POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:nim-level-builder>"
        "${CMAKE_CURRENT_SOURCE_DIR}/nim-level-builder.dll"
    COMMENT "Copying mod DLL to project root"
)