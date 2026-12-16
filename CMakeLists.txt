cmake_minimum_required(VERSION 3.16)
project(nim-level-builder LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Locate the Geode SDK. Set GEODE_DIR to the geode-sdk checkout, e.g.
#   cmake -S . -B build -DGEODE_DIR=C:/path/to/geode-sdk
# ---------------------------------------------------------------------------
if(DEFINED ENV{GEODE_DIR})
  set(GEODE_DIR "$ENV{GEODE_DIR}")
endif()

# Try to find Geode headers in common locations
set(GEODE_FOUND FALSE)
foreach(_dir ${GEODE_DIR} "${CMAKE_SOURCE_DIR}/geode-sdk" "${CMAKE_SOURCE_DIR}/../geode-sdk")
  if(EXISTS "${_dir}/loader/include/Geode/Geode.hpp")
    set(GEODE_DIR "${_dir}")
    set(GEODE_FOUND TRUE)
    break()
  endif()
endforeach()

if(NOT GEODE_FOUND)
  message(FATAL_ERROR
    "Geode SDK not found. Set GEODE_DIR to your geode-sdk checkout.\n"
    "Example: cmake -S . -B build -DGEODE_DIR=C:/Users/you/geode-sdk"
  )
endif()

message(STATUS "Using Geode SDK at: ${GEODE_DIR}")

set(GEODE_INCLUDE_DIR "${GEODE_DIR}/loader/include")
set(GEODE_COCOS_INCLUDE_DIR "${GEODE_DIR}/loader/include/Geode/cocos/include")
set(GEODE_STD23_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(GEODE_LIB_DIR "${GEODE_DIR}/bin/6.1.0")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include ${GEODE_INCLUDE_DIR} ${GEODE_COCOS_INCLUDE_DIR} ${GEODE_STD23_INCLUDE_DIR})

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------
set(SOURCES
  src/main.cpp
  src/NIMClient.cpp
  src/LevelBuilder.cpp
  src/LevelGenerator.cpp
)

add_library(nim-level-builder SHARED ${SOURCES})

target_compile_definitions(nim-level-builder PRIVATE GEODE_STATIC)

if(MSVC)
  target_compile_options(nim-level-builder PRIVATE /EHsc /W4 /permissive-)
  target_link_options(nim-level-builder PRIVATE /NODEFAULTLIB:libcmt)
else()
  target_compile_options(nim-level-builder PRIVATE -Wall -Wextra -O2 -fvisibility=hidden)
endif()

# Link against Geode library - check for lib in multiple locations
set(GEODE_LIB "")
foreach(_libdir "${GEODE_DIR}/bin/6.1.0" "${GEODE_DIR}/lib" "${GEODE_DIR}/build/bin/6.1.0")
  if(EXISTS "${_libdir}/Geode.lib")
    set(GEODE_LIB "${_libdir}/Geode.lib")
    break()
  elseif(EXISTS "${_libdir}/libgeode.a")
    set(GEODE_LIB "${_libdir}/libgeode.a")
    break()
  elseif(EXISTS "${_libdir}/Geode.dll")
    set(GEODE_LIB "${_libdir}/Geode.lib")
    break()
  endif()
endforeach()

if(NOT GEODE_LIB)
  message(FATAL_ERROR "Geode library not found in ${GEODE_DIR}")
endif()

message(STATUS "Using Geode library: ${GEODE_LIB}")

target_link_libraries(nim-level-builder PRIVATE "${GEODE_LIB}")

if(WIN32)
  target_link_libraries(nim-level-builder PRIVATE ws2_32 crypt32 winhttp)
elseif(APPLE)
  target_link_libraries(nim-level-builder PRIVATE -framework Cocoa -framework IOKit)
endif()

set_target_properties(nim-level-builder PROPERTIES
  PREFIX ""
  SUFFIX ".dll"
  OUTPUT_NAME "nim-level-builder"
  LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

# Copy the built DLL next to project.yml so Geode can load it
add_custom_command(TARGET nim-level-builder POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "$<TARGET_FILE:nim-level-builder>"
    "${CMAKE_CURRENT_SOURCE_DIR}/nim-level-builder.dll"
  COMMENT "Copying mod DLL to project root"
)
