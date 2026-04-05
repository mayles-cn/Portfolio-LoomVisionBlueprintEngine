#include "BinaryThresholdModel.h"

#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include "Nodes/Conversor/MatQt.h"

BinaryThresholdModel::BinaryThresholdModel() = default;

unsigned BinaryThresholdModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType BinaryThresholdModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

void BinaryThresholdModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> BinaryThresholdModel::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* BinaryThresholdModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("阈值"), m_widget), 0, 0);
    m_thresholdSpin = new QSpinBox(m_widget);
    m_thresholdSpin->setRange(0, 255);
    m_thresholdSpin->setValue(127);
    layout->addWidget(m_thresholdSpin, 0, 1);

    layout->addWidget(new QLabel(QStringLiteral("最大值"), m_widget), 1, 0);
    m_maxValueSpin = new QSpinBox(m_widget);
    m_maxValueSpin->setRange(1, 255);
    m_maxValueSpin->setValue(255);
    layout->addWidget(m_maxValueSpin, 1, 1);

    layout->addWidget(new QLabel(QStringLiteral("类型"), m_widget), 2, 0);
    m_typeCombo = new QComboBox(m_widget);
    m_typeCombo->addItem(QStringLiteral("Binary"), cv::THRESH_BINARY);
    m_typeCombo->addItem(QStringLiteral("Binary Inv"), cv::THRESH_BINARY_INV);
    layout->addWidget(m_typeCombo, 2, 1);

    m_otsuCheck = new QCheckBox(QStringLiteral("Otsu 自动阈值"), m_widget);
    layout->addWidget(m_otsuCheck, 3, 0, 1, 2);

    m_infoLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_infoLabel->setWordWrap(true);
    layout->addWidget(m_infoLabel, 4, 0, 1, 2);

    connect(m_thresholdSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int) { process(); });
    connect(m_maxValueSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int) { process(); });
    connect(m_typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { process(); });
    connect(m_otsuCheck, &QCheckBox::toggled, this, [this](bool) { process(); });

    return m_widget;
}

void BinaryThresholdModel::process()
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
        emit dataUpdated(0);
        return;
    }

    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src;
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }

    int mode = m_typeCombo ? m_typeCombo->currentData().toInt() : cv::THRESH_BINARY;
    if (m_otsuCheck && m_otsuCheck->isChecked()) {
        mode |= cv::THRESH_OTSU;
    }

    double thresholdValue = m_thresholdSpin ? m_thresholdSpin->value() : 127;
    double maxValue = m_maxValueSpin ? m_maxValueSpin->value() : 255;

    cv::Mat binary;
    const double usedThreshold = cv::threshold(gray, binary, thresholdValue, maxValue, mode);

    m_outImageData = std::make_shared<ImageData>(MatToQImage(binary));

    if (m_infoLabel) {
        m_infoLabel->setText(
            QStringLiteral("输出二值图像，阈值=%1，白像素=%2")
                .arg(usedThreshold, 0, 'f', 2)
                .arg(cv::countNonZero(binary)));
    }

    emit dataUpdated(0);
}
