#ifndef GLWIDGET_H
#define GLWIDGET_H

// 1. 必须最先包含 GLAD
#include <glad/glad.h>

// 2. 包含 Qt 组件
#include <QOpenGLWidget>
#include <QOpenGLContext>

class GLWidget : public QOpenGLWidget {
    Q_OBJECT

public:
    // 使用构造函数透传
    explicit GLWidget(QWidget *parent = nullptr);
    ~GLWidget();

protected:
    // 覆盖 Qt 的虚函数
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
};

#endif // GLWIDGET_H
