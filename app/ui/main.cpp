#include <QApplication>
#include <QWidget>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Infotainment");
    window.resize(800,480);
    window.show();
    return app.exec();
}