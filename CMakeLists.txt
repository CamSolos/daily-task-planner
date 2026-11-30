cmake_minimum_required(VERSION 3.16)

project(DailyTaskPlanner VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(daily-task-planner
    src/main.cpp
    src/MainWindow.cpp
    src/Task.cpp
    src/TaskStore.cpp
)

target_include_directories(daily-task-planner PRIVATE src)
target_link_libraries(daily-task-planner PRIVATE Qt6::Widgets)

if(WIN32)
    set_target_properties(daily-task-planner PROPERTIES
        WIN32_EXECUTABLE ON
    )
endif()
