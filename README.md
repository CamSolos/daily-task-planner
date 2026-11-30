# Daily Task Planner

A polished personal to-do desktop application built with C++17 and Qt 6.

## Features

- Add, edit, complete, and delete tasks
- Categorize tasks and assign priority levels
- Set due dates
- Filter by All, Active, Completed, Today, or category
- Sort by title, priority, due date, or creation date
- Persistent JSON-style storage using Qt JSON classes
- Modern, responsive Qt Widgets interface
- VS Code build and launch configuration

## Prerequisites

1. C++17 compiler
2. CMake 3.16+
3. Qt 6 (Widgets module)
4. VS Code

### Windows

Install Qt through the Qt Installer and add Qt's bin directory to `PATH`. For example:

```text
C:\Qt\6.7.3\msvc2022_64\bin
```

### macOS

```bash
brew install qt cmake
```

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
```

## Build and Run in VS Code

1. Open this folder in VS Code.
2. Install the **C/C++** and **CMake Tools** extensions.
3. Select a CMake kit/compiler.
4. Run **CMake: Configure**.
5. Press `F5` to build and launch the app.

Alternatively, run it from a terminal:

```bash
cmake -S . -B build
cmake --build build
./build/daily-task-planner
```

On Windows, the executable is normally under `build/Debug/daily-task-planner.exe`.

## Course Project Structure

The implementation demonstrates Programming 3003 concepts including:

- Object-oriented design (`Task`, `TaskStore`, `MainWindow`)
- C++ classes and encapsulation
- STL containers and algorithms
- C++17 syntax
- File and JSON persistence
- Qt signals and slots
- Model/View-style filtering and sorting

## Data Location

Tasks are saved automatically in the Qt application-data directory:

- Windows: `%APPDATA%/DailyTaskPlanner/tasks.json`
- Linux: `~/.local/share/DailyTaskPlanner/tasks.json`
- macOS: `~/Library/Application Support/DailyTaskPlanner/tasks.json`
