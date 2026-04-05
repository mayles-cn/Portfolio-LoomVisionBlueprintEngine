#include "StringVariableModel.h"

#include <QtCore/QJsonObject>
#include <QtCore/QSignalBlocker>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QWidget>

StringVariableModel::StringVariableModel()
    : m_output(std::make_shared<VariantData>(QString()))
{
}

unsigned int StringVariableModel::nPorts(const QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1U : (portType == QtNodes::PortType::Out ? 1U : 0U);
}

QtNodes::NodeDataType StringVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return VariantData().typeIn();
}

std::shared_ptr<QtNodes::NodeData> StringVariableModel::outData(QtNodes::PortIndex)
{
    return m_output;
}

void StringVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_input = std::dynamic_pointer_cast<VariantData>(nodeData);
    if (const auto lock = m_input.lock()) {
        m_output = std::make_shared<VariantData>(lock->variant().toString());
        if (m_lineEdit) {
            QSignalBlocker blocker(m_lineEdit);
            m_lineEdit->setText(lock->variant().toString());
            m_lineEdit->setEnabled(false);
        }
        emit dataUpdated(0);
        return;
    }

    if (m_lineEdit) {
        m_lineEdit->setEnabled(true);
        onTextChanged(m_lineEdit->text());
    }
}

QWidget* StringVariableModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QHBoxLayout(m_widget);
    layout->setContentsMargins(0, 0, 0, 0);

    m_lineEdit = new QLineEdit(m_widget);
    m_lineEdit->setPlaceholderText(QStringLiteral("输入字符串"));
    layout->addWidget(m_lineEdit);

    connect(m_lineEdit, &QLineEdit::textChanged, this, &StringVariableModel::onTextChanged);
    return m_widget;
}

QJsonObject StringVariableModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json["text"] = m_lineEdit ? m_lineEdit->text() : QString();
    return json;
}

void StringVariableModel::load(const QJsonObject& json)
{
    if (!embeddedWidget()) {
        return;
    }

    m_lineEdit->setText(json.value("text").toString());
    onTextChanged(m_lineEdit->text());
}

void StringVariableModel::onTextChanged(const QString& text)
{
    if (!m_input.expired()) {
        return;
    }
    m_output = std::make_shared<VariantData>(text);
    emit dataUpdated(0);
}
