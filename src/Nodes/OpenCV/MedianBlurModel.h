#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"

class QLabel;
class QSpinBox;

class MedianBlurModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    MedianBlurModel();
    ~MedianBlurModel() override = default;

    QString caption() const override { return QStringLiteral("中值滤波"); }
    QString name() const override { return QStringLiteral("中值滤波"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

private:
    void process();

private:
    std::weak_ptr<ImageData> m_inImageData;
    std::shared_ptr<ImageData> m_outImageData;

    QWidget* m_widget = nullptr;
    QSpinBox* m_ksizeSpin = nullptr;
    QLabel* m_statusLabel = nullptr;
};
