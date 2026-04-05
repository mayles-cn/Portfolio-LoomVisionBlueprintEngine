#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"

class QLabel;
class QSpinBox;
class QCheckBox;

class ColorThresholdSegmentationModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    ColorThresholdSegmentationModel();
    ~ColorThresholdSegmentationModel() override = default;

    QString caption() const override { return QStringLiteral("颜色阈值分割"); }
    QString name() const override { return QStringLiteral("颜色阈值分割"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;
    bool resizable() const override { return true; }

private:
    void process();

private:
    std::weak_ptr<ImageData> m_inImageData;
    std::shared_ptr<ImageData> m_outMaskData;
    std::shared_ptr<ImageData> m_outMaskedImageData;

    QWidget* m_widget = nullptr;
    QSpinBox* m_hMin = nullptr;
    QSpinBox* m_hMax = nullptr;
    QSpinBox* m_sMin = nullptr;
    QSpinBox* m_sMax = nullptr;
    QSpinBox* m_vMin = nullptr;
    QSpinBox* m_vMax = nullptr;
    QCheckBox* m_invertCheck = nullptr;
    QLabel* m_statusLabel = nullptr;
};
