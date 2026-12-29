cmake_minimum_required(VERSION 3.28)
project(BindingOfGoblin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# SFML is downloaded and built with the game, so nothing has to be installed.
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(BindingOfGoblin
    src/main.cpp
    src/Game.cpp        src/Game.h
    src/Level.cpp       src/Level.h
    src/Character.cpp   src/Character.h
    src/Player.cpp      src/Player.h
    src/Slime.cpp       src/Slime.h
    src/Bullet.cpp      src/Bullet.h
    src/SoundPool.cpp   src/SoundPool.h
    src/Resources.cpp   src/Resources.h)

target_link_libraries(BindingOfGoblin PRIVATE SFML::Graphics SFML::Audio)

if(MSVC)
    target_compile_options(BindingOfGoblin PRIVATE /W4 /utf-8)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT BindingOfGoblin)
else()
    target_compile_options(BindingOfGoblin PRIVATE -Wall -Wextra)
endif()

# The game reads "assets/" next to the executable.
add_custom_command(TARGET BindingOfGoblin POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:BindingOfGoblin>/assets)
