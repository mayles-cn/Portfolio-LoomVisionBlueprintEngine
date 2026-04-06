#include "HistogramModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QtConcurrent/QtConcurrent>

HistogramModel::HistogramModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &HistogramModel::processFinished);
}

unsigned HistogramModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 1;
}

QtNodes::NodeDataType HistogramModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void HistogramModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) { m_outHistogram.reset(); emit dataUpdated(0); return; }
    if (m_watcher.isRunning()) return;
    m_watcher.setFuture(QtConcurrent::run(processImage, img->image()));
}

std::shared_ptr<QtNodes::NodeData> HistogramModel::outData(QtNodes::PortIndex) {
    return m_outHistogram;
}

void HistogramModel::processFinished() {
    m_outHistogram = std::make_shared<ImageData>(m_watcher.result());
    emit dataUpdated(0);
}

QImage HistogramModel::processImage(const QImage& image) {
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    int histSize = 256;
    float range[] = {0, 256};
    const float* histRange = range;
    cv::Mat hist;
    cv::calcHist(&gray, 1, nullptr, cv::Mat(), hist, 1, &histSize, &histRange);

    // 绘制直方图
    int histW = 512, histH = 300;
    int binW = cvRound((double)histW / histSize);
    cv::Mat histImg(histH, histW, CV_8UC3, cv::Scalar(20, 20, 20));

    cv::normalize(hist, hist, 0, histH - 20, cv::NORM_MINMAX);

    for (int i = 1; i < histSize; ++i) {
        cv::line(histImg,
                 cv::Point(binW * (i - 1), histH - cvRound(hist.at<float>(i - 1))),
                 cv::Point(binW * i,       histH - cvRound(hist.at<float>(i))),
                 cv::Scalar(180, 200, 255), 1);
    }

    // 绘制坐标轴
    cv::line(histImg, cv::Point(0, histH - 1), cv::Point(histW, histH - 1), cv::Scalar(120, 120, 120), 1);
    cv::putText(histImg, "0", cv::Point(2, histH - 4), cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(160, 160, 160), 1);
    cv::putText(histImg, "255", cv::Point(histW - 28, histH - 4), cv::FONT_HERSHEY_SIMPLEX, 0.35, cv::Scalar(160, 160, 160), 1);

    return MatToQImage(histImg);
}
