#include "ScharrModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

ScharrModel::ScharrModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &ScharrModel::processFinished);
}

unsigned ScharrModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 1;
}

QtNodes::NodeDataType ScharrModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void ScharrModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) { m_outImage.reset(); emit dataUpdated(0); return; }
    m_pending = img->image();
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> ScharrModel::outData(QtNodes::PortIndex) {
    return m_outImage;
}

QWidget* ScharrModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);
        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_dxSpin = new QSpinBox();
        m_dxSpin->setRange(0, 1);
        m_dxSpin->setValue(m_dx);
        form->addRow(QStringLiteral("dx (X阶数)"), m_dxSpin);

        m_dySpin = new QSpinBox();
        m_dySpin->setRange(0, 1);
        m_dySpin->setValue(m_dy);
        form->addRow(QStringLiteral("dy (Y阶数)"), m_dySpin);

        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        layout->addWidget(m_statusLabel);

        connect(m_dxSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) { m_dx = v; requestProcess(); });
        connect(m_dySpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) { m_dy = v; requestProcess(); });
    }
    return m_widget;
}

void ScharrModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending.isNull()) return;
    if (m_dx == 0 && m_dy == 0) return;
    QImage img = m_pending; m_pending = QImage();
    m_watcher.setFuture(QtConcurrent::run(processImage, img, m_dx, m_dy));
}

void ScharrModel::processFinished() {
    m_outImage = std::make_shared<ImageData>(m_watcher.result());
    if (m_statusLabel) m_statusLabel->setText(QStringLiteral("完成"));
    emit dataUpdated(0);
    if (!m_pending.isNull()) requestProcess();
}

QImage ScharrModel::processImage(const QImage& image, int dx, int dy) {
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    cv::Mat abs_scharr;
    if (dx > 0 && dy > 0) {
        cv::Mat sx, sy;
        cv::Scharr(gray, sx, CV_16S, 1, 0);
        cv::Scharr(gray, sy, CV_16S, 0, 1);
        cv::addWeighted(cv::abs(sx), 0.5, cv::abs(sy), 0.5, 0, abs_scharr, CV_16S);
    } else {
        cv::Mat grad;
        cv::Scharr(gray, grad, CV_16S, dx, dy);
        abs_scharr = cv::abs(grad);
    }
    cv::Mat result;
    cv::convertScaleAbs(abs_scharr, result);
    return MatToQImage(result);
}
