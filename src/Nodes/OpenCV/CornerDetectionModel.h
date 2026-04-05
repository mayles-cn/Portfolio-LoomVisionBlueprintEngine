#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/PointsData.h"

class QCheckBox;
class QLabel;
class QSpinBox;
class QDoubleSpinBox;

class CornerDetectionModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    CornerDetectionModel() = default;
    ~CornerDetectionModel() override = default;

    QString caption() const override { return QStringLiteral("角点检测"); }
    QString name() const override { return QStringLiteral("角点检测"); }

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

    QWidget* m_widget = nullptr;
    QSpinBox* m_maxCorners = nullptr;
    QDoubleSpinBox* m_qualityLevel = nullptr;
    QDoubleSpinBox* m_minDistance = nullptr;
    QSpinBox* m_blockSize = nullptr;
    QCheckBox* m_useHarris = nullptr;
    QDoubleSpinBox* m_k = nullptr;
    QLabel* m_statusLabel = nullptr;
};
