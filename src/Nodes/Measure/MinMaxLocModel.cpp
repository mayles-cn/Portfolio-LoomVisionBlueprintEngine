#include "MinMaxLocModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QLabel>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

MinMaxLocModel::MinMaxLocModel() {
    connect(&m_watcher, &QFutureWatcher<LocResult>::finished, this, &MinMaxLocModel::processFinished);
}

unsigned MinMaxLocModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 4;
}

QtNodes::NodeDataType MinMaxLocModel::dataType(QtNodes::PortType portType,
                                                 QtNodes::PortIndex portIndex) const {
    if (portType == QtNodes::PortType::In) return ImageData().type();
    return VariantData().type(); // minVal, maxVal, minLoc (as string), maxLoc (as string)
}

void MinMaxLocModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) {
        m_outMinVal.reset(); m_outMaxVal.reset(); m_outMinLoc.reset(); m_outMaxLoc.reset();
        for (int i = 0; i < 4; ++i) emit dataUpdated(i);
        return;
    }
    if (m_watcher.isRunning()) return;
    m_watcher.setFuture(QtConcurrent::run(processImage, img->image()));
}

std::shared_ptr<QtNodes::NodeData> MinMaxLocModel::outData(QtNodes::PortIndex port) {
    switch (port) {
        case 0: return m_outMinVal;
        case 1: return m_outMaxVal;
        case 2: return m_outMinLoc;
        case 3: return m_outMaxLoc;
        default: return nullptr;
    }
}

QWidget* MinMaxLocModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        m_infoLabel = new QLabel(QStringLiteral("等待输入..."));
        m_infoLabel->setWordWrap(true);
        m_infoLabel->setMinimumWidth(150);
        layout->addWidget(m_infoLabel);
    }
    return m_widget;
}

void MinMaxLocModel::processFinished() {
    auto r = m_watcher.result();
    m_outMinVal = std::make_shared<VariantData>(QVariant(r.minVal));
    m_outMaxVal = std::make_shared<VariantData>(QVariant(r.maxVal));
    m_outMinLoc = std::make_shared<VariantData>(QVariant(QStringLiteral("(%1,%2)").arg(r.minLoc.x()).arg(r.minLoc.y())));
    m_outMaxLoc = std::make_shared<VariantData>(QVariant(QStringLiteral("(%1,%2)").arg(r.maxLoc.x()).arg(r.maxLoc.y())));

    if (m_infoLabel) {
        m_infoLabel->setText(QStringLiteral("Min: %1 @ (%2,%3)\nMax: %4 @ (%5,%6)")
                                 .arg(r.minVal, 0, 'f', 1).arg(r.minLoc.x()).arg(r.minLoc.y())
                                 .arg(r.maxVal, 0, 'f', 1).arg(r.maxLoc.x()).arg(r.maxLoc.y()));
    }
    for (int i = 0; i < 4; ++i) emit dataUpdated(i);
}

MinMaxLocModel::LocResult MinMaxLocModel::processImage(const QImage& image) {
    LocResult result;
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    double minVal, maxVal;
    cv::Point minLoc, maxLoc;
    cv::minMaxLoc(gray, &minVal, &maxVal, &minLoc, &maxLoc);

    result.minVal = minVal;
    result.maxVal = maxVal;
    result.minLoc = QPoint(minLoc.x, minLoc.y);
    result.maxLoc = QPoint(maxLoc.x, maxLoc.y);
    return result;
}
