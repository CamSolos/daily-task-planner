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

std::string todayIsoDate() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    const std::tm* local = std::localtime(&time);
    if (local == nullptr) return {};

    std::ostringstream result;
    result << std::put_time(local, "%Y-%m-%d");
    return result.str();
}

bool isLeapYear(int year) noexcept {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

bool hasValidCalendarDate(const std::string& date) noexcept {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;

    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }

    const int year = (date[0] - '0') * 1000 + (date[1] - '0') * 100 +
                     (date[2] - '0') * 10 + (date[3] - '0');
    const int month = (date[5] - '0') * 10 + (date[6] - '0');
    const int day = (date[8] - '0') * 10 + (date[9] - '0');
    if (year < 1 || month < 1 || month > 12) return false;

    constexpr int daysPerMonth[] = {31, 28, 31, 30, 31, 30,
                                    31, 31, 30, 31, 30, 31};
    int maxDay = daysPerMonth[month - 1];
    if (month == 2 && isLeapYear(year)) maxDay = 29;
    return day >= 1 && day <= maxDay;
}
}

Task::Task(std::string title, std::string category, Priority priority,
           std::string dueDate)
    : title_(std::move(title)), category_(std::move(category)),
      priority_(priority), createdAt_(currentTimestamp()) {
    setDueDate(std::move(dueDate));
}

const std::string& Task::title() const noexcept { return title_; }
void Task::setTitle(std::string title) { title_ = std::move(title); }

const std::string& Task::category() const noexcept { return category_; }
void Task::setCategory(std::string category) { category_ = std::move(category); }

Task::Priority Task::priority() const noexcept { return priority_; }
void Task::setPriority(Priority priority) noexcept { priority_ = priority; }

bool Task::completed() const noexcept { return completed_; }
void Task::setCompleted(bool completed) noexcept { completed_ = completed; }

const std::string& Task::dueDate() const noexcept { return dueDate_; }

bool Task::isValidDueDate(const std::string& dueDate) noexcept {
    if (dueDate.empty()) return true;
    if (!hasValidCalendarDate(dueDate)) return false;
    const std::string today = todayIsoDate();
    return today.empty() || dueDate >= today;
}

bool Task::setDueDate(std::string dueDate) {
    if (!isValidDueDate(dueDate)) return false;
    dueDate_ = std::move(dueDate);
    return true;
}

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
