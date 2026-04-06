#include "AddWeightedModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

AddWeightedModel::AddWeightedModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &AddWeightedModel::processFinished);
}

unsigned AddWeightedModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 2 : 1;
}

QtNodes::NodeDataType AddWeightedModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void AddWeightedModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex == 0) {
        m_inImage1 = std::dynamic_pointer_cast<ImageData>(nodeData);
        const auto img = m_inImage1.lock();
        m_pending1 = (img && !img->isNull()) ? img->image() : QImage();
    } else if (portIndex == 1) {
        m_inImage2 = std::dynamic_pointer_cast<ImageData>(nodeData);
        const auto img = m_inImage2.lock();
        m_pending2 = (img && !img->isNull()) ? img->image() : QImage();
    }
    if (m_pending1.isNull() || m_pending2.isNull()) {
        m_outImage.reset(); emit dataUpdated(0); return;
    }
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> AddWeightedModel::outData(QtNodes::PortIndex) {
    return m_outImage;
}

QWidget* AddWeightedModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);
        auto* form = new QFormLayout();
        form->setSpacing(3);

        auto makeSpin = [](double val) {
            auto* s = new QDoubleSpinBox();
            s->setRange(-2.0, 2.0);
            s->setSingleStep(0.05);
            s->setDecimals(2);
            s->setValue(val);
            return s;
        };

        m_alphaSpin = makeSpin(m_alpha);
        m_betaSpin = makeSpin(m_beta);
        m_gammaSpin = makeSpin(m_gamma);
        form->addRow(QStringLiteral("alpha (图1权重)"), m_alphaSpin);
        form->addRow(QStringLiteral("beta  (图2权重)"), m_betaSpin);
        form->addRow(QStringLiteral("gamma (亮度偏移)"), m_gammaSpin);
        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待两张图像..."));
        m_statusLabel->setMinimumWidth(160);
        layout->addWidget(m_statusLabel);

        connect(m_alphaSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double v) { m_alpha = v; requestProcess(); });
        connect(m_betaSpin,  QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double v) { m_beta  = v; requestProcess(); });
        connect(m_gammaSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double v) { m_gamma = v; requestProcess(); });
    }
    return m_widget;
}

void AddWeightedModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending1.isNull() || m_pending2.isNull()) return;
    QImage i1 = m_pending1, i2 = m_pending2;
    m_watcher.setFuture(QtConcurrent::run(processImage, i1, i2, m_alpha, m_beta, m_gamma));
}

void AddWeightedModel::processFinished() {
    m_outImage = std::make_shared<ImageData>(m_watcher.result());
    if (m_statusLabel) m_statusLabel->setText(QStringLiteral("完成"));
    emit dataUpdated(0);
}

QImage AddWeightedModel::processImage(const QImage& img1, const QImage& img2,
                                       double alpha, double beta, double gamma) {
    cv::Mat src1 = QImageToMat(img1);
    cv::Mat src2 = QImageToMat(img2);

    // 统一尺寸和通道
    if (src1.size() != src2.size()) {
        cv::resize(src2, src2, src1.size());
    }
    if (src1.channels() != src2.channels()) {
        if (src1.channels() == 1) cv::cvtColor(src1, src1, cv::COLOR_GRAY2BGR);
        if (src2.channels() == 1) cv::cvtColor(src2, src2, cv::COLOR_GRAY2BGR);
    }

    cv::Mat result;
    cv::addWeighted(src1, alpha, src2, beta, gamma, result);
    return MatToQImage(result);
}
