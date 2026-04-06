#include "MeanStdDevModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QLabel>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

MeanStdDevModel::MeanStdDevModel() {
    connect(&m_watcher, &QFutureWatcher<StatResult>::finished, this, &MeanStdDevModel::processFinished);
}

unsigned MeanStdDevModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 2;
}

QtNodes::NodeDataType MeanStdDevModel::dataType(QtNodes::PortType portType,
                                                  QtNodes::PortIndex portIndex) const {
    if (portType == QtNodes::PortType::In) return ImageData().type();
    return VariantData().type();
}

void MeanStdDevModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) {
        m_outMean.reset(); m_outStdDev.reset();
        emit dataUpdated(0); emit dataUpdated(1);
        return;
    }
    if (m_watcher.isRunning()) return;
    m_watcher.setFuture(QtConcurrent::run(processImage, img->image()));
}

std::shared_ptr<QtNodes::NodeData> MeanStdDevModel::outData(QtNodes::PortIndex port) {
    if (port == 0) return m_outMean;
    return m_outStdDev;
}

QWidget* MeanStdDevModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(2);
        m_meanLabel = new QLabel(QStringLiteral("均值: --"));
        m_stddevLabel = new QLabel(QStringLiteral("标准差: --"));
        m_meanLabel->setMinimumWidth(140);
        layout->addWidget(m_meanLabel);
        layout->addWidget(m_stddevLabel);
    }
    return m_widget;
}

void MeanStdDevModel::processFinished() {
    auto result = m_watcher.result();
    m_outMean = std::make_shared<VariantData>(QVariant(result.mean));
    m_outStdDev = std::make_shared<VariantData>(QVariant(result.stddev));

    if (m_meanLabel) m_meanLabel->setText(QStringLiteral("均值: %1").arg(result.mean, 0, 'f', 2));
    if (m_stddevLabel) m_stddevLabel->setText(QStringLiteral("标准差: %1").arg(result.stddev, 0, 'f', 2));

    emit dataUpdated(0);
    emit dataUpdated(1);
}

MeanStdDevModel::StatResult MeanStdDevModel::processImage(const QImage& image) {
    StatResult result;
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    cv::Scalar mean, stddev;
    cv::meanStdDev(gray, mean, stddev);
    result.mean = mean[0];
    result.stddev = stddev[0];
    return result;
}
