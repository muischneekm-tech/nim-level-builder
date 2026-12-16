cmake_minimum_required(VERSION 3.16)
project(nim-level-builder LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Locate the Geode SDK. Set GEODE_DIR to the geode-sdk checkout, e.g.
#   cmake -S . -B build -DGEODE_DIR=C:/path/to/geode-sdk
# ---------------------------------------------------------------------------
if(DEFINED ENV{GEODE_DIR})
  set(GEODE_DIR "$ENV{GEODE_DIR}")
endif()

if(NOT DEFINED GEODE_DIR OR NOT EXISTS "${GEODE_DIR}/include/geode.hpp")
  message(FATAL_ERROR
    "Geode SDK not found. Set GEODE_DIR to your geode-sdk checkout.\n"
    "Example: cmake -S . -B build -DGEODE_DIR=C:/Users/you/geode-sdk"
  )
endif()

set(GEODE_INCLUDE_DIR "${GEODE_DIR}/include")
set(GEODE_LIB_DIR "${GEODE_DIR}/lib")

include_directories(${GEODE_INCLUDE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/include)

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

# Link against Geode and platform libraries
target_link_libraries(nim-level-builder PRIVATE
  geode
  ${GEODE_LIB_DIR}/libgeode.a
)

if(WIN32)
  target_link_libraries(nim-level-builder PRIVATE ws2_32 crypt32)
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
