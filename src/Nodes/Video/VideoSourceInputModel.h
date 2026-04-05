#pragma once

#include <memory>

#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <QtWidgets/QLabel>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include <opencv2/opencv.hpp>

#include "Nodes/Data/ImageData.h"

class QLineEdit;
class QPushButton;
class QSpinBox;

class VideoSourceInputModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    VideoSourceInputModel();
    ~VideoSourceInputModel() override;

    QString caption() const override { return QStringLiteral("视频源输入"); }
    QString name() const override { return QStringLiteral("视频源输入"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData>, QtNodes::PortIndex) override {}

    QWidget* embeddedWidget() override;
    bool resizable() const override { return true; }

    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private slots:
    void onOpenVideo();
    void onNextFrame();
    void onStartFrameChanged(int value);
    void onEndFrameChanged(int value);
    void onStepChanged(int value);

private:
    bool openVideo(const QString& path);
    bool seekAndReadFrame(int frameIndex);
    void updateRangeUi();
    void updateStatusUi(const QString& message = QString());

private:
    QWidget* m_widget = nullptr;
    QLabel* m_previewLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QLineEdit* m_pathEdit = nullptr;
    QPushButton* m_openButton = nullptr;
    QPushButton* m_nextButton = nullptr;
    QSpinBox* m_startSpin = nullptr;
    QSpinBox* m_endSpin = nullptr;
    QSpinBox* m_stepSpin = nullptr;

    QString m_path;
    cv::VideoCapture m_capture;
    int m_totalFrames = 0;
    int m_startFrame = 0;
    int m_endFrame = 0;
    int m_step = 1;
    int m_currentFrame = 0;

    std::shared_ptr<ImageData> m_outImageData;
};
