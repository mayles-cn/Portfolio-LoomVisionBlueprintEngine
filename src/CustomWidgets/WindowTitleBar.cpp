#include "WindowTitleBar.h"
#include "StyleSettings.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPushButton>

namespace {

QPushButton* createTitleButton(const QString& objectName,
                               const QString& iconPath,
                               const QSize& iconSize,
                               const QSize& buttonSize,
                               QWidget* parent)
{
    auto* button = new QPushButton(parent);
    button->setObjectName(objectName);
    button->setFlat(true);
    button->setCursor(Qt::ArrowCursor);
    button->setFocusPolicy(Qt::NoFocus);
    button->setIcon(QIcon(iconPath));
    button->setIconSize(iconSize);
    button->setFixedSize(buttonSize);
    return button;
}

} // namespace

WindowTitleBar::WindowTitleBar(QWidget* targetWindow, QWidget* parent)
    : QWidget(parent)
    , m_targetWindow(targetWindow)
{
    const auto& style = AppStyle::current();
    const QSize titleIconSize(style.titleBarIconSize, style.titleBarIconSize);
    const QSize titleButtonSize(style.titleBarButtonWidth, style.titleBarButtonHeight);

    setObjectName("windowTitleBar");
    setFixedHeight(style.titleBarHeight);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(10, 3, 4, 3);
    layout->setSpacing(4);

    m_titleLabel = new QLabel(this);
    m_titleLabel->setObjectName("windowTitleLabel");
    m_titleLabel->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    layout->addWidget(m_titleLabel, 0);

    layout->addStretch(1);

    auto* searchWrap = new QWidget(this);
    searchWrap->setObjectName("windowTitleSearchWrap");
    searchWrap->setFixedWidth(style.titleBarSearchWidth);
    auto* searchLayout = new QHBoxLayout(searchWrap);
    searchLayout->setContentsMargins(10, 2, 10, 2);
    searchLayout->setSpacing(6);

    auto* searchIcon = new QLabel(searchWrap);
    searchIcon->setObjectName("windowTitleSearchIcon");
    const QPixmap searchPixmap(style.titleBarSearchIconPath);
    searchIcon->setPixmap(searchPixmap.scaled(
        14, 14, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    searchIcon->setFixedSize(14, 14);
    searchLayout->addWidget(searchIcon);

    m_searchEdit = new QLineEdit(searchWrap);
    m_searchEdit->setObjectName("windowTitleSearchEdit");
    m_searchEdit->setPlaceholderText(style.titleBarSearchPlaceholder);
    m_searchEdit->setClearButtonEnabled(true);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &WindowTitleBar::searchTextChanged);
    searchLayout->addWidget(m_searchEdit, 1);

    layout->addWidget(searchWrap, 0, Qt::AlignVCenter);

    layout->addStretch(1);

    m_minimizeButton
        = createTitleButton(QStringLiteral("titleBarButton"),
                            QStringLiteral(":/images/minus.png"),
                            titleIconSize,
                            titleButtonSize,
                            this);
    connect(m_minimizeButton, &QPushButton::clicked, this, [this]() {
        if (m_targetWindow) {
            m_targetWindow->showMinimized();
        }
    });
    layout->addWidget(m_minimizeButton);

    m_closeButton = createTitleButton(QStringLiteral("titleBarCloseButton"),
                                      QStringLiteral(":/images/exit.png"),
                                      titleIconSize,
                                      titleButtonSize,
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
