#include "MetaBallWidget.h"
#include <QOpenGLContext>

MetaBallWidget::MetaBallWidget(QWidget* parent)
{
}

MetaBallWidget::~MetaBallWidget()
{
}

void MetaBallWidget::initializeGL()
{
    
}

void MetaBallWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

void MetaBallWidget::paintGL()
{

}
