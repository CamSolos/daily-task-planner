#include "MainWindow.h"

#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>

#include <algorithm>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setupUi();
    applyStyle();
    refreshTaskTable();
}

void MainWindow::setupUi() {
    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    titleInput_ = new QLineEdit;
    titleInput_->setPlaceholderText("What needs to be done?");

    categoryInput_ = new QComboBox;
    categoryInput_->addItems({"Personal", "Work", "School", "Health", "Shopping"});

    priorityInput_ = new QComboBox;
    priorityInput_->addItems({"Low", "Medium", "High"});
    priorityInput_->setCurrentIndex(1);

    filterCombo_ = new QComboBox;
    filterCombo_->addItems({"All Tasks", "Active", "Completed", "Due Today"});

    sortCombo_ = new QComboBox;
    sortCombo_->addItems({"Newest", "Due Date", "Priority", "Title"});

    QPushButton* addButton = new QPushButton("+ Add Task");
    QPushButton* editButton = new QPushButton("Edit");
    QPushButton* completeButton = new QPushButton("Complete");
    QPushButton* deleteButton = new QPushButton("Delete");

    table_ = new QTableWidget;
    table_->setColumnCount(6);
    table_->setHorizontalHeaderLabels({"", "Task", "Category", "Priority", "Due", "Created"});
    table_->horizontalHeader()->setStretchLastSection(true);
    table_->setColumnWidth(0, 46);
    table_->setColumnWidth(1, 360);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->verticalHeader()->setVisible(false);

    summaryLabel_ = new QLabel;

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editSelectedTask);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedTask);
    connect(completeButton, &QPushButton::clicked, this, &MainWindow::toggleSelectedTask);
    connect(filterCombo_, &QComboBox::currentTextChanged, this, &MainWindow::applyFilter);
    connect(sortCombo_, &QComboBox::currentTextChanged, this, &MainWindow::refreshTaskTable);

    QHBoxLayout* inputRow = new QHBoxLayout;
    inputRow->addWidget(titleInput_, 4);
    inputRow->addWidget(categoryInput_, 1);
    inputRow->addWidget(priorityInput_, 1);
    inputRow->addWidget(addButton);

    QHBoxLayout* controls = new QHBoxLayout;
    controls->addWidget(new QLabel("Show:"));
    controls->addWidget(filterCombo_);
    controls->addWidget(new QLabel("Sort:"));
    controls->addWidget(sortCombo_);
    controls->addStretch();
    controls->addWidget(editButton);
    controls->addWidget(completeButton);
    controls->addWidget(deleteButton);

    QVBoxLayout* layout = new QVBoxLayout(central);
    QLabel* heading = new QLabel("Daily Task Planner");
    heading->setObjectName("heading");
    layout->addWidget(heading);
    layout->addLayout(inputRow);
    layout->addLayout(controls);
    layout->addWidget(summaryLabel_);
    layout->addWidget(table_);
}

void MainWindow::applyStyle() {
    setStyleSheet(R"(
        QMainWindow, QWidget { background: #f5f7fb; color: #1f2937; font-family: "Segoe UI", sans-serif; font-size: 14px; }
        QLabel#heading { color: #4f46e5; font-size: 28px; font-weight: 700; margin: 8px 0 12px 0; }
        QLineEdit, QComboBox { background: white; border: 1px solid #d8deea; border-radius: 8px; padding: 9px; }
        QLineEdit:focus, QComboBox:focus { border: 2px solid #6366f1; }
        QPushButton { background: #6366f1; color: white; border: none; border-radius: 8px; padding: 9px 14px; font-weight: 600; }
        QPushButton:hover { background: #4f46e5; }
        QPushButton:pressed { background: #4338ca; }
        QTableWidget { background: white; border: 1px solid #e5e7eb; border-radius: 10px; gridline-color: #edf0f5; }
        QHeaderView::section { background: #eef2ff; color: #4f46e5; border: none; padding: 10px; font-weight: 700; }
        QTableWidget::item { padding: 8px; border-bottom: 1px solid #edf0f5; }
        QTableWidget::item:selected { background: #e0e7ff; color: #312e81; }
    )");
}

void MainWindow::addTask() {
    const QString title = titleInput_->text().trimmed();
    if (title.isEmpty()) {
        QMessageBox::warning(this, "Missing title", "Please enter a task title.");
        return;
    }

    Task::Priority priority = static_cast<Task::Priority>(priorityInput_->currentIndex());
    store_.addTask(Task(title, categoryInput_->currentText(), priority, std::nullopt));
    titleInput_->clear();
    saveAndRefresh();
}

void MainWindow::editSelectedTask() {
    const int row = table_->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "No task selected", "Select a task to edit.");
        return;
    }

    const auto index = table_->item(row, 0)->data(Qt::UserRole).toULongLong();
    Task& task = store_.tasks().at(static_cast<std::size_t>(index));

    QDialog dialog(this);
    dialog.setWindowTitle("Edit Task");
    QLineEdit titleEdit(task.title());
    QComboBox categoryEdit;
    categoryEdit.addItems({"Personal", "Work", "School", "Health", "Shopping"});
    categoryEdit.setCurrentText(task.category());
    QComboBox priorityEdit;
    priorityEdit.addItems({"Low", "Medium", "High"});
    priorityEdit.setCurrentIndex(static_cast<int>(task.priority()));
    QDateEdit dueEdit;
    dueEdit.setCalendarPopup(true);
    dueEdit.setMinimumDate(QDate::currentDate().addDays(-3650));
    dueEdit.setDate(task.dueDate().value_or(QDate::currentDate()));

    QFormLayout form;
    form.addRow("Title:", &titleEdit);
    form.addRow("Category:", &categoryEdit);
    form.addRow("Priority:", &priorityEdit);
    form.addRow("Due date:", &dueEdit);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    dialog.setLayout(&form);

    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        const QString newTitle = titleEdit.text().trimmed();
        if (newTitle.isEmpty()) {
            QMessageBox::warning(this, "Missing title", "The task title cannot be empty.");
            return;
        }
        task.setTitle(newTitle);
        task.setCategory(categoryEdit.currentText());
        task.setPriority(static_cast<Task::Priority>(priorityEdit.currentIndex()));
        task.setDueDate(dueEdit.date());
        saveAndRefresh();
    }
}

void MainWindow::deleteSelectedTask() {
    const int row = table_->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "No task selected", "Select a task to delete.");
        return;
    }

    const auto index = table_->item(row, 0)->data(Qt::UserRole).toULongLong();
    if (QMessageBox::question(this, "Delete Task", "Delete this task?") == QMessageBox::Yes) {
        store_.removeAt(static_cast<std::size_t>(index));
        saveAndRefresh();
    }
}

void MainWindow::toggleSelectedTask() {
    const int row = table_->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "No task selected", "Select a task to complete.");
        return;
    }

    const auto index = table_->item(row, 0)->data(Qt::UserRole).toULongLong();
    Task& task = store_.tasks().at(static_cast<std::size_t>(index));
    task.setCompleted(!task.completed());
    saveAndRefresh();
}

void MainWindow::applyFilter() { refreshTaskTable(); }

void MainWindow::saveAndRefresh() {
    store_.save();
    refreshTaskTable();
}

void MainWindow::refreshTaskTable() {
    std::vector<std::pair<std::size_t, Task>> visible;
    const QString filter = filterCombo_->currentText();

    for (std::size_t i = 0; i < store_.tasks().size(); ++i) {
        const Task& task = store_.tasks()[i];
        if (filter == "Active" && task.completed()) continue;
        if (filter == "Completed" && !task.completed()) continue;
        if (filter == "Due Today" && (!task.dueDate() || task.dueDate().value() != QDate::currentDate())) continue;
        visible.emplace_back(i, task);
    }

    const QString sort = sortCombo_->currentText();
    std::sort(visible.begin(), visible.end(), [sort](const auto& a, const auto& b) {
        if (sort == "Title") return a.second.title().toLower() < b.second.title().toLower();
        if (sort == "Priority") return static_cast<int>(a.second.priority()) > static_cast<int>(b.second.priority());
        if (sort == "Due Date") {
            const QDate ad = a.second.dueDate().value_or(QDate::fromString("9999-12-31", Qt::ISODate));
            const QDate bd = b.second.dueDate().value_or(QDate::fromString("9999-12-31", Qt::ISODate));
            return ad < bd;
        }
        return a.second.createdAt() > b.second.createdAt();
    });

    table_->setRowCount(static_cast<int>(visible.size()));
    for (int row = 0; row < static_cast<int>(visible.size()); ++row) {
        const auto [originalIndex, task] = visible[row];

        QTableWidgetItem* check = new QTableWidgetItem(task.completed() ? "✓" : "○");
        check->setData(Qt::UserRole, static_cast<qulonglong>(originalIndex));
        check->setTextAlignment(Qt::AlignCenter);
        table_->setItem(row, Completed, check);

        table_->setItem(row, Title, new QTableWidgetItem(task.title()));
        table_->setItem(row, Category, new QTableWidgetItem(task.category()));
        table_->setItem(row, Priority, new QTableWidgetItem(Task::priorityText(task.priority())));
        table_->setItem(row, DueDate, new QTableWidgetItem(
            task.dueDate() ? task.dueDate()->toString("MMM d, yyyy") : "—"));
        table_->setItem(row, Created, new QTableWidgetItem(task.createdAt().toString("MMM d, yyyy")));

        if (task.completed()) {
            for (int column = 0; column < table_->columnCount(); ++column) {
                QFont font = table_->item(row, column)->font();
                font.setStrikeOut(true);
                table_->item(row, column)->setFont(font);
                table_->item(row, column)->setForeground(QColor("#9ca3af"));
            }
        }
    }

    const auto active = std::count_if(store_.tasks().begin(), store_.tasks().end(),
                                      [](const Task& task) { return !task.completed(); });
    summaryLabel_->setText(QString("%1 active task%2 • %3 total")
        .arg(active).arg(active == 1 ? "" : "s").arg(store_.tasks().size()));
}
