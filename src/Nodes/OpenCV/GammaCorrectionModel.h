#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"

class QDoubleSpinBox;
class QLabel;

class GammaCorrectionModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    GammaCorrectionModel();
    ~GammaCorrectionModel() override = default;

    QString caption() const override { return QStringLiteral("伽马校正"); }
    QString name() const override { return QStringLiteral("伽马校正"); }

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
    QDoubleSpinBox* m_gammaSpin = nullptr;
    QLabel* m_statusLabel = nullptr;
};
