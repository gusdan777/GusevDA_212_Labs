cmake_minimum_required(VERSION 3.10)
project(netpbm LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# если тип сборки не указан, собираем с оптимизацией
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(lab1
    main.cpp
    Canvas.cpp
    Color.cpp
    Exporter.cpp
    FloodFill.cpp
    Image.cpp
    RadialCircle.cpp
    Shapes.cpp
)

# предупреждения считаются ошибками
if(MSVC)
    target_compile_options(lab1 PRIVATE /W4 /WX)
else()
    target_compile_options(lab1 PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
