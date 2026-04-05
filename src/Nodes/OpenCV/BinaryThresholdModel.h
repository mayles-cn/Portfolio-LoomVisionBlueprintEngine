#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"

class QCheckBox;
class QComboBox;
class QLabel;
class QSpinBox;

class BinaryThresholdModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    BinaryThresholdModel();
    ~BinaryThresholdModel() override = default;

    QString caption() const override { return QStringLiteral("二值化图像"); }
    QString name() const override { return QStringLiteral("二值化图像"); }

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
    QSpinBox* m_thresholdSpin = nullptr;
    QSpinBox* m_maxValueSpin = nullptr;
    QComboBox* m_typeCombo = nullptr;
    QCheckBox* m_otsuCheck = nullptr;
    QLabel* m_infoLabel = nullptr;
};
