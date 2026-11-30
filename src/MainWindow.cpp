#include "MainWindow.h"

#include <charconv>
#include <iostream>
#include <limits>
#include <string>
#include <system_error>
#include <utility>

namespace {
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

bool readNumber(const std::string& prompt, std::size_t& number) {
    const std::string input = readLine(prompt);
    if (input.empty()) return false;
    const char* begin = input.data();
    const char* end = begin + input.size();
    const auto result = std::from_chars(begin, end, number);
    return result.ec == std::errc{} && result.ptr == end;
}

bool chooseTask(const TaskStore& store, std::size_t& index) {
    if (store.tasks().empty()) {
        std::cout << "\nThere are no tasks yet.\n";
        return false;
    }
    if (!readNumber("Task number: ", index) || index == 0 || index > store.tasks().size()) {
        std::cout << "Please enter a valid task number.\n";
        return false;
    }
    --index;
    return true;
}

Task::Priority readPriority() {
    while (true) {
        std::cout << "Priority: 1) Low  2) Medium  3) High\n";
        std::size_t choice = 0;
        if (readNumber("Choose 1-3: ", choice) && choice >= 1 && choice <= 3) {
            return static_cast<Task::Priority>(choice - 1);
        }
        std::cout << "Please choose 1, 2, or 3.\n";
    }
}
}

TaskPlanner::TaskPlanner() = default;

void TaskPlanner::showMenu() const {
    std::cout << "\n========================================\n"
              << "          DAILY TASK PLANNER\n"
              << "========================================\n"
              << "  1. View tasks\n"
              << "  2. Add a task\n"
              << "  3. Complete / reopen a task\n"
              << "  4. Edit a task\n"
              << "  5. Delete a task\n"
              << "  0. Save and exit\n"
              << "----------------------------------------\n";
}

void TaskPlanner::run() {
    std::cout << "Tasks are saved locally in: " << store_.filePath() << '\n';
    bool running = true;
    while (running && std::cin) {
        showMenu();
        std::size_t choice = 0;
        if (!readNumber("Select an option: ", choice)) {
            if (!std::cin) break;
            std::cout << "Please enter a menu number.\n";
            continue;
        }

        switch (choice) {
        case 1: listTasks(); break;
        case 2: addTask(); break;
        case 3: toggleTask(); break;
        case 4: editTask(); break;
        case 5: deleteTask(); break;
        case 0: running = false; break;
        default: std::cout << "Choose one of the listed options.\n"; break;
        }
    }

    if (!saveChanges()) {
        std::cerr << "Could not save tasks to " << store_.filePath() << ".\n";
    } else {
        std::cout << "Tasks saved. See you next time!\n";
    }
}

void TaskPlanner::listTasks() const {
    const auto& tasks = store_.tasks();
    std::cout << "\nYOUR TASKS (" << tasks.size() << ")\n";
    std::cout << "----------------------------------------\n";
    if (tasks.empty()) {
        std::cout << "Nothing here yet. Add a task to get started.\n";
        return;
    }

    for (std::size_t i = 0; i < tasks.size(); ++i) {
        const Task& task = tasks[i];
        std::cout << (i + 1) << ". [" << (task.completed() ? 'x' : ' ') << "] "
                  << task.title() << "\n"
                  << "   " << task.category() << " | " << Task::priorityText(task.priority());
        if (!task.dueDate().empty()) std::cout << " | Due: " << task.dueDate();
        std::cout << " | Added: " << task.createdAt() << '\n';
    }
}

void TaskPlanner::addTask() {
    std::cout << "\nADD A TASK\n";
    std::string title = readLine("Title: ");
    if (title.empty()) {
        std::cout << "A task needs a title. Nothing was added.\n";
        return;
    }

    std::string category = readLine("Category (default Personal): ");
    if (category.empty()) category = "Personal";
    const Task::Priority priority = readPriority();
    std::string dueDate = readLine("Due date (YYYY-MM-DD, or leave blank): ");

    store_.addTask(Task(std::move(title), std::move(category), priority, std::move(dueDate)));
    if (saveChanges()) std::cout << "Task added and saved.\n";
}

void TaskPlanner::toggleTask() {
    listTasks();
    std::size_t index = 0;
    if (!chooseTask(store_, index)) return;
    Task& task = store_.tasks()[index];
    task.setCompleted(!task.completed());
    if (saveChanges()) std::cout << "Task marked " << (task.completed() ? "complete" : "active") << ".\n";
}

void TaskPlanner::editTask() {
    listTasks();
    std::size_t index = 0;
    if (!chooseTask(store_, index)) return;
    Task& task = store_.tasks()[index];

    std::cout << "Press Enter to keep the current value.\n";
    std::string value = readLine("Title [" + task.title() + "]: ");
    if (!value.empty()) task.setTitle(std::move(value));
    value = readLine("Category [" + task.category() + "]: ");
    if (!value.empty()) task.setCategory(std::move(value));
    value = readLine("Change priority? (y/N): ");
    if (value == "y" || value == "Y") task.setPriority(readPriority());
    value = readLine("Due date [" + (task.dueDate().empty() ? std::string("none") : task.dueDate()) + "] (blank keeps, '-' clears): ");
    if (value == "-") task.setDueDate("");
    else if (!value.empty()) task.setDueDate(std::move(value));

    if (saveChanges()) std::cout << "Task updated.\n";
}

void TaskPlanner::deleteTask() {
    listTasks();
    std::size_t index = 0;
    if (!chooseTask(store_, index)) return;
    const std::string confirm = readLine("Delete this task? (y/N): ");
    if (confirm != "y" && confirm != "Y") {
        std::cout << "Delete cancelled.\n";
        return;
    }
    store_.removeAt(index);
    if (saveChanges()) std::cout << "Task deleted.\n";
}

bool TaskPlanner::saveChanges() {
    return store_.save();
}
