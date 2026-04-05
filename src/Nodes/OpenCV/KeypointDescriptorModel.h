#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/FeatureVectorData.h"
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/PointsData.h"

class QLabel;
class QSpinBox;

class KeypointDescriptorModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    KeypointDescriptorModel() = default;
    ~KeypointDescriptorModel() override = default;

    QString caption() const override { return QStringLiteral("关键点描述子"); }
    QString name() const override { return QStringLiteral("关键点描述子"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

private:
    void process();

private:
    std::weak_ptr<ImageData> m_inImageData;
    std::shared_ptr<PointsData> m_outPointsData;
    std::shared_ptr<FeatureVectorData> m_outFeatureVectorData;

    QWidget* m_widget = nullptr;
    QSpinBox* m_maxFeatures = nullptr;
    QLabel* m_statusLabel = nullptr;
};
