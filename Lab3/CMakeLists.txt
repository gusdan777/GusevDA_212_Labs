cmake_minimum_required(VERSION 3.10)
project(wav_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(lab3
    src/main.cpp
    src/WavFile.cpp
)

target_include_directories(lab3 PRIVATE include)

if(MSVC)
    target_compile_options(lab3 PRIVATE /W4 /WX /utf-8)
else()
    target_compile_options(lab3 PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
