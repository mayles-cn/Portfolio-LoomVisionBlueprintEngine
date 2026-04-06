#include "DistanceTransformModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

DistanceTransformModel::DistanceTransformModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &DistanceTransformModel::processFinished);
}

unsigned DistanceTransformModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 1;
}

QtNodes::NodeDataType DistanceTransformModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void DistanceTransformModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) { m_outImage.reset(); emit dataUpdated(0); return; }
    m_pending = img->image();
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> DistanceTransformModel::outData(QtNodes::PortIndex) {
    return m_outImage;
}

QWidget* DistanceTransformModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);
        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_distTypeCombo = new QComboBox();
        m_distTypeCombo->addItems({"DIST_L1", "DIST_L2", "DIST_C"});
        m_distTypeCombo->setCurrentIndex(m_distType);
        form->addRow(QStringLiteral("距离类型"), m_distTypeCombo);

        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        layout->addWidget(m_statusLabel);

        connect(m_distTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
            m_distType = idx;
            requestProcess();
        });
    }
    return m_widget;
}

void DistanceTransformModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending.isNull()) return;
    QImage img = m_pending; m_pending = QImage();
    m_watcher.setFuture(QtConcurrent::run(processImage, img, m_distType));
}

void DistanceTransformModel::processFinished() {
    m_outImage = std::make_shared<ImageData>(m_watcher.result());
    if (m_statusLabel) m_statusLabel->setText(QStringLiteral("完成"));
    emit dataUpdated(0);
    if (!m_pending.isNull()) requestProcess();
}

QImage DistanceTransformModel::processImage(const QImage& image, int distTypeIdx) {
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    // Ensure binary image
    cv::Mat binary;
    cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);

    static const int distTypes[] = { cv::DIST_L1, cv::DIST_L2, cv::DIST_C };
    int distType = distTypes[std::clamp(distTypeIdx, 0, 2)];

    cv::Mat dist;
    cv::distanceTransform(binary, dist, distType, distType == cv::DIST_L1 ? 3 : 5);

    // Normalize to 0-255 for visualization
    cv::Mat normalized;
    cv::normalize(dist, normalized, 0, 255, cv::NORM_MINMAX);
    normalized.convertTo(normalized, CV_8U);

    return MatToQImage(normalized);
}
