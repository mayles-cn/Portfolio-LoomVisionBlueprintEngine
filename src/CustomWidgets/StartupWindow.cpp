#include "StartupWindow.h"

#include <QEasingCurve>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QProgressBar>
#include <QPropertyAnimation>
#include <QScreen>
#include <QShowEvent>
#include <QVBoxLayout>

namespace {
constexpr int kStartupDelayMs = 1000;
constexpr int kLogoSize = 132;
constexpr int kProgressMax = 1000;
constexpr int kProgressHeight = 6;
constexpr float kVersion = 0.1f;

const QString kProjectName = QStringLiteral("LoomVision Blueprint Engine");
const QString kProjectSlogan =
    QString::fromUtf8(u8"\u7ec7\u5fae\u6210\u76ee\uff0c\u4e00\u77ac\u5373\u771f");
const QString kProjectSubtitle =
    QString::fromUtf8(u8"\u6b22\u8fce\u4f7f\u7528\u7ec7\u76ee\u89c6\u89c9\u5f15\u64ce! \u5f00\u53d1\u7248\u672c ");
}

StartupWindow::StartupWindow(QWidget* parent)
    : QWidget(parent, Qt::SplashScreen | Qt::FramelessWindowHint) {
    setupUi();
}

StartupWindow::~StartupWindow() = default;

void StartupWindow::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    centerOnScreen();

    if (m_timerStarted) {
        return;
    }

    m_timerStarted = true;
    m_progressAnimation->stop();
    m_progressBar->setValue(0);
    m_progressAnimation->start();
}

void StartupWindow::setupUi() {
    setObjectName("startupWindow");
    setFixedSize(800, 400);
    setWindowTitle(kProjectName);

    setStyleSheet(R"(
        QWidget#startupWindow {
            background: qlineargradient(
                x1: 0, y1: 0, x2: 1, y2: 1,
                stop: 0 #66717a,
                stop: 1 #191d24
            );
            border: 1px solid #b4c3d1;
            border-radius: 20px;
        }
        QLabel#titleLabel {
            color: #d9e1e6;
            font-size: 34px;
            font-weight: 700;
            font-family: "Microsoft YaHei", "Segoe UI", sans-serif;
        }
        QLabel#nameLabel {
            color: #c0cad1;
            font-size: 13px;
            font-weight: 600;
            letter-spacing: 1px;
            font-family: "Segoe UI", "Microsoft YaHei", sans-serif;
        }
        QLabel#subtitleLabel {
            color: #a5b2bc;
            font-size: 14px;
            font-family: "Microsoft YaHei", "Segoe UI", sans-serif;
        }
        QProgressBar#startupProgress {
            background-color: rgba(255, 255, 255, 0.12);
            border: none;
        }
        QProgressBar#startupProgress::chunk {
            background-color: #dbe8f1;
            margin: 0px;
        }
    )");

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(36, 32, 36, 32);
    layout->setSpacing(0);

    auto* contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(28);

    auto* logoLabel = new QLabel(this);
    logoLabel->setFixedSize(kLogoSize + 12, kLogoSize + 12);
    logoLabel->setAlignment(Qt::AlignCenter);
    logoLabel->setPixmap(QPixmap(":/images/logo.png")
                             .scaled(kLogoSize, kLogoSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    auto* textLayout = new QVBoxLayout();
    textLayout->setContentsMargins(0, 0, 0, 0);
    textLayout->setSpacing(6);

    auto* nameLabel = new QLabel(kProjectName, this);
    nameLabel->setObjectName("nameLabel");
    nameLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    auto* titleLabel = new QLabel(kProjectSlogan, this);
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    auto* subtitleLabel = new QLabel(kProjectSubtitle + QString::number(kVersion, 'f', 1), this);
    subtitleLabel->setObjectName("subtitleLabel");
    subtitleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    subtitleLabel->setWordWrap(true);

    textLayout->addStretch();
    textLayout->addWidget(nameLabel);
    textLayout->addWidget(titleLabel);
    textLayout->addWidget(subtitleLabel);
    textLayout->addStretch();

    layout->addStretch();
    contentLayout->addStretch();
    contentLayout->addWidget(logoLabel, 0, Qt::AlignVCenter);
    contentLayout->addLayout(textLayout, 0);
    contentLayout->addStretch();
    layout->addLayout(contentLayout);
    layout->addStretch();

    m_progressBar = new QProgressBar(this);
    m_progressBar->setObjectName("startupProgress");
    m_progressBar->setRange(0, kProgressMax);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(false);
    m_progressBar->setFixedHeight(kProgressHeight);
    m_progressBar->setFixedWidth(width());
    m_progressBar->move(0, height() - m_progressBar->height());
    m_progressBar->raise();

    m_progressAnimation = new QPropertyAnimation(m_progressBar, "value", this);
    m_progressAnimation->setDuration(kStartupDelayMs);
    m_progressAnimation->setStartValue(0);
    m_progressAnimation->setEndValue(kProgressMax);
    m_progressAnimation->setEasingCurve(QEasingCurve::Linear);
    connect(m_progressAnimation, &QPropertyAnimation::finished, this, [this]() {
        m_progressBar->setValue(kProgressMax);
        emit startupDelayFinished();
    });
}

void StartupWindow::centerOnScreen() {
    if (const QScreen* currentScreen = screen()) {
        const QRect availableGeometry = currentScreen->availableGeometry();
        move(availableGeometry.center().x() - width() / 2,
             availableGeometry.center().y() - height() / 2);
    }
}
