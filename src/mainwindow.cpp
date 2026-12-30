#include "mainwindow.h"

GLWidget::GLWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
}

void GLWidget::initializeGL()
{
    initializeOpenGLFunctions();
}

void GLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void GLWidget::paintGL()
{
    glClearColor(0.20f, 0.30f, 0.35f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt 6 Static - Minimal OpenGL 3.3 Core");
    resize(640, 480);

    m_glWidget = new GLWidget(this);
    setCentralWidget(m_glWidget);
}
