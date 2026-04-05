#include "VideoSourceInputModel.h"

#include <algorithm>

#include <QtCore/QDir>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

#include "Nodes/Conversor/MatQt.h"

VideoSourceInputModel::VideoSourceInputModel() = default;

VideoSourceInputModel::~VideoSourceInputModel()
{
    if (m_capture.isOpened()) {
        m_capture.release();
    }
}

unsigned int VideoSourceInputModel::nPorts(const QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::Out ? 1U : 0U;
}

QtNodes::NodeDataType VideoSourceInputModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

std::shared_ptr<QtNodes::NodeData> VideoSourceInputModel::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* VideoSourceInputModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* root = new QVBoxLayout(m_widget);

    auto* fileRow = new QHBoxLayout();
    m_pathEdit = new QLineEdit(m_widget);
    m_pathEdit->setReadOnly(true);
    m_openButton = new QPushButton(QStringLiteral("打开视频"), m_widget);
    fileRow->addWidget(m_pathEdit, 1);
    fileRow->addWidget(m_openButton);
    root->addLayout(fileRow);

    auto* rangeLayout = new QGridLayout();
    rangeLayout->addWidget(new QLabel(QStringLiteral("起始帧"), m_widget), 0, 0);
    m_startSpin = new QSpinBox(m_widget);
    m_startSpin->setRange(0, 0);
    rangeLayout->addWidget(m_startSpin, 0, 1);

    rangeLayout->addWidget(new QLabel(QStringLiteral("结束帧"), m_widget), 1, 0);
    m_endSpin = new QSpinBox(m_widget);
    m_endSpin->setRange(0, 0);
    rangeLayout->addWidget(m_endSpin, 1, 1);

    rangeLayout->addWidget(new QLabel(QStringLiteral("步进"), m_widget), 2, 0);
    m_stepSpin = new QSpinBox(m_widget);
    m_stepSpin->setRange(1, 9999);
    m_stepSpin->setValue(1);
    rangeLayout->addWidget(m_stepSpin, 2, 1);
    root->addLayout(rangeLayout);

    auto* actionRow = new QHBoxLayout();
    m_nextButton = new QPushButton(QStringLiteral("切换下一帧"), m_widget);
    m_nextButton->setEnabled(false);
    actionRow->addWidget(m_nextButton);
    root->addLayout(actionRow);

    m_statusLabel = new QLabel(QStringLiteral("未加载视频"), m_widget);
    m_statusLabel->setWordWrap(true);
    root->addWidget(m_statusLabel);

    m_previewLabel = new QLabel(QStringLiteral("无帧"), m_widget);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setMinimumSize(220, 140);
    root->addWidget(m_previewLabel);

    connect(m_openButton, &QPushButton::clicked, this, &VideoSourceInputModel::onOpenVideo);
    connect(m_nextButton, &QPushButton::clicked, this, &VideoSourceInputModel::onNextFrame);
    connect(m_startSpin, QOverload<int>::of(&QSpinBox::valueChanged), this,
            &VideoSourceInputModel::onStartFrameChanged);
    connect(m_endSpin, QOverload<int>::of(&QSpinBox::valueChanged), this,
            &VideoSourceInputModel::onEndFrameChanged);
    connect(m_stepSpin, QOverload<int>::of(&QSpinBox::valueChanged), this,
            &VideoSourceInputModel::onStepChanged);

    return m_widget;
}

QJsonObject VideoSourceInputModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json["path"] = m_path;
    json["startFrame"] = m_startFrame;
    json["endFrame"] = m_endFrame;
    json["step"] = m_step;
    json["currentFrame"] = m_currentFrame;
    return json;
}

void VideoSourceInputModel::load(const QJsonObject& json)
{
    const QString path = json.value("path").toString();
    if (path.isEmpty()) {
        return;
    }

    if (!openVideo(path)) {
        return;
    }

    m_startFrame = std::clamp(json.value("startFrame").toInt(0), 0, m_totalFrames - 1);
    m_endFrame = std::clamp(json.value("endFrame").toInt(m_totalFrames - 1), 0, m_totalFrames - 1);
    if (m_startFrame > m_endFrame) {
        m_startFrame = m_endFrame;
    }
    m_step = std::max(1, json.value("step").toInt(1));
    m_currentFrame = std::clamp(json.value("currentFrame").toInt(m_startFrame), m_startFrame, m_endFrame);

    updateRangeUi();
    seekAndReadFrame(m_currentFrame);
}

void VideoSourceInputModel::onOpenVideo()
{
    const QString path = QFileDialog::getOpenFileName(nullptr,
                                                      tr("Open Video"),
                                                      QDir::homePath(),
                                                      tr("Video Files (*.mp4 *.avi *.mov *.mkv *.wmv *.m4v)"));
    if (path.isEmpty()) {
        return;
    }

    openVideo(path);
}

void VideoSourceInputModel::onNextFrame()
{
    if (!m_capture.isOpened() || m_totalFrames <= 0) {
        return;
    }

    int nextFrame = m_currentFrame + m_step;
    if (nextFrame > m_endFrame) {
        nextFrame = m_startFrame;
    }

    seekAndReadFrame(nextFrame);
}

void VideoSourceInputModel::onStartFrameChanged(const int value)
{
    m_startFrame = std::max(0, value);
    if (m_startFrame > m_endFrame) {
        m_endFrame = m_startFrame;
    }

    updateRangeUi();

    if (m_currentFrame < m_startFrame || m_currentFrame > m_endFrame) {
        seekAndReadFrame(m_startFrame);
    }
}

void VideoSourceInputModel::onEndFrameChanged(const int value)
{
    m_endFrame = std::max(0, value);
    if (m_endFrame < m_startFrame) {
        m_startFrame = m_endFrame;
    }

    updateRangeUi();

    if (m_currentFrame < m_startFrame || m_currentFrame > m_endFrame) {
        seekAndReadFrame(m_startFrame);
    }
}

void VideoSourceInputModel::onStepChanged(const int value)
{
    m_step = std::max(1, value);
}

bool VideoSourceInputModel::openVideo(const QString& path)
{
    if (m_capture.isOpened()) {
        m_capture.release();
    }

    if (!m_capture.open(path.toStdString())) {
        updateStatusUi(QStringLiteral("打开视频失败"));
        m_outImageData.reset();
        emit dataUpdated(0);
        return false;
    }

    m_path = path;
    m_totalFrames = static_cast<int>(m_capture.get(cv::CAP_PROP_FRAME_COUNT));
    if (m_totalFrames <= 0) {
        m_totalFrames = 1;
    }

    m_startFrame = 0;
    m_endFrame = m_totalFrames - 1;
    m_step = 1;
    m_currentFrame = 0;

    if (m_pathEdit) {
        m_pathEdit->setText(m_path);
    }

    updateRangeUi();
    m_nextButton->setEnabled(true);

    return seekAndReadFrame(m_startFrame);
}

bool VideoSourceInputModel::seekAndReadFrame(const int frameIndex)
{
    if (!m_capture.isOpened()) {
        return false;
    }

    if (!m_capture.set(cv::CAP_PROP_POS_FRAMES, frameIndex)) {
        updateStatusUi(QStringLiteral("定位帧失败"));
        return false;
    }

    cv::Mat frame;
    if (!m_capture.read(frame) || frame.empty()) {
        updateStatusUi(QStringLiteral("读取帧失败"));
        m_outImageData.reset();
        emit dataUpdated(0);
        return false;
    }

    m_currentFrame = frameIndex;

    const QImage image = MatToQImage(frame);
    if (image.isNull()) {
        updateStatusUi(QStringLiteral("转换图像失败"));
        m_outImageData.reset();
        emit dataUpdated(0);
        return false;
    }

    m_outImageData = std::make_shared<ImageData>(image);

    if (m_previewLabel) {
        m_previewLabel->setPixmap(QPixmap::fromImage(image).scaled(m_previewLabel->size(),
                                                                    Qt::KeepAspectRatio,
                                                                    Qt::SmoothTransformation));
    }

    updateStatusUi();
    emit dataUpdated(0);
    return true;
}

void VideoSourceInputModel::updateRangeUi()
{
    if (!m_startSpin || !m_endSpin || !m_stepSpin) {
        return;
    }

    const int maxFrame = std::max(0, m_totalFrames - 1);

    {
        QSignalBlocker blockStart(m_startSpin);
        m_startSpin->setRange(0, maxFrame);
        m_startSpin->setValue(std::clamp(m_startFrame, 0, maxFrame));
    }

    {
        QSignalBlocker blockEnd(m_endSpin);
        m_endSpin->setRange(0, maxFrame);
        m_endSpin->setValue(std::clamp(m_endFrame, 0, maxFrame));
    }

    {
        QSignalBlocker blockStep(m_stepSpin);
        m_stepSpin->setValue(std::max(1, m_step));
    }
}

void VideoSourceInputModel::updateStatusUi(const QString& message)
{
    if (!m_statusLabel) {
        return;
    }

    if (!message.isEmpty()) {
        m_statusLabel->setText(message);
        return;
    }

    m_statusLabel->setText(
        QStringLiteral("当前帧 %1 / %2，范围 %3-%4，步进 %5")
            .arg(m_currentFrame)
            .arg(std::max(0, m_totalFrames - 1))
            .arg(m_startFrame)
            .arg(m_endFrame)
            .arg(m_step));
}
