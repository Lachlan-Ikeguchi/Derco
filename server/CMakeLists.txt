cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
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

project(derco-server
    VERSION 0.1.0
    DESCRIPTION "Derco Vision Server"
    LANGUAGES CXX
)

find_package(PkgConfig REQUIRED)

pkg_check_modules(LIBCAMERA REQUIRED IMPORTED_TARGET libcamera)

add_executable(derco-server
    src/main.cpp
    src/camera.cpp
)

target_include_directories(derco-server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(derco-server PRIVATE PkgConfig::LIBCAMERA)
