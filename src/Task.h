#pragma once

#include <QDate>
#include <QDateTime>
#include <QString>

#include <optional>

class Task {
public:
    enum class Priority { Low, Medium, High };

    Task() = default;
    Task(QString title, QString category, Priority priority,
         std::optional<QDate> dueDate);

    const QString& title() const;
    void setTitle(const QString& title);

    const QString& category() const;
    void setCategory(const QString& category);

    Priority priority() const;
    void setPriority(Priority priority);

    bool completed() const;
    void setCompleted(bool completed);

    std::optional<QDate> dueDate() const;
    void setDueDate(std::optional<QDate> dueDate);

    QDateTime createdAt() const;
    void setCreatedAt(const QDateTime& createdAt);

    static QString priorityText(Priority priority);

private:
    QString title_;
    QString category_ = "Personal";
    Priority priority_ = Priority::Medium;
    bool completed_ = false;
    std::optional<QDate> dueDate_;
    QDateTime createdAt_ = QDateTime::currentDateTime();
};
