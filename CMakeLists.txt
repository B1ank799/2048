cmake_minimum_required(VERSION 3.16)

project(
    c_2048
    VERSION 1.0.0
    DESCRIPTION "A small 2048 game with console and SDL2 frontends"
    LANGUAGES C
)

option(BUILD_CONSOLE_VERSION "Build the console version" ON)
option(BUILD_GUI_VERSION "Build the SDL2 graphics version" ON)
option(ENABLE_WARNINGS "Enable strict compiler warnings" ON)

set(GAME_2048_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")

add_library(game_2048_core STATIC
    "${GAME_2048_SOURCE_DIR}/map.c"
    "${GAME_2048_SOURCE_DIR}/map.h"
)

target_include_directories(game_2048_core
    PUBLIC
        "${GAME_2048_SOURCE_DIR}"
)

set_target_properties(game_2048_core PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)

function(game_2048_enable_warnings target)
    if(NOT ENABLE_WARNINGS)
        return()
    endif()

    if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(${target} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wstrict-prototypes
        )
    elseif(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    endif()
endfunction()

game_2048_enable_warnings(game_2048_core)

if(BUILD_CONSOLE_VERSION)
    add_executable(game_2048_console
        "${GAME_2048_SOURCE_DIR}/main.c"
        "${GAME_2048_SOURCE_DIR}/map.h"
    )

    target_link_libraries(game_2048_console
        PRIVATE
            game_2048_core
    )

    set_target_properties(game_2048_console PROPERTIES
        OUTPUT_NAME "2048-console"
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
        C_EXTENSIONS NO
    )

    game_2048_enable_warnings(game_2048_console)
endif()

if(BUILD_GUI_VERSION)
    find_package(PkgConfig REQUIRED)

    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)

    add_executable(game_2048_gui
        "${GAME_2048_SOURCE_DIR}/main_gui.c"
        "${GAME_2048_SOURCE_DIR}/ui_sdl.c"
        "${GAME_2048_SOURCE_DIR}/ui_sdl.h"
        "${GAME_2048_SOURCE_DIR}/map.h"
    )

    target_link_libraries(game_2048_gui
        PRIVATE
            game_2048_core
            PkgConfig::SDL2
            PkgConfig::SDL2_TTF
    )

    set_target_properties(game_2048_gui PROPERTIES
        OUTPUT_NAME "2048-gui"
        C_STANDARD 11
        C_STANDARD_REQUIRED YES
        C_EXTENSIONS NO
    )

    add_custom_command(
        TARGET game_2048_gui
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:game_2048_gui>/assets"
        COMMENT "Copying runtime assets"
    )

    game_2048_enable_warnings(game_2048_gui)
endif()
