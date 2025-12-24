#include "MainWindow.h"
#include "glad/glad.h"
#include <QtWidgets/QApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    if (!gladLoadGL())
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
