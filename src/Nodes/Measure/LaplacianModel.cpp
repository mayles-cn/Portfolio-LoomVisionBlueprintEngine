#include "LaplacianModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

LaplacianModel::LaplacianModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &LaplacianModel::processFinished);
}

unsigned LaplacianModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 1;
}

QtNodes::NodeDataType LaplacianModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void LaplacianModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) { m_outImage.reset(); emit dataUpdated(0); return; }
    m_pending = img->image();
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> LaplacianModel::outData(QtNodes::PortIndex) {
    return m_outImage;
}

QWidget* LaplacianModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);
        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_ksizeSpin = new QSpinBox();
        m_ksizeSpin->setRange(1, 7);
        m_ksizeSpin->setSingleStep(2);
        m_ksizeSpin->setValue(m_ksize);
        form->addRow(QStringLiteral("核大小"), m_ksizeSpin);
        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        layout->addWidget(m_statusLabel);

        connect(m_ksizeSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_ksize = (v % 2 == 0) ? v + 1 : v;
            requestProcess();
        });
    }
    return m_widget;
}

void LaplacianModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending.isNull()) return;
    QImage img = m_pending; m_pending = QImage();
    m_watcher.setFuture(QtConcurrent::run(processImage, img, m_ksize));
}

void LaplacianModel::processFinished() {
    m_outImage = std::make_shared<ImageData>(m_watcher.result());
    if (m_statusLabel) m_statusLabel->setText(QStringLiteral("完成"));
    emit dataUpdated(0);
    if (!m_pending.isNull()) requestProcess();
}

QImage LaplacianModel::processImage(const QImage& image, int ksize) {
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    cv::Mat lap;
    cv::Laplacian(gray, lap, CV_16S, ksize);
    cv::Mat result;
    cv::convertScaleAbs(lap, result);
    return MatToQImage(result);
}
