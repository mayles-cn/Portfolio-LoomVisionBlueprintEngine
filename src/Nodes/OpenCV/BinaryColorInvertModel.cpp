#include "BinaryColorInvertModel.h"

#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include "Nodes/Conversor/MatQt.h"

BinaryColorInvertModel::BinaryColorInvertModel() = default;

unsigned BinaryColorInvertModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType BinaryColorInvertModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

void BinaryColorInvertModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> BinaryColorInvertModel::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* BinaryColorInvertModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    m_otsuCheck = new QCheckBox(QStringLiteral("Otsu 自动二值化"), m_widget);
    m_otsuCheck->setChecked(true);
    layout->addWidget(m_otsuCheck, 0, 0, 1, 2);

    layout->addWidget(new QLabel(QStringLiteral("手动阈值"), m_widget), 1, 0);
    m_thresholdSpin = new QSpinBox(m_widget);
    m_thresholdSpin->setRange(0, 255);
    m_thresholdSpin->setValue(127);
    m_thresholdSpin->setEnabled(false);
    layout->addWidget(m_thresholdSpin, 1, 1);

    m_infoLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_infoLabel->setWordWrap(true);
    layout->addWidget(m_infoLabel, 2, 0, 1, 2);

    connect(m_otsuCheck, &QCheckBox::toggled, this, [this](bool checked) {
        if (m_thresholdSpin) {
            m_thresholdSpin->setEnabled(!checked);
        }
        process();
    });
    connect(m_thresholdSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int) { process(); });

    return m_widget;
}

void BinaryColorInvertModel::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outImageData.reset();
        if (m_infoLabel) {
            m_infoLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outImageData.reset();
        if (m_infoLabel) {
            m_infoLabel->setText(QStringLiteral("输入图像为空"));
        }
        emit dataUpdated(0);
        return;
    }

    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src;
    } else if (src.channels() == 4) {
        cv::cvtColor(src, gray, cv::COLOR_BGRA2GRAY);
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat binary;
    double usedThreshold = 0.0;
    if (m_otsuCheck && m_otsuCheck->isChecked()) {
        usedThreshold = cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    } else {
        const int threshold = m_thresholdSpin ? m_thresholdSpin->value() : 127;
        usedThreshold = cv::threshold(gray, binary, threshold, 255, cv::THRESH_BINARY);
    }

    cv::Mat inverted;
    cv::bitwise_not(binary, inverted);

    m_outImageData = std::make_shared<ImageData>(MatToQImage(inverted));

    if (m_infoLabel) {
        const int whiteCount = cv::countNonZero(inverted);
        const int total = inverted.rows * inverted.cols;
        const double ratio = total > 0 ? (static_cast<double>(whiteCount) * 100.0 / static_cast<double>(total)) : 0.0;
        m_infoLabel->setText(
            QStringLiteral("已反转二值图像，阈值=%1，白像素=%2/%3 (%4%)")
                .arg(usedThreshold, 0, 'f', 2)
                .arg(whiteCount)
                .arg(total)
                .arg(ratio, 0, 'f', 2));
    }

    emit dataUpdated(0);
}

