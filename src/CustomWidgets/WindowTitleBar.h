#ifndef WINDOWTITLEBAR_H
#define WINDOWTITLEBAR_H

#include <QString>
#include <QWidget>

class QLabel;
class QLineEdit;
class QPushButton;

class WindowTitleBar final : public QWidget {
    Q_OBJECT

public:
    explicit WindowTitleBar(QWidget* targetWindow, QWidget* parent = nullptr);

signals:
    void searchTextChanged(const QString& text);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void syncWindowTitle();

private:
    QWidget* m_targetWindow = nullptr;
    QLabel* m_titleLabel = nullptr;
    QLineEdit* m_searchEdit = nullptr;
    QPushButton* m_minimizeButton = nullptr;
    QPushButton* m_closeButton = nullptr;
    bool m_dragging = false;
    QPoint m_dragOffset;
};

#endif // WINDOWTITLEBAR_H
