#pragma once
#include <learnopengl/camera.h>
#include <QOpenGLWidget>

class MetaBallWidget : public QOpenGLWidget
{
	Q_OBJECT

public:
    explicit MetaBallWidget(QWidget* parent = nullptr);

    ~MetaBallWidget();

protected:
    virtual void initializeGL();

    virtual void resizeGL(int w, int h);

    virtual void paintGL();

private:

};

