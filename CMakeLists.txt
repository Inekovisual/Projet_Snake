cmake_minimum_required(VERSION 3.26)
project(Projet_Snake LANGUAGES CXX)

include(FetchContent)

# Défini ou récupérer la librairie terminal_ctrl (commit fixé pour avoir la même version)
FetchContent_Declare(
    terminal_ctrl
    GIT_REPOSITORY https://github.com/dsmtE/terminal_ctrl
    GIT_TAG a911d289c86f812f02de5e16b4d39992b1d117cd
)

# Clone terminal_ctrl puis ajoute son CMakeLists.txt au projet
FetchContent_MakeAvailable(terminal_ctrl)

add_executable(
    Projet_Snake
    src/main.cpp
    src/Snake.cpp
    src/Grill.cpp
    src/Food.cpp
    src/Enemy.cpp
    )
target_compile_features(Projet_Snake PRIVATE cxx_std_20)

# terminal_ctrl
target_link_libraries(Projet_Snake PRIVATE terminal_ctrl)

if (MSVC)
    add_compile_options(/W3)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -pedantic-errors)
endif()