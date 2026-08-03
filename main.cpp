#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    MainWindow window;
    window.setWindowTitle("Formulas: Geometry and Algebra");
    window.resize(450, 400);
    window.show();

    return a.exec();
}
