#include <QApplication>
#include <QSurfaceFormat>
#include "glwidget.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // 设置 OpenGL 版本（例如 4.5 Core Profile）
    QSurfaceFormat format;
    format.setVersion(4, 5);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    GLWidget w;
    w.resize(800, 600);
    w.show();

    return a.exec();
}
