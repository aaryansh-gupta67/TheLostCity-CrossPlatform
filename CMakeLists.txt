

cmake_minimum_required(VERSION 3.26)

project(TheLostCity LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Shared game core
add_subdirectory(SwiftBridge)

# Original Windows game
add_executable(TheLostCity
    TheLostCity.cpp
)

target_compile_definitions(TheLostCity PRIVATE
    UNICODE
    _UNICODE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_include_directories(TheLostCity PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/SwiftBridge/Core"
)

target_link_libraries(TheLostCity PRIVATE
    LostCityCore
    user32
    gdi32
    comdlg32
)

# Copy the game core DLL beside the EXE
add_custom_command(TARGET TheLostCity POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "$<TARGET_FILE:LostCityCore>"
    "$<TARGET_FILE_DIR:TheLostCity>"
)
