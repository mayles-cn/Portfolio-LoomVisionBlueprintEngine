#include "SobelModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

SobelModel::SobelModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &SobelModel::processFinished);
}

unsigned SobelModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 1;
}

QtNodes::NodeDataType SobelModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void SobelModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) { m_outImage.reset(); emit dataUpdated(0); return; }
    m_pending = img->image();
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> SobelModel::outData(QtNodes::PortIndex) {
    return m_outImage;
}

QWidget* SobelModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);
        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_dxSpin = new QSpinBox();
        m_dxSpin->setRange(0, 2);
        m_dxSpin->setValue(m_dx);
        form->addRow(QStringLiteral("dx (X阶数)"), m_dxSpin);

        m_dySpin = new QSpinBox();
        m_dySpin->setRange(0, 2);
        m_dySpin->setValue(m_dy);
        form->addRow(QStringLiteral("dy (Y阶数)"), m_dySpin);

        m_ksizeCombo = new QComboBox();
        m_ksizeCombo->addItems({"1", "3", "5", "7"});
        m_ksizeCombo->setCurrentIndex(1);
        form->addRow(QStringLiteral("核大小"), m_ksizeCombo);

        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        layout->addWidget(m_statusLabel);

        connect(m_dxSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) { m_dx = v; requestProcess(); });
        connect(m_dySpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) { m_dy = v; requestProcess(); });
        connect(m_ksizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
            static const int sizes[] = {1, 3, 5, 7};
            m_ksize = sizes[m_ksizeCombo->currentIndex()];
            requestProcess();
        });
    }
    return m_widget;
}

void SobelModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending.isNull()) return;
    if (m_dx == 0 && m_dy == 0) return;
    QImage img = m_pending; m_pending = QImage();
    m_watcher.setFuture(QtConcurrent::run(processImage, img, m_dx, m_dy, m_ksize));
}

void SobelModel::processFinished() {
    m_outImage = std::make_shared<ImageData>(m_watcher.result());
    if (m_statusLabel) m_statusLabel->setText(QStringLiteral("完成"));
    emit dataUpdated(0);
    if (!m_pending.isNull()) requestProcess();
}

QImage SobelModel::processImage(const QImage& image, int dx, int dy, int ksize) {
    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() != 1) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    else gray = src;

    cv::Mat sobelX, sobelY, abs_sobel;
    if (dx > 0 && dy > 0) {
        cv::Mat sx, sy;
        cv::Sobel(gray, sx, CV_16S, dx, 0, ksize);
        cv::Sobel(gray, sy, CV_16S, 0, dy, ksize);
        cv::addWeighted(cv::abs(sx), 0.5, cv::abs(sy), 0.5, 0, abs_sobel, CV_16S);
    } else {
        cv::Mat grad;
        cv::Sobel(gray, grad, CV_16S, dx, dy, ksize);
        abs_sobel = cv::abs(grad);
    }
    cv::Mat result;
    cv::convertScaleAbs(abs_sobel, result);
    return MatToQImage(result);
}
