cmake_minimum_required(VERSION 3.26)

project(TheLostCity VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# This ZIP contains the shared game-state/save system, but not the renderer,
# platform entry point, or the SwiftBridge directory referenced by the old file.
# Build the supplied, complete core as a library rather than pretending a
# runnable 3D game executable is present.
add_library(LostCityCore STATIC
    TheLostCity.cpp
    TheLostCity.h
)

add_library(TheLostCity::Core ALIAS LostCityCore)

target_include_directories(LostCityCore
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
)

target_compile_definitions(LostCityCore
    PUBLIC
        $<$<PLATFORM_ID:Windows>:UNICODE>
        $<$<PLATFORM_ID:Windows>:_UNICODE>
        $<$<PLATFORM_ID:Windows>:NOMINMAX>
        $<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN>
)

if(MSVC)
    target_compile_options(LostCityCore PRIVATE /W4 /permissive- /EHsc)
else()
    target_compile_options(LostCityCore PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(TheLostCityCoreTests tests/CoreTests.cpp)
    target_link_libraries(TheLostCityCoreTests PRIVATE TheLostCity::Core)
    add_test(NAME TheLostCityCoreTests COMMAND TheLostCityCoreTests)
endif()

# Windows resource file is retained and corrected for the future GUI executable.
# It is intentionally not attached to the static core library.
