#pragma once

#include <memory>

#include <QtCore/QObject>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/VariantData.h"

class QLabel;
class QSpinBox;
class QWidget;

class ColorVariableModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    ColorVariableModel();
    ~ColorVariableModel() override = default;

    QString caption() const override { return QStringLiteral("颜色变量"); }
    QString name() const override { return QStringLiteral("颜色变量"); }
    bool resizable() const override { return true; }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;

    QWidget* embeddedWidget() override;

    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private:
    void updateOutputFromUi();
    void applyColorToUi(const QColor& color);

private:
    QWidget* m_widget = nullptr;
    QSpinBox* m_rSpin = nullptr;
    QSpinBox* m_gSpin = nullptr;
    QSpinBox* m_bSpin = nullptr;
    QLabel* m_preview = nullptr;

    std::weak_ptr<VariantData> m_input;
    std::shared_ptr<VariantData> m_output;
};
