#include "ColorCVModel.h"
#include <QComboBox>

#include "Nodes/Data/ImageData.h"
#include "Nodes/Conversor/MatQt.h"

ColorCVModel::ColorCVModel() {
}

ColorCVModel::~ColorCVModel() {
    delete m_comboBox;
    m_comboBox = nullptr;
}

QString ColorCVModel::caption() const {
    return QStringLiteral("颜色空间转换");
}

QString ColorCVModel::name() const {
    return QStringLiteral("颜色空间转换");
}

unsigned ColorCVModel::nPorts(QtNodes::PortType portType) const {
    unsigned result = 1;

    switch (portType) {
        case QtNodes::PortType::In:
            result = 1;
            break;

        case QtNodes::PortType::Out:
            result = 1;
            break;

        default:
            break;
    }
    return result;
}

QtNodes::NodeDataType ColorCVModel::dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const {
    return ImageData().type();
}

void ColorCVModel::setInData(std::shared_ptr<QtNodes::NodeData> const nodeData, const QtNodes::PortIndex portIndex) {
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto lockData = m_inImageData.lock();
    if (!lockData || !m_comboBox) {
        m_outImageData.reset();
        Q_EMIT dataUpdated(0);
        return;
    }

    const auto image = lockData->image();
    m_outImageData = std::make_shared<ImageData>(processImage(image, m_comboBox->currentData().toInt()));
    Q_EMIT dataUpdated(0);
}

std::shared_ptr<QtNodes::NodeData> ColorCVModel::outData(const QtNodes::PortIndex port) {
    return m_outImageData;
}

QWidget* ColorCVModel::embeddedWidget() {
    if (!m_comboBox) {
        m_comboBox = new QComboBox();
        m_comboBox->addItem("BGR to GRAY", cv::COLOR_BGR2GRAY);
        m_comboBox->addItem("GRAY to BGR", cv::COLOR_GRAY2BGR);
        m_comboBox->addItem("BGR to HSV", cv::COLOR_BGR2HSV);
        m_comboBox->addItem("HSV to BGR", cv::COLOR_HSV2BGR);
        m_comboBox->addItem("BGR to RGB", cv::COLOR_BGR2RGB);
        m_comboBox->addItem("RGB to BGR", cv::COLOR_RGB2BGR);
        m_comboBox->setMaximumSize(m_comboBox->sizeHint());

        connect(m_comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                [this](int) {
                    const auto lockData = m_inImageData.lock();
                    if (!lockData || !m_comboBox) {
                        m_outImageData.reset();
                        Q_EMIT dataUpdated(0);
                        return;
                    }
                    m_outImageData = std::make_shared<ImageData>(
                        processImage(lockData->image(), m_comboBox->currentData().toInt()));
                    Q_EMIT dataUpdated(0);
                });
    }
    return m_comboBox;
}

QImage ColorCVModel::processImage(QImage image, const int code) {
    if (image.isNull()) {
        return QImage();
    }
    cv::Mat mat = QImageToMat(image);
    if (mat.empty()) {
        return QImage();
    }

    if ((code == cv::COLOR_HSV2BGR) && mat.channels() == 1) {
        cv::cvtColor(mat, mat, cv::COLOR_GRAY2BGR);
    }
    if ((code == cv::COLOR_GRAY2BGR) && mat.channels() != 1) {
        cv::cvtColor(mat, mat, cv::COLOR_BGR2GRAY);
    }

    cv::Mat out;
    try {
        cv::cvtColor(mat, out, code);
    } catch (...) {
        return QImage();
    }

    return MatToQImage(out);
}
