#include "WindowTitleBar.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>

namespace {

QPushButton* createTitleButton(const QString& objectName,
                               const QString& iconPath,
                               QWidget* parent)
{
    auto* button = new QPushButton(parent);
    button->setObjectName(objectName);
    button->setFlat(true);
    button->setCursor(Qt::ArrowCursor);
    button->setFocusPolicy(Qt::NoFocus);
    button->setIcon(QIcon(iconPath));
    button->setIconSize(QSize(12, 12));
    button->setFixedSize(32, 24);
    return button;
}

} // namespace

WindowTitleBar::WindowTitleBar(QWidget* targetWindow, QWidget* parent)
    : QWidget(parent)
    , m_targetWindow(targetWindow)
{
    setObjectName("windowTitleBar");
    setFixedHeight(30);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(10, 3, 4, 3);
    layout->setSpacing(4);

    m_titleLabel = new QLabel(this);
    m_titleLabel->setObjectName("windowTitleLabel");
    m_titleLabel->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    layout->addWidget(m_titleLabel, 1);

    m_minimizeButton
        = createTitleButton(QStringLiteral("titleBarButton"), QStringLiteral(":/images/minus.png"), this);
    connect(m_minimizeButton, &QPushButton::clicked, this, [this]() {
        if (m_targetWindow) {
            m_targetWindow->showMinimized();
        }
    });
    layout->addWidget(m_minimizeButton);

    m_closeButton = createTitleButton(QStringLiteral("titleBarCloseButton"),
                                      QStringLiteral(":/images/exit.png"),
                                      this);
    connect(m_closeButton, &QPushButton::clicked, this, [this]() {
        if (m_targetWindow) {
            m_targetWindow->close();
        }
    });
    layout->addWidget(m_closeButton);

    if (m_targetWindow) {
        m_targetWindow->installEventFilter(this);
    }

    syncWindowTitle();
}

bool WindowTitleBar::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_targetWindow) {
        switch (event->type()) {
        case QEvent::WindowTitleChange:
            syncWindowTitle();
            break;
        default:
            break;
        }
    }

    return QWidget::eventFilter(watched, event);
}

void WindowTitleBar::mouseMoveEvent(QMouseEvent* event)
{
    if (!m_dragging || !m_targetWindow || !event->buttons().testFlag(Qt::LeftButton)) {
        QWidget::mouseMoveEvent(event);
        return;
    }

    if (m_targetWindow->windowState().testFlag(Qt::WindowMaximized)) {
        QWidget::mouseMoveEvent(event);
        return;
    }

    m_targetWindow->move(event->globalPosition().toPoint() - m_dragOffset);
    event->accept();
}

void WindowTitleBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && m_targetWindow) {
        m_dragging = true;
        m_dragOffset = event->globalPosition().toPoint() - m_targetWindow->frameGeometry().topLeft();
        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void WindowTitleBar::mouseReleaseEvent(QMouseEvent* event)
{
    m_dragging = false;
    QWidget::mouseReleaseEvent(event);
}

void WindowTitleBar::syncWindowTitle()
{
    if (!m_targetWindow || !m_titleLabel) {
        return;
    }

    m_titleLabel->setText(m_targetWindow->windowTitle());
}
