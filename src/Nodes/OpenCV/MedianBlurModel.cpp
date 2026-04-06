#include "MedianBlurModel.h"

#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include <opencv2/opencv.hpp>

#include "Nodes/Conversor/MatQt.h"

MedianBlurModel::MedianBlurModel() = default;

unsigned MedianBlurModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType MedianBlurModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

void MedianBlurModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> MedianBlurModel::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* MedianBlurModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("核大小"), m_widget), 0, 0);
    m_ksizeSpin = new QSpinBox(m_widget);
    m_ksizeSpin->setRange(3, 31);
    m_ksizeSpin->setSingleStep(2);
    m_ksizeSpin->setValue(3);
    layout->addWidget(m_ksizeSpin, 0, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 1, 0, 1, 2);

    connect(m_ksizeSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        if (value % 2 == 0) {
            m_ksizeSpin->setValue(value + 1);
            return;
        }
        process();
    });

    return m_widget;
}

void MedianBlurModel::process()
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

    const int ksize = m_ksizeSpin ? m_ksizeSpin->value() : 3;

    cv::Mat dst;
    try {
        cv::medianBlur(src, dst, ksize);
    } catch (cv::Exception& e) {
        qDebug() << e.what();
        m_outImageData.reset();
        emit dataUpdated(0);
        return;
    }

    m_outImageData = std::make_shared<ImageData>(MatToQImage(dst));

    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("核大小=%1").arg(ksize));
    }

    emit dataUpdated(0);
}
