#include "glwidget.h"
#include <QDebug>

GLWidget::GLWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
}

GLWidget::~GLWidget()
{
}

void GLWidget::initializeGL()
{
    // 使用 Lambda 表达式包装 Qt 的 getProcAddress
    // 由于 Lambda 没有捕获变量 []，它可以被安全地转换为 GLAD 所需的 C 风格函数指针
    auto loadProc = [](const char *name) -> void* {
        return reinterpret_cast<void*>(
            QOpenGLContext::currentContext()->getProcAddress(name)
        );
    };

    // 初始化 GLAD
    if (!gladLoadGLLoader((GLADloadproc)loadProc)) {
        qCritical() << "GLAD 驱动加载失败！";
        return;
    }

    // 打印调试信息
    qDebug() << "OpenGL Vendor:  " << (const char*)glGetString(GL_VENDOR);
    qDebug() << "OpenGL Renderer:" << (const char*)glGetString(GL_RENDERER);
    qDebug() << "OpenGL Version: " << (const char*)glGetString(GL_VERSION);

    // 设置背景颜色
    glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
}

void GLWidget::resizeGL(int w, int h)
{
    // 设置视口区域
    glViewport(0, 0, w, h);
}

void GLWidget::paintGL()
{
    // 清除屏幕
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // TODO: 在这里编写你的原生 OpenGL 渲染指令 (例如 glDrawArrays)
}
