#include "TaskStore.h"

#include <fstream>
#include <iomanip>
#include <utility>

TaskStore::TaskStore(std::string filePath) : filePath_(std::move(filePath)) {
    load();
}

const std::vector<Task>& TaskStore::tasks() const noexcept { return tasks_; }
std::vector<Task>& TaskStore::tasks() noexcept { return tasks_; }

void TaskStore::addTask(Task task) { tasks_.push_back(std::move(task)); }

bool TaskStore::removeAt(std::size_t index) {
    if (index >= tasks_.size()) return false;
    tasks_.erase(tasks_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

bool TaskStore::load() {
    std::ifstream input(filePath_);
    if (!input) return false; // A missing file is a normal first-run condition.

    std::vector<Task> loaded;
    int completed = 0;
    int priority = 1;
    std::string title;
    std::string category;
    std::string dueDate;
    std::string createdAt;

    while (input >> completed >> priority >> std::quoted(title)
                 >> std::quoted(category) >> std::quoted(dueDate)
                 >> std::quoted(createdAt)) {
        if (priority < 0 || priority > 2) continue;
        Task task(title, category, static_cast<Task::Priority>(priority), dueDate);
        task.setCompleted(completed != 0);
        task.setCreatedAt(createdAt);
        loaded.push_back(std::move(task));
    }

    tasks_ = std::move(loaded);
    return !input.bad();
}

bool TaskStore::save() const {
    std::ofstream output(filePath_, std::ios::trunc);
    if (!output) return false;

    for (const Task& task : tasks_) {
        output << (task.completed() ? 1 : 0) << ' '
               << static_cast<int>(task.priority()) << ' '
               << std::quoted(task.title()) << ' '
               << std::quoted(task.category()) << ' '
               << std::quoted(task.dueDate()) << ' '
               << std::quoted(task.createdAt()) << '\n';
    }
    return output.good();
}

const std::string& TaskStore::filePath() const noexcept { return filePath_; }
