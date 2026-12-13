cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_COMPILER clang++)
set(CMAKE_GENERATOR Ninja)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

add_compile_options(
    -Weverything
    -Werror
    -Wno-c++98-compat
    -Wno-c++98-compat-pedantic
    -Wno-padded
    -Wno-weak-vtables
    -Wno-unsafe-buffer-usage
    -Wno-covered-switch-default
    -save-temps
)

project(derco-client
    VERSION 0.1.0
    DESCRIPTION "Derco Vision Client"
    LANGUAGES CXX
)

add_executable(derco-client
    src/main.cpp
)

target_include_directories(derco-client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
