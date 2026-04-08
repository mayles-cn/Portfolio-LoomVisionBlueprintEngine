#include "ScalarVariableModel.h"

#include <algorithm>

#include <QtCore/QJsonObject>
#include <QtCore/QSignalBlocker>
#include <QtGui/QDoubleValidator>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QWidget>

ScalarVariableModel::ScalarVariableModel()
    : m_output(std::make_shared<VariantData>(0.0))
{
}

unsigned int ScalarVariableModel::nPorts(const QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1U : (portType == QtNodes::PortType::Out ? 1U : 0U);
}

QtNodes::NodeDataType ScalarVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return VariantData().typeIn();
}

std::shared_ptr<QtNodes::NodeData> ScalarVariableModel::outData(QtNodes::PortIndex)
{
    return m_output;
}

void ScalarVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_input = std::dynamic_pointer_cast<VariantData>(nodeData);
    if (const auto lock = m_input.lock()) {
        m_output = std::make_shared<VariantData>(lock->variant());
        if (m_lineEdit) {
            QSignalBlocker blocker(m_lineEdit);
            m_lineEdit->setText(lock->toString());
            m_lineEdit->setEnabled(false);
        }
        if (m_typeCombo) {
            m_typeCombo->setEnabled(false);
        }
        emit dataUpdated(0);
        return;
    }

    if (m_lineEdit) {
        m_lineEdit->setEnabled(true);
    }
    if (m_typeCombo) {
        m_typeCombo->setEnabled(true);
    }
    updateOutputFromUi();
}

QWidget* ScalarVariableModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QHBoxLayout(m_widget);
    layout->setContentsMargins(0, 0, 0, 0);

    m_typeCombo = new QComboBox(m_widget);
    m_typeCombo->addItems({QStringLiteral("int"), QStringLiteral("float"), QStringLiteral("double")});

    m_lineEdit = new QLineEdit(m_widget);
    m_lineEdit->setValidator(new QDoubleValidator(m_lineEdit));
    m_lineEdit->setText(QStringLiteral("0"));

    layout->addWidget(m_typeCombo);
    layout->addWidget(m_lineEdit);

    connect(m_typeCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &ScalarVariableModel::onTypeChanged);
    connect(m_lineEdit, &QLineEdit::textChanged, this, &ScalarVariableModel::onTextChanged);

    updateOutputFromUi();
    return m_widget;
}

QJsonObject ScalarVariableModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json["kind"] = static_cast<int>(m_kind);
    json["text"] = m_lineEdit ? m_lineEdit->text() : m_output->toString();
    return json;
}

void ScalarVariableModel::load(const QJsonObject& json)
{
    m_kind = static_cast<ScalarKind>(std::clamp(json.value("kind").toInt(2), 0, 2));
    if (!embeddedWidget()) {
        return;
    }

    m_typeCombo->setCurrentIndex(static_cast<int>(m_kind));
    m_lineEdit->setText(json.value("text").toString(QStringLiteral("0")));
    updateOutputFromUi();
}

void ScalarVariableModel::onTextChanged(const QString&)
{
    if (!m_input.expired()) {
        return;
    }
    updateOutputFromUi();
}

void ScalarVariableModel::onTypeChanged(const int index)
{
    m_kind = static_cast<ScalarKind>(std::clamp(index, 0, 2));
    if (!m_input.expired()) {
        return;
    }
    updateOutputFromUi();
}

void ScalarVariableModel::updateOutputFromUi()
{
    if (!m_lineEdit) {
        return;
    }

    bool ok = false;
    QVariant value;
    const QString text = m_lineEdit->text();
    switch (m_kind) {
        case ScalarKind::Int:
            value = text.toInt(&ok);
            break;
        case ScalarKind::Float:
            value = text.toFloat(&ok);
            break;
        case ScalarKind::Double:
        default:
            value = text.toDouble(&ok);
            break;
    }

    if (!ok) {
        emit dataInvalidated(0);
        return;
    }

    m_output = std::make_shared<VariantData>(value);
    emit dataUpdated(0);
}
