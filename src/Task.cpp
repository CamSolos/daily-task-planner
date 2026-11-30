#include "Task.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <utility>

namespace {
std::string currentTimestamp() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    const std::tm* local = std::localtime(&time);
    if (local == nullptr) return "unknown";

    std::ostringstream result;
    result << std::put_time(local, "%Y-%m-%d %H:%M");
    return result.str();
}
}

Task::Task(std::string title, std::string category, Priority priority,
           std::string dueDate)
    : title_(std::move(title)), category_(std::move(category)),
      priority_(priority), dueDate_(std::move(dueDate)),
      createdAt_(currentTimestamp()) {}

const std::string& Task::title() const noexcept { return title_; }
void Task::setTitle(std::string title) { title_ = std::move(title); }

const std::string& Task::category() const noexcept { return category_; }
void Task::setCategory(std::string category) { category_ = std::move(category); }

Task::Priority Task::priority() const noexcept { return priority_; }
void Task::setPriority(Priority priority) noexcept { priority_ = priority; }

bool Task::completed() const noexcept { return completed_; }
void Task::setCompleted(bool completed) noexcept { completed_ = completed; }

const std::string& Task::dueDate() const noexcept { return dueDate_; }
void Task::setDueDate(std::string dueDate) { dueDate_ = std::move(dueDate); }

const std::string& Task::createdAt() const noexcept { return createdAt_; }
void Task::setCreatedAt(std::string createdAt) { createdAt_ = std::move(createdAt); }

const char* Task::priorityText(Priority priority) noexcept {
    switch (priority) {
    case Priority::Low: return "Low";
    case Priority::Medium: return "Medium";
    case Priority::High: return "High";
    }
    return "Medium";
}
