#pragma once

#include <memory>

#include <QtCore/QObject>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/VariantData.h"

class QLineEdit;
class QWidget;

class StringVariableModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    StringVariableModel();
    ~StringVariableModel() override = default;

    QString caption() const override { return QStringLiteral("字符串变量"); }
    QString name() const override { return QStringLiteral("字符串变量"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;

    QWidget* embeddedWidget() override;

    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private slots:
    void onTextChanged(const QString& text);

private:
    QWidget* m_widget = nullptr;
    QLineEdit* m_lineEdit = nullptr;

    std::weak_ptr<VariantData> m_input;
    std::shared_ptr<VariantData> m_output;
};
