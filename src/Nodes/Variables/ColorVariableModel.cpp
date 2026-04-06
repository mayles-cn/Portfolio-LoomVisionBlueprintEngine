#include "ColorVariableModel.h"

#include <QtCore/QJsonObject>
#include <QtCore/QSignalBlocker>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

ColorVariableModel::ColorVariableModel()
    : m_output(std::make_shared<VariantData>(QColor(255, 0, 0)))
{
}

unsigned int ColorVariableModel::nPorts(const QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1U : (portType == QtNodes::PortType::Out ? 1U : 0U);
}

QtNodes::NodeDataType ColorVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return VariantData(QColor()).typeIn();
}

std::shared_ptr<QtNodes::NodeData> ColorVariableModel::outData(QtNodes::PortIndex)
{
    return m_output;
}

void ColorVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_input = std::dynamic_pointer_cast<VariantData>(nodeData);
    if (const auto lock = m_input.lock()) {
        QColor color;
        if (lock->variant().canConvert<QColor>()) {
            color = lock->variant().value<QColor>();
        } else {
            const QColor parsed(lock->toString());
            color = parsed.isValid() ? parsed : QColor(255, 0, 0);
        }
        m_output = std::make_shared<VariantData>(color);
        if (m_widget) {
            applyColorToUi(color);
            m_rSpin->setEnabled(false);
            m_gSpin->setEnabled(false);
            m_bSpin->setEnabled(false);
        }
        emit dataUpdated(0);
        return;
    }

    if (m_widget) {
        m_rSpin->setEnabled(true);
        m_gSpin->setEnabled(true);
        m_bSpin->setEnabled(true);
    }
    updateOutputFromUi();
}

QWidget* ColorVariableModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setHorizontalSpacing(6);

    auto* rLabel = new QLabel(QStringLiteral("R"), m_widget);
    auto* gLabel = new QLabel(QStringLiteral("G"), m_widget);
    auto* bLabel = new QLabel(QStringLiteral("B"), m_widget);

    m_rSpin = new QSpinBox(m_widget);
    m_gSpin = new QSpinBox(m_widget);
    m_bSpin = new QSpinBox(m_widget);
    for (QSpinBox* spin : {m_rSpin, m_gSpin, m_bSpin}) {
        spin->setRange(0, 255);
    }
    m_rSpin->setValue(255);
    m_gSpin->setValue(0);
    m_bSpin->setValue(0);

    m_preview = new QLabel(m_widget);
    m_preview->setMinimumSize(32, 18);
    m_preview->setFrameShape(QFrame::Box);

    layout->addWidget(rLabel, 0, 0);
    layout->addWidget(m_rSpin, 0, 1);
    layout->addWidget(gLabel, 1, 0);
    layout->addWidget(m_gSpin, 1, 1);
    layout->addWidget(bLabel, 2, 0);
    layout->addWidget(m_bSpin, 2, 1);
    layout->addWidget(m_preview, 0, 2, 3, 1);

    connect(m_rSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int) { updateOutputFromUi(); });
    connect(m_gSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int) { updateOutputFromUi(); });
    connect(m_bSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int) { updateOutputFromUi(); });

    updateOutputFromUi();
    return m_widget;
}

QJsonObject ColorVariableModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json["r"] = m_rSpin ? m_rSpin->value() : 255;
    json["g"] = m_gSpin ? m_gSpin->value() : 0;
    json["b"] = m_bSpin ? m_bSpin->value() : 0;
    return json;
}

void ColorVariableModel::load(const QJsonObject& json)
{
    if (!embeddedWidget()) {
        return;
    }

    m_rSpin->setValue(json.value("r").toInt(255));
    m_gSpin->setValue(json.value("g").toInt(0));
    m_bSpin->setValue(json.value("b").toInt(0));
    updateOutputFromUi();
}

void ColorVariableModel::updateOutputFromUi()
{
    if (!m_rSpin || !m_gSpin || !m_bSpin) {
        return;
    }

    const QColor color(m_rSpin->value(), m_gSpin->value(), m_bSpin->value());
    m_output = std::make_shared<VariantData>(color);

    if (m_preview) {
        m_preview->setStyleSheet(
            QStringLiteral("background-color: rgb(%1,%2,%3);")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue()));
    }

    emit dataUpdated(0);
}

void ColorVariableModel::applyColorToUi(const QColor& color)
{
    if (!m_rSpin || !m_gSpin || !m_bSpin) {
        return;
    }

    QSignalBlocker br(m_rSpin);
    QSignalBlocker bg(m_gSpin);
    QSignalBlocker bb(m_bSpin);
    m_rSpin->setValue(color.red());
    m_gSpin->setValue(color.green());
    m_bSpin->setValue(color.blue());

    if (m_preview) {
        m_preview->setStyleSheet(
            QStringLiteral("background-color: rgb(%1,%2,%3);")
                .arg(color.red())
                .arg(color.green())
                .arg(color.blue()));
    }
}

