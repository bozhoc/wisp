#include <QApplication>
#include <QStandardPaths>
#include "app/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("wisp");

    app.setStyle("Fusion");

    QString config_directory = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(config_directory);

    QString stylesheet = config_directory + "/style.css";

    // if custom stylsheet doesn't exist we load the embeded one
    QFile style(QFile::exists(stylesheet) ? stylesheet : QString(":/style.css"));
    if (style.open(QFile::ReadOnly))
        app.setStyleSheet(style.readAll());

    MainWindow window;
    window.show();

    return app.exec();
}