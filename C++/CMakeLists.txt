cmake_minimum_required(VERSION 3.24)
project(AoC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
endif()

# Every .cpp under src/ is picked up automatically. CONFIGURE_DEPENDS makes the
# build re-glob, so days created by scripts/new_day.sh just show up on the next build.
# 2021/2022 are excluded: they predate the .h/.cpp split (definitions live in the
# headers) and were never part of the build.
file(GLOB_RECURSE AOC_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/include/*.cpp")
list(FILTER AOC_SOURCES EXCLUDE REGEX "/src/(2021|2022)/")

add_executable(aoc ${AOC_SOURCES})
target_include_directories(aoc PRIVATE include src)
target_compile_definitions(aoc PRIVATE AOC_RESOURCE_DIR="${CMAKE_SOURCE_DIR}/Resources")

option(AOC_SANITIZE "Build with AddressSanitizer + UBSan (leak/UB checks)" OFF)

if(MSVC)
    target_compile_options(aoc PRIVATE /W4 /permissive-)
else()
    target_compile_options(aoc PRIVATE -Wall -Wextra)
    if(AOC_SANITIZE)
        target_compile_options(aoc PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(aoc PRIVATE -fsanitize=address,undefined)
    endif()
endif()

# Link compile_commands.json into the source root so IntelliSense/clangd find it without
# depending on the CMake Tools extension (whichever preset was configured last wins).
if(CMAKE_EXPORT_COMPILE_COMMANDS AND NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    file(CREATE_LINK "${CMAKE_BINARY_DIR}/compile_commands.json"
        "${CMAKE_SOURCE_DIR}/compile_commands.json" SYMBOLIC COPY_ON_ERROR)
endif()
