cmake_minimum_required(VERSION 3.16)
project(EffectiveCpp_RAII LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Activam warning-uri stricte pentru a prinde orice greseala de memorie sau copiere
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

add_executable(EffectiveCpp_RAII
    src/main.cpp
    src/ResourceRAII_Item13.cpp
    src/CopyStrategies_Item14.cpp
)