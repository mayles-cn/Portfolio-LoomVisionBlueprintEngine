#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include "Nodes/Data/VariantData.h"

#include <QtCore/QObject>

#include <iostream>

class DecimalData;

using QtNodes::NodeData;
using QtNodes::NodeDataType;
using QtNodes::NodeDelegateModel;
using QtNodes::PortIndex;
using QtNodes::PortType;

class QLineEdit;
class QComboBox;

/// The model dictates the number of inputs and outputs for the Node.
/// In this example it has no logic.
class NumberSourceDataModel : public NodeDelegateModel
{
    Q_OBJECT

public:
    NumberSourceDataModel();

    virtual ~NumberSourceDataModel() {}

public:
    QString caption() const override { return QStringLiteral("数值输入"); }

    QString name() const override { return QStringLiteral("数值输入"); }

public:
    QJsonObject save() const override;

    void load(QJsonObject const &p) override;

public:
    unsigned int nPorts(PortType portType) const override;

    NodeDataType dataType(PortType portType, PortIndex portIndex) const override;

    std::shared_ptr<NodeData> outData(PortIndex port) override;

    void setInData(std::shared_ptr<NodeData>, PortIndex) override {}

    QWidget *embeddedWidget() override;

public:

private Q_SLOTS:

    void onTextEdited(QString const &string);
    void onTypeChanged(int index);

private:
    enum class NumberKind {
        Int = 0,
        Float = 1,
        Double = 2
    };

    QVariant parseByKind(QString const& str, bool& ok) const;

    std::shared_ptr<VariantData> m_number;
    NumberKind m_kind = NumberKind::Double;

    QComboBox* _typeCombo;
    QLineEdit *_lineEdit;
};
