#pragma once

#include <memory>

#include <QtCore/QObject>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/VariantData.h"

class QComboBox;
class QLineEdit;
class QWidget;

class ScalarVariableModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    ScalarVariableModel();
    ~ScalarVariableModel() override = default;

    QString caption() const override { return QStringLiteral("标量变量"); }
    QString name() const override { return QStringLiteral("标量变量"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;

    QWidget* embeddedWidget() override;

    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private slots:
    void onTextChanged(const QString& text);
    void onTypeChanged(int index);

private:
    void updateOutputFromUi();

private:
    enum class ScalarKind {
        Int = 0,
        Float = 1,
        Double = 2
    };

    QWidget* m_widget = nullptr;
    QComboBox* m_typeCombo = nullptr;
    QLineEdit* m_lineEdit = nullptr;

    ScalarKind m_kind = ScalarKind::Double;
    std::weak_ptr<VariantData> m_input;
    std::shared_ptr<VariantData> m_output;
};
