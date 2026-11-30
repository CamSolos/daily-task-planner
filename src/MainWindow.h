#pragma once

#include "TaskStore.h"

class TaskPlanner {
public:
    TaskPlanner();
    void run();

private:
    TaskStore store_;

    void showMenu() const;
    void listTasks() const;
    void addTask();
    void toggleTask();
    void editTask();
    void deleteTask();
    bool saveChanges();
};
