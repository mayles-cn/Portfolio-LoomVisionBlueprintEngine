#include "GammaCorrectionModel.h"

#include <algorithm>
#include <cmath>

#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>

#include <opencv2/opencv.hpp>

#include "Nodes/Conversor/MatQt.h"

GammaCorrectionModel::GammaCorrectionModel() = default;

unsigned GammaCorrectionModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType GammaCorrectionModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

void GammaCorrectionModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> GammaCorrectionModel::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* GammaCorrectionModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("Gamma"), m_widget), 0, 0);
    m_gammaSpin = new QDoubleSpinBox(m_widget);
    m_gammaSpin->setRange(0.05, 10.0);
    m_gammaSpin->setSingleStep(0.05);
    m_gammaSpin->setDecimals(3);
    m_gammaSpin->setValue(1.0);
    layout->addWidget(m_gammaSpin, 0, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 1, 0, 1, 2);

    connect(m_gammaSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double) { process(); });

    return m_widget;
}

void GammaCorrectionModel::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outImageData.reset();
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outImageData.reset();
        emit dataUpdated(0);
        return;
    }

    const double gamma = m_gammaSpin ? m_gammaSpin->value() : 1.0;
    const double invGamma = 1.0 / std::max(0.00001, gamma);

    cv::Mat lut(1, 256, CV_8U);
    for (int i = 0; i < 256; ++i) {
        lut.at<uchar>(i) = static_cast<uchar>(std::clamp(std::pow(i / 255.0, invGamma) * 255.0, 0.0, 255.0));
    }

    cv::Mat corrected;
    cv::LUT(src, lut, corrected);

    m_outImageData = std::make_shared<ImageData>(MatToQImage(corrected));

    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("已应用伽马校正，gamma=%1").arg(gamma, 0, 'f', 3));
    }

    emit dataUpdated(0);
}
