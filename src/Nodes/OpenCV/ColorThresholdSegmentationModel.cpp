#include "ColorThresholdSegmentationModel.h"

#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include "Nodes/Conversor/MatQt.h"

ColorThresholdSegmentationModel::ColorThresholdSegmentationModel() = default;

unsigned ColorThresholdSegmentationModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 2 : 0);
}

QtNodes::NodeDataType ColorThresholdSegmentationModel::dataType(QtNodes::PortType,
                                                                QtNodes::PortIndex) const
{
    return ImageData().type();
}

void ColorThresholdSegmentationModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                                QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> ColorThresholdSegmentationModel::outData(QtNodes::PortIndex port)
{
    return port == 0 ? m_outMaskData : m_outMaskedImageData;
}

QWidget* ColorThresholdSegmentationModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("H 最小"), m_widget), 0, 0);
    m_hMin = new QSpinBox(m_widget);
    m_hMin->setRange(0, 179);
    m_hMin->setValue(0);
    layout->addWidget(m_hMin, 0, 1);

    layout->addWidget(new QLabel(QStringLiteral("H 最大"), m_widget), 0, 2);
    m_hMax = new QSpinBox(m_widget);
    m_hMax->setRange(0, 179);
    m_hMax->setValue(179);
    layout->addWidget(m_hMax, 0, 3);

    layout->addWidget(new QLabel(QStringLiteral("S 最小"), m_widget), 1, 0);
    m_sMin = new QSpinBox(m_widget);
    m_sMin->setRange(0, 255);
    m_sMin->setValue(0);
    layout->addWidget(m_sMin, 1, 1);

    layout->addWidget(new QLabel(QStringLiteral("S 最大"), m_widget), 1, 2);
    m_sMax = new QSpinBox(m_widget);
    m_sMax->setRange(0, 255);
    m_sMax->setValue(255);
    layout->addWidget(m_sMax, 1, 3);

    layout->addWidget(new QLabel(QStringLiteral("V 最小"), m_widget), 2, 0);
    m_vMin = new QSpinBox(m_widget);
    m_vMin->setRange(0, 255);
    m_vMin->setValue(0);
    layout->addWidget(m_vMin, 2, 1);

    layout->addWidget(new QLabel(QStringLiteral("V 最大"), m_widget), 2, 2);
    m_vMax = new QSpinBox(m_widget);
    m_vMax->setRange(0, 255);
    m_vMax->setValue(255);
    layout->addWidget(m_vMax, 2, 3);

    m_invertCheck = new QCheckBox(QStringLiteral("掩码反转"), m_widget);
    layout->addWidget(m_invertCheck, 3, 0, 1, 4);

    m_statusLabel = new QLabel(QStringLiteral("定义 HSV 阈值以生成掩码"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 4, 0, 1, 4);

    auto onChanged = [this](int) { process(); };
    connect(m_hMin, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_hMax, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_sMin, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_sMax, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_vMin, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_vMax, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_invertCheck, &QCheckBox::toggled, this, [this](bool) { process(); });

    return m_widget;
}

void ColorThresholdSegmentationModel::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outMaskData.reset();
        m_outMaskedImageData.reset();
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outMaskData.reset();
        m_outMaskedImageData.reset();
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }

    if (src.channels() == 1) {
        cv::cvtColor(src, src, cv::COLOR_GRAY2BGR);
    }

    cv::Mat hsv;
    cv::cvtColor(src, hsv, cv::COLOR_BGR2HSV);

    const cv::Scalar lower(m_hMin ? m_hMin->value() : 0,
                           m_sMin ? m_sMin->value() : 0,
                           m_vMin ? m_vMin->value() : 0);
    const cv::Scalar upper(m_hMax ? m_hMax->value() : 179,
                           m_sMax ? m_sMax->value() : 255,
                           m_vMax ? m_vMax->value() : 255);

    cv::Mat mask;
    cv::inRange(hsv, lower, upper, mask);

    if (m_invertCheck && m_invertCheck->isChecked()) {
        cv::bitwise_not(mask, mask);
    }

    cv::Mat masked;
    cv::bitwise_and(src, src, masked, mask);

    m_outMaskData = std::make_shared<ImageData>(MatToQImage(mask));
    m_outMaskedImageData = std::make_shared<ImageData>(MatToQImage(masked));

    if (m_statusLabel) {
        const int nonZero = cv::countNonZero(mask);
        const int total = mask.rows * mask.cols;
        const double ratio = total > 0 ? static_cast<double>(nonZero) * 100.0 / static_cast<double>(total) : 0.0;
        m_statusLabel->setText(
            QStringLiteral("掩码像素: %1/%2 (%3%)")
                .arg(nonZero)
                .arg(total)
                .arg(ratio, 0, 'f', 2));
    }

    emit dataUpdated(0);
    emit dataUpdated(1);
}
