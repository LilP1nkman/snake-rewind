#include "main_window.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    snake_rewind::MainWindow window;
    window.show();
    return application.exec();
}
