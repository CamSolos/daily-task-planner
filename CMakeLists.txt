cmake_minimum_required(VERSION 3.16)
project(DailyTaskPlanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(daily-task-planner
    src/main.cpp
    src/MainWindow.cpp
    src/Task.cpp
    src/TaskStore.cpp
)
