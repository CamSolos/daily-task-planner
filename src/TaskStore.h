#pragma once

#include "Task.h"

#include <cstddef>
#include <string>
#include <vector>

class TaskStore {
public:
    explicit TaskStore(std::string filePath = "tasks.txt");

    const std::vector<Task>& tasks() const noexcept;
    std::vector<Task>& tasks() noexcept;

    void addTask(Task task);
    bool removeAt(std::size_t index);
    bool load();
    bool save() const;
    const std::string& filePath() const noexcept;

private:
    std::string filePath_;
    std::vector<Task> tasks_;
};
