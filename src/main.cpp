#include <QApplication>
#include <QTimer>
#include <memory>

#include <QtNodes/internal/ConnectionStyle.h>
#include "MainWindow.h"
#include "CustomWidgets/StartupWindow.h"

static void setStyle() {
    QtNodes::ConnectionStyle::setConnectionStyle(
        R"(
  {
    "ConnectionStyle": {
      "ConstructionColor": "gray",
      "NormalColor": "black",
      "SelectedColor": "gray",
      "SelectedHaloColor": "deepskyblue",
      "HoveredColor": "deepskyblue",

      "LineWidth": 3.0,
      "ConstructionLineWidth": 2.0,
      "PointDiameter": 10.0,

      "UseDataDefinedColors": true
    }
  }
  )");
}

int main(int argc, char* argv[]) {
    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/images/logo.png"));
    setStyle();

    StartupWindow startupWindow;
    startupWindow.show();

    std::unique_ptr<MainWindow> mainWindow;
    QObject::connect(&startupWindow, &StartupWindow::startupDelayFinished, &a, [&]() {
        if (mainWindow) {
            return;
        }

        mainWindow = std::make_unique<MainWindow>();
        mainWindow->show();
        startupWindow.close();
    });

    return a.exec();
}
