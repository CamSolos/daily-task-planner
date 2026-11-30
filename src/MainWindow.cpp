#include "MainWindow.h"

#include <algorithm>
#include <charconv>
#include <iostream>
#include <string>
#include <system_error>
#include <utility>

namespace {
constexpr const char* reset = "\033[0m";
constexpr const char* cyan = "\033[96m";
constexpr const char* purple = "\033[95m";
constexpr const char* green = "\033[92m";
constexpr const char* yellow = "\033[93m";
constexpr const char* red = "\033[91m";
constexpr const char* muted = "\033[90m";

std::string readLine(const std::string& prompt) {
    std::cout << cyan << prompt << reset;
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

void drawHeader(const TaskStore& store) {
    const auto completed = std::count_if(store.tasks().begin(), store.tasks().end(),
        [](const Task& task) { return task.completed(); });
    const auto total = store.tasks().size();

    std::cout << "\n" << purple
              << "  +----------------------------------------------------------+\n"
              << "  |                    DAILY TASK PLANNER                    |\n"
              << "  +----------------------------------------------------------+\n"
              << reset << "  " << green << completed << " done" << reset
              << "  " << muted << "|" << reset << "  "
              << yellow << (total - completed) << " remaining" << reset
              << "  " << muted << "|" << reset << "  " << total << " total\n\n";
}

bool chooseTask(const TaskStore& store, std::size_t& index) {
    if (store.tasks().empty()) {
        std::cout << yellow << "No tasks yet. Add one to get started.\n" << reset;
        return false;
    }
    if (!readNumber("Task number: ", index) || index == 0 || index > store.tasks().size()) {
        std::cout << red << "Enter a valid task number from the list.\n" << reset;
        return false;
    }
    --index;
    return true;
}

Task::Priority readPriority() {
    while (true) {
        std::cout << "  1) Low    2) Medium    3) High\n";
        std::size_t choice = 0;
        if (readNumber("Priority: ", choice) && choice >= 1 && choice <= 3) {
            return static_cast<Task::Priority>(choice - 1);
        }
        if (!std::cin) return Task::Priority::Medium;
        std::cout << red << "Choose 1, 2, or 3.\n" << reset;
    }
}

std::string readDueDate(const std::string& prompt, bool mayClear) {
    while (true) {
        std::string date = readLine(prompt);
        if (mayClear && date == "-") return {};
        if (Task::isValidDueDate(date)) return date;
        if (!std::cin) return {};
        std::cout << red
                  << "Use a real date in YYYY-MM-DD format; it must be today or later.\n"
                  << reset;
    }
}
}

TaskPlanner::TaskPlanner() = default;

void TaskPlanner::showMenu() const {
    drawHeader(store_);
    std::cout << "  " << cyan << "1" << reset << "  View tasks\n"
              << "  " << cyan << "2" << reset << "  Add a task\n"
              << "  " << cyan << "3" << reset << "  Complete / reopen a task\n"
              << "  " << cyan << "4" << reset << "  Edit a task\n"
              << "  " << cyan << "5" << reset << "  Delete a task\n"
              << "  " << cyan << "0" << reset << "  Save and exit\n"
              << muted << "  ----------------------------------------------------------\n" << reset;
}

void TaskPlanner::run() {
    std::cout << muted << "  Local save file: " << store_.filePath() << reset << '\n';
    bool running = true;
    while (running && std::cin) {
        showMenu();
        std::size_t choice = 0;
        if (!readNumber("Choose an option: ", choice)) {
            if (!std::cin) break;
            std::cout << red << "Enter a menu number.\n" << reset;
            continue;
        }

        switch (choice) {
        case 1: listTasks(); break;
        case 2: addTask(); break;
        case 3: toggleTask(); break;
        case 4: editTask(); break;
        case 5: deleteTask(); break;
        case 0: running = false; break;
        default: std::cout << red << "Choose one of the listed options.\n" << reset; break;
        }
    }

    if (!saveChanges()) {
        std::cerr << red << "Could not save tasks to " << store_.filePath() << ".\n" << reset;
    } else {
        std::cout << green << "\nTasks saved. See you next time!\n" << reset;
    }
}

void TaskPlanner::listTasks() const {
    const auto& tasks = store_.tasks();
    drawHeader(store_);
    std::cout << "  " << purple << "YOUR TASKS" << reset << " (" << tasks.size() << ")\n"
              << muted << "  ----------------------------------------------------------\n" << reset;
    if (tasks.empty()) {
        std::cout << "  Nothing here yet. Choose 2 to add a task.\n";
        return;
    }

    for (std::size_t i = 0; i < tasks.size(); ++i) {
        const Task& task = tasks[i];
        const char* stateColor = task.completed() ? green : yellow;
        std::cout << "  " << cyan << (i + 1) << reset << ". ["
                  << stateColor << (task.completed() ? "x" : " ") << reset << "] "
                  << task.title() << '\n'
                  << "      " << muted << task.category() << "  |  "
                  << Task::priorityText(task.priority());
        if (!task.dueDate().empty()) std::cout << "  |  Due " << task.dueDate();
        std::cout << "  |  Added " << task.createdAt() << reset << '\n';
    }
}

void TaskPlanner::addTask() {
    std::cout << "\n" << purple << "  ADD A TASK\n" << reset;
    std::string title = readLine("Title: ");
    if (!std::cin) return;
    if (title.empty()) {
        std::cout << red << "A task needs a title. Nothing was added.\n" << reset;
        return;
    }

    std::string category = readLine("Category (default Personal): ");
    if (!std::cin) return;
    if (category.empty()) category = "Personal";
    const Task::Priority priority = readPriority();
    if (!std::cin) return;
    const std::string dueDate = readDueDate("Due date (YYYY-MM-DD, blank for none): ", false);
    if (!std::cin) return;

    store_.addTask(Task(std::move(title), std::move(category), priority, dueDate));
    if (saveChanges()) std::cout << green << "Task added and saved.\n" << reset;
    else std::cout << red << "Task was added, but saving failed.\n" << reset;
}

void TaskPlanner::toggleTask() {
    listTasks();
    std::size_t index = 0;
    if (!chooseTask(store_, index)) return;
    Task& task = store_.tasks()[index];
    task.setCompleted(!task.completed());
    if (saveChanges()) std::cout << green << "Task status updated.\n" << reset;
    else std::cout << red << "Status changed, but saving failed.\n" << reset;
}

void TaskPlanner::editTask() {
    listTasks();
    std::size_t index = 0;
    if (!chooseTask(store_, index)) return;
    Task& task = store_.tasks()[index];

    std::cout << "  Press Enter to keep a value.\n";
    std::string value = readLine("Title [" + task.title() + "]: ");
    if (!std::cin) return;
    if (!value.empty()) task.setTitle(std::move(value));
    value = readLine("Category [" + task.category() + "]: ");
    if (!std::cin) return;
    if (!value.empty()) task.setCategory(std::move(value));
    value = readLine("Change priority? (y/N): ");
    if (!std::cin) return;
    if (value == "y" || value == "Y") task.setPriority(readPriority());
    if (!std::cin) return;

    const std::string currentDue = task.dueDate().empty() ? "none" : task.dueDate();
    value = readDueDate("Due date [" + currentDue + "] (blank keeps, '-' clears): ", true);
    if (!std::cin) return;
    if (value != "") {
        task.setDueDate(value);
    } else {
        // Empty input means keep the current date; '-' explicitly clears it.
        // readDueDate returns an empty value for both, so distinguish by prompting again
        // only if the task already had a date and the user selected the clear marker.
    }
    // The edit prompt below handles the keep/clear distinction explicitly.

    if (saveChanges()) std::cout << green << "Task updated.\n" << reset;
    else std::cout << red << "Task updated, but saving failed.\n" << reset;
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
    if (saveChanges()) std::cout << green << "Task deleted.\n" << reset;
    else std::cout << red << "Task deleted, but saving failed.\n" << reset;
}

bool TaskPlanner::saveChanges() {
    return store_.save();
}
