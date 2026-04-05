#include "CaptureModel.h"

#include <algorithm>

#include <QCheckBox>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSpinBox>
#include <QWidget>

QString CaptureModel::caption() const {
    return QStringLiteral("帧采样");
}

QString CaptureModel::name() const {
    return QStringLiteral("帧采样");
}

unsigned CaptureModel::nPorts(QtNodes::PortType portType) const {
    switch (portType) {
        case QtNodes::PortType::In:
            return 1;
        case QtNodes::PortType::Out:
            return 1;
        default:
            return 0;
    }
}

QtNodes::NodeDataType CaptureModel::dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const {
    return ImageData().type();
}

void CaptureModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, const QtNodes::PortIndex portIndex) {
    switch (portIndex) {
        case 0:
            m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
            if (m_autoCheck && m_autoCheck->isChecked()) {
                ++m_frameCounter;
                if (m_frameCounter % std::max(1, m_step) == 0) {
                    captureClicked();
                }
            }
            break;
    }
}

std::shared_ptr<QtNodes::NodeData> CaptureModel::outData(const QtNodes::PortIndex port) {
    return m_outImageData;
}

QWidget* CaptureModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QHBoxLayout(m_widget);
        layout->setContentsMargins(0, 0, 0, 0);

        m_button = new QPushButton(QStringLiteral("采样"), m_widget);
        m_autoCheck = new QCheckBox(QStringLiteral("自动"), m_widget);
        m_stepSpin = new QSpinBox(m_widget);
        m_stepSpin->setRange(1, 999);
        m_stepSpin->setValue(m_step);

        layout->addWidget(m_button);
        layout->addWidget(m_autoCheck);
        layout->addWidget(m_stepSpin);

        connect(m_button, &QPushButton::clicked, this, &CaptureModel::captureClicked);
        connect(m_stepSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &CaptureModel::onStepChanged);
        connect(m_autoCheck, &QCheckBox::toggled, this, &CaptureModel::onAutoToggled);
    }
    return m_widget;
}

void CaptureModel::captureClicked() {
    if (const auto lock = m_inImageData.lock()) {
        m_outImageData = std::make_shared<ImageData>(lock->image());
    } else {
        m_outImageData.reset();
    }
    emit dataUpdated(0);
}

void CaptureModel::onStepChanged(const int value)
{
    m_step = std::max(1, value);
}

void CaptureModel::onAutoToggled(const bool checked)
{
    m_frameCounter = 0;
    if (m_button) {
        m_button->setEnabled(!checked);
    }
}
