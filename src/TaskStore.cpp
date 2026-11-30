#include "TaskStore.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

namespace {
QString dataFilePath() {
    const QString dir = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + "/tasks.json";
}
}

TaskStore::TaskStore() { load(); }

std::vector<Task>& TaskStore::tasks() { return tasks_; }
const std::vector<Task>& TaskStore::tasks() const { return tasks_; }

void TaskStore::addTask(const Task& task) { tasks_.push_back(task); }
void TaskStore::removeAt(std::size_t index) {
    if (index < tasks_.size()) tasks_.erase(tasks_.begin() + index);
}

bool TaskStore::load() {
    QFile file(dataFilePath());
    if (!file.open(QIODevice::ReadOnly)) return false;

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isArray()) return false;

    tasks_.clear();
    for (const QJsonValue& value : document.array()) {
        const QJsonObject object = value.toObject();
        Task::Priority priority = static_cast<Task::Priority>(
            object.value("priority").toInt(static_cast<int>(Task::Priority::Medium)));

        std::optional<QDate> dueDate;
        const QString due = object.value("dueDate").toString();
        if (!due.isEmpty()) dueDate = QDate::fromString(due, Qt::ISODate);

        Task task(object.value("title").toString(),
                  object.value("category").toString("Personal"),
                  priority, dueDate);
        task.setCompleted(object.value("completed").toBool());

        const QDateTime created = QDateTime::fromString(
            object.value("createdAt").toString(), Qt::ISODate);
        if (created.isValid()) task.setCreatedAt(created);
        tasks_.push_back(task);
    }
    return true;
}

bool TaskStore::save() const {
    QJsonArray array;
    for (const Task& task : tasks_) {
        QJsonObject object;
        object["title"] = task.title();
        object["category"] = task.category();
        object["priority"] = static_cast<int>(task.priority());
        object["completed"] = task.completed();
        object["dueDate"] = task.dueDate()
            ? task.dueDate()->toString(Qt::ISODate) : QString();
        object["createdAt"] = task.createdAt().toString(Qt::ISODate);
        array.append(object);
    }

    QFile file(dataFilePath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    file.write(QJsonDocument(array).toJson(QJsonDocument::Indented));
    return true;
}
