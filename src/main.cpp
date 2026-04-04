#include <QApplication>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QIcon>
#include <memory>

#include "Config/StyleSettings.h"
#include "Config/VersionInfo.h"
#include "MainWindow.h"
#include "CustomWidgets/StartupWindow.h"

int main(int argc, char* argv[]) {
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/images/logo.png"));
    const auto versionInfo = AppVersion::load();
    QCoreApplication::setApplicationName(versionInfo.applicationName);
    QCoreApplication::setApplicationVersion(versionInfo.version);
    QGuiApplication::setApplicationDisplayName(versionInfo.displayName);
    AppStyle::apply(a, AppStyle::load());

    StartupWindow startupWindow;
    startupWindow.show();

    std::unique_ptr<MainWindow> mainWindow;
    QObject::connect(&startupWindow, &StartupWindow::startupDelayFinished, &a, [&]() {
        if (mainWindow) {
            return;
        }

        mainWindow = std::make_unique<MainWindow>();
        mainWindow->showMaximized();
        startupWindow.close();
    });

    return a.exec();
}
