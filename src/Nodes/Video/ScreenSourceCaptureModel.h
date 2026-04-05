#pragma once

#include <memory>

#include <QtCore/QObject>
#include <QtCore/QTimer>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"

class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QWidget;

class ScreenSourceCaptureModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    ScreenSourceCaptureModel();
    ~ScreenSourceCaptureModel() override;

    QString caption() const override { return QStringLiteral("屏幕源捕获"); }
    QString name() const override { return QStringLiteral("屏幕源捕获"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData>, QtNodes::PortIndex) override {}

    QWidget* embeddedWidget() override;
    bool resizable() const override { return true; }

    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private slots:
    void captureSingleFrame();
    void toggleCapture();
    void onFrameRateChanged(int value);

private:
    bool captureFrameToOutput();
    void updatePreview(const QImage& image);
    QRect buildCaptureRect(const QSize& fullSize) const;

private:
    QWidget* m_widget = nullptr;
    QLabel* m_previewLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QPushButton* m_captureButton = nullptr;
    QPushButton* m_startStopButton = nullptr;
    QSpinBox* m_fpsSpin = nullptr;
    QSpinBox* m_xSpin = nullptr;
    QSpinBox* m_ySpin = nullptr;
    QSpinBox* m_widthSpin = nullptr;
    QSpinBox* m_heightSpin = nullptr;
    QTimer m_timer;

    std::shared_ptr<ImageData> m_outImageData;
};
