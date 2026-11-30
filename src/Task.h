#pragma once

#include <string>

class Task {
public:
    enum class Priority { Low = 0, Medium = 1, High = 2 };

    Task() = default;
    Task(std::string title, std::string category, Priority priority,
         std::string dueDate = {});

    const std::string& title() const noexcept;
    void setTitle(std::string title);

    const std::string& category() const noexcept;
    void setCategory(std::string category);

    Priority priority() const noexcept;
    void setPriority(Priority priority) noexcept;

    bool completed() const noexcept;
    void setCompleted(bool completed) noexcept;

    const std::string& dueDate() const noexcept;
    // Empty dates are allowed. Non-empty dates must be real YYYY-MM-DD dates
    // that are today or later. Returns false and leaves the date unchanged otherwise.
    bool setDueDate(std::string dueDate);
    static bool isValidDueDate(const std::string& dueDate) noexcept;

    const std::string& createdAt() const noexcept;
    void setCreatedAt(std::string createdAt);

    static const char* priorityText(Priority priority) noexcept;

private:
    std::string title_;
    std::string category_ = "Personal";
    Priority priority_ = Priority::Medium;
    bool completed_ = false;
    std::string dueDate_;
    std::string createdAt_;
};
