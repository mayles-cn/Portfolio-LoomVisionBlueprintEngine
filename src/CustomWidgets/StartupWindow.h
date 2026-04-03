#ifndef STARTUPWINDOW_H
#define STARTUPWINDOW_H

#include <QWidget>

class QProgressBar;
class QPropertyAnimation;
class QShowEvent;

class StartupWindow final : public QWidget {
    Q_OBJECT

public:
    explicit StartupWindow(QWidget* parent = nullptr);

    ~StartupWindow() override;

signals:
    void startupDelayFinished();

protected:
    void showEvent(QShowEvent* event) override;

private:
    void setupUi();
    void centerOnScreen();

private:
    bool m_timerStarted = false;
    QProgressBar* m_progressBar = nullptr;
    QPropertyAnimation* m_progressAnimation = nullptr;
};

#endif // STARTUPWINDOW_H
