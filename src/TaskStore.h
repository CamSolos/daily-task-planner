#pragma once

#include "Task.h"

#include <vector>

class TaskStore {
public:
    TaskStore();

    std::vector<Task>& tasks();
    const std::vector<Task>& tasks() const;

    void addTask(const Task& task);
    void removeAt(std::size_t index);
    bool save() const;

private:
    std::vector<Task> tasks_;

    bool load();
};
