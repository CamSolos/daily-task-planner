#include "MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QApplication::setApplicationName("Daily Task Planner");
    QApplication::setOrganizationName("DailyTaskPlanner");

    MainWindow window;
    window.resize(1120, 720);
    window.show();

    return app.exec();
}
