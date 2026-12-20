cmake_minimum_required(VERSION 3.16)

project(ChronoMaitre LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(ChronoMaitre
    chrono.cpp
    chrono.h
    ihm.cpp
    ihm.h
    ihm.ui
    main.cpp
)

target_link_libraries(ChronoMaitre PRIVATE Qt6::Widgets)
target_include_directories(ChronoMaitre PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
