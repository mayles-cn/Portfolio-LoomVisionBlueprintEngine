#include "KeypointDescriptorModel.h"

#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include <opencv2/features2d.hpp>

#include "Nodes/Conversor/MatQt.h"

unsigned KeypointDescriptorModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 2 : 0);
}

QtNodes::NodeDataType KeypointDescriptorModel::dataType(QtNodes::PortType portType,
                                                        QtNodes::PortIndex portIndex) const
{
    if (portType == QtNodes::PortType::In) {
        return ImageData().type();
    }
    return portIndex == 0 ? PointsData().type() : FeatureVectorData().type();
}

void KeypointDescriptorModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                        QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> KeypointDescriptorModel::outData(QtNodes::PortIndex port)
{
    if (port == 0) {
        return m_outPointsData;
    }
    return m_outFeatureVectorData;
}

QWidget* KeypointDescriptorModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("最大特征数"), m_widget), 0, 0);
    m_maxFeatures = new QSpinBox(m_widget);
    m_maxFeatures->setRange(10, 5000);
    m_maxFeatures->setValue(500);
    layout->addWidget(m_maxFeatures, 0, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 1, 0, 1, 2);

    connect(m_maxFeatures, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int) { process(); });

    return m_widget;
}

void KeypointDescriptorModel::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outPointsData.reset();
        m_outFeatureVectorData.reset();
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outPointsData.reset();
        m_outFeatureVectorData.reset();
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }

    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src;
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }

    const int features = m_maxFeatures ? m_maxFeatures->value() : 500;
    auto orb = cv::ORB::create(features);

    std::vector<cv::KeyPoint> keypoints;
    cv::Mat descriptors;
    orb->detectAndCompute(gray, cv::noArray(), keypoints, descriptors);

    QList<QPoint> points;
    points.reserve(static_cast<qsizetype>(keypoints.size()));
    for (const auto& kp : keypoints) {
        points.append(QPoint(static_cast<int>(kp.pt.x), static_cast<int>(kp.pt.y)));
    }
    m_outPointsData = std::make_shared<PointsData>(points);

    QVector<float> featuresVector;
    if (!descriptors.empty()) {
        featuresVector.reserve(descriptors.rows * descriptors.cols);
        for (int r = 0; r < descriptors.rows; ++r) {
            for (int c = 0; c < descriptors.cols; ++c) {
                featuresVector.append(static_cast<float>(descriptors.at<uchar>(r, c)));
            }
        }
    }
    m_outFeatureVectorData = std::make_shared<FeatureVectorData>(featuresVector);

    if (m_statusLabel) {
        m_statusLabel->setText(
            QStringLiteral("关键点: %1, 描述子维度: %2x%3")
                .arg(keypoints.size())
                .arg(descriptors.rows)
                .arg(descriptors.cols));
    }

    emit dataUpdated(0);
    emit dataUpdated(1);
}
