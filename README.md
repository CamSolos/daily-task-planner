# Daily Task Planner

A small terminal-based to-do list written in standard C++17. It uses only the C++ standard library: no Qt, third-party packages, network access, or runtime downloads.

## What it can do

- Add, list, edit, complete/reopen, and delete tasks
- Record a category, priority, optional due date, and creation time
- Save tasks locally in `tasks.txt` in the current working directory
- Build and debug from VS Code with **F5**

## Requirements

The project has no third-party library dependencies. You do need a C++17 compiler and a matching debugger installed and available to VS Code (for example, GCC + GDB, LLVM Clang + LLDB, or Microsoft C++ Build Tools). VS Code itself does not include a compiler or debugger.

## Run in VS Code

1. Open this repository folder in VS Code.
2. Install the Microsoft **C/C++** extension if VS Code prompts you.
3. Make sure a compiler/debugger pair is installed and available in your terminal:
   - Linux: `g++` and `gdb`
   - macOS: `clang++` and `lldb`
   - Windows with MinGW: `g++` and `gdb`
   - Windows with Visual Studio Build Tools: use the MSVC debug configuration and run VS Code from a Developer Command Prompt.
4. Press **F5** and choose the matching debug configuration the first time. The pre-launch task builds the app.

The GCC/Clang configuration builds `daily-task-planner` (or `.exe` on Windows). The MSVC configuration builds `daily-task-planner.exe`.

## Run manually

Linux/macOS or Windows with MinGW:

```sh
g++ -std=c++17 -g -Wall -Wextra -pedantic src/main.cpp src/MainWindow.cpp src/Task.cpp src/TaskStore.cpp -o daily-task-planner
./daily-task-planner
```

Windows with MinGW runs `daily-task-planner.exe` instead. For Visual C++ from a Developer Command Prompt:

```bat
cl /nologo /std:c++17 /EHsc /Zi /Fe:daily-task-planner.exe src\main.cpp src\MainWindow.cpp src\Task.cpp src\TaskStore.cpp
daily-task-planner.exe
```

## Project concepts

The code demonstrates classes and encapsulation, `std::vector`, enums, algorithms/input validation, streams and local persistence, and separation of the task model, storage, and terminal interface.
