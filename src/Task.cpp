#include "Task.h"

#include <QDateTime>

Task::Task(QString title, QString category, Priority priority,
           std::optional<QDate> dueDate)
    : title_(std::move(title)), category_(std::move(category)),
      priority_(priority), dueDate_(dueDate) {}

const QString& Task::title() const { return title_; }
void Task::setTitle(const QString& title) { title_ = title; }

const QString& Task::category() const { return category_; }
void Task::setCategory(const QString& category) { category_ = category; }

Task::Priority Task::priority() const { return priority_; }
void Task::setPriority(Priority priority) { priority_ = priority; }

bool Task::completed() const { return completed_; }
void Task::setCompleted(bool completed) { completed_ = completed; }

std::optional<QDate> Task::dueDate() const { return dueDate_; }
void Task::setDueDate(std::optional<QDate> dueDate) { dueDate_ = dueDate; }

QDateTime Task::createdAt() const { return createdAt_; }
void Task::setCreatedAt(const QDateTime& createdAt) { createdAt_ = createdAt; }

QString Task::priorityText(Priority priority) {
    switch (priority) {
    case Priority::Low: return "Low";
    case Priority::Medium: return "Medium";
    case Priority::High: return "High";
    }
    return "Medium";
}
