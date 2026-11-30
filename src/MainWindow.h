#pragma once

#include "Task.h"
#include "TaskStore.h"

#include <QComboBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void addTask();
    void editSelectedTask();
    void deleteSelectedTask();
    void toggleSelectedTask();
    void refreshTaskTable();
    void applyFilter();

private:
    enum Column { Completed = 0, Title, Category, Priority, DueDate, Created };

    QLineEdit* titleInput_;
    QComboBox* categoryInput_;
    QComboBox* priorityInput_;
    QComboBox* filterCombo_;
    QComboBox* sortCombo_;
    QTableWidget* table_;
    QLabel* summaryLabel_;

    TaskStore store_;

    void setupUi();
    void applyStyle();
    void saveAndRefresh();
};
