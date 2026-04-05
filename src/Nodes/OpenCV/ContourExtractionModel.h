#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ContoursData.h"
#include "Nodes/Data/ImageData.h"

class QCheckBox;
class QComboBox;
class QLabel;

class ContourExtractionModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    ContourExtractionModel() = default;
    ~ContourExtractionModel() override = default;

    QString caption() const override { return QStringLiteral("轮廓提取"); }
    QString name() const override { return QStringLiteral("轮廓提取"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

private:
    void process();

private:
    std::weak_ptr<ImageData> m_inImageData;
    std::shared_ptr<ContoursData> m_outContoursData;

    QWidget* m_widget = nullptr;
    QComboBox* m_modeCombo = nullptr;
    QComboBox* m_methodCombo = nullptr;
    QCheckBox* m_binarizeCheck = nullptr;
    QLabel* m_statusLabel = nullptr;
};
