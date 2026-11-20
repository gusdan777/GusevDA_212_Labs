cmake_minimum_required(VERSION 3.10)
project(svg_lab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Если тип сборки не указан, собираем Release
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(svg_lab
    main.cpp
    document.cpp
    gradient.cpp
    gradient_composition.cpp
    group.cpp
    shapes.cpp
    svg_element.cpp
    transform.cpp
    util.cpp
)

if(MSVC)
    # /utf-8 нужен, чтобы русские строки в исходниках не ломались
    target_compile_options(svg_lab PRIVATE /W4 /WX /utf-8)
else()
    target_compile_options(svg_lab PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
