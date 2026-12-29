cmake_minimum_required(VERSION 3.21)

project(Vortex VERSION 0.1.0 DESCRIPTION "A UCI chess engine" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(VORTEX_BUILD_TESTS "Build the Vortex tests" ON)
option(VORTEX_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

# Warning flags shared by every Vortex target.
add_library(vortex_warnings INTERFACE)
if(MSVC)
    target_compile_options(vortex_warnings INTERFACE /W4 /permissive-
        $<$<BOOL:${VORTEX_WARNINGS_AS_ERRORS}>:/WX>)
else()
    target_compile_options(vortex_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion
        $<$<BOOL:${VORTEX_WARNINGS_AS_ERRORS}>:-Werror>)
endif()

# Engine library: everything except the entry point, so tests can link to it.
add_library(vortex_core
    src/board/attacks.cpp
    src/board/board.cpp
    src/board/board_printer.cpp
    src/core/engine_info.cpp
    src/core/fen.cpp
    src/core/types.cpp
    src/movegen/make_move.cpp
    src/movegen/move.cpp
    src/movegen/movegen.cpp)
target_include_directories(vortex_core PUBLIC include)
target_compile_definitions(vortex_core PRIVATE VORTEX_VERSION="${PROJECT_VERSION}")
target_link_libraries(vortex_core PRIVATE vortex_warnings)

add_executable(vortex src/main.cpp)
target_link_libraries(vortex PRIVATE vortex_core vortex_warnings)

if(VORTEX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
