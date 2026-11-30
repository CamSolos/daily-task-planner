# Daily Task Planner

A colorful, simple terminal to-do list written in standard C++17. It uses only the C++ standard library: no GUI framework, third-party packages, network access, or runtime downloads.

## Features

- Add, list, edit, complete/reopen, and delete tasks
- Colorful terminal dashboard with task counts
- Category, priority, optional due date, and creation time
- Date validation: due dates must be real `YYYY-MM-DD` dates and cannot be earlier than today
- Tasks are saved locally in `tasks.txt` in the current working directory
- VS Code build/debug configurations

## Requirements

No third-party libraries are used. You still need a C++17 compiler and debugger installed on your computer (VS Code does not include them). The project can use GCC/GDB, Clang/LLDB, or MSVC, depending on your platform. The ANSI colors work in modern VS Code terminals; terminals without ANSI support will still show the text and layout.

## VS Code

Open this folder in VS Code, choose the debug configuration matching your installed compiler, and press **F5**. The pre-launch task builds the program. The app runs in a terminal so you can type into its menu.

## Build manually

GCC or Clang:

```sh
g++ -std=c++17 -g -Wall -Wextra -pedantic src/main.cpp src/MainWindow.cpp src/Task.cpp src/TaskStore.cpp -o daily-task-planner
./daily-task-planner
```

MSVC from a Developer Command Prompt:

```bat
cl /nologo /std:c++17 /EHsc /Zi /Fe:daily-task-planner.exe src\main.cpp src\MainWindow.cpp src\Task.cpp src\TaskStore.cpp
daily-task-planner.exe
```

## Project concepts

Classes and encapsulation, `std::vector`, enums, input validation, standard file streams, and separation of the task model, storage, and terminal interface.
