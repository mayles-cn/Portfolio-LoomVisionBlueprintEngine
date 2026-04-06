#include "BitwiseModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

BitwiseModel::BitwiseModel() {
    connect(&m_watcher, &QFutureWatcher<QImage>::finished, this, &BitwiseModel::processFinished);
}

unsigned BitwiseModel::nPorts(QtNodes::PortType portType) const {
    // NOT 只需一张图；其他需要两张 — 但为简单起见始终提供 2 个输入端口
    return portType == QtNodes::PortType::In ? 2 : 1;
}

QtNodes::NodeDataType BitwiseModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const {
    return ImageData().type();
}

void BitwiseModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) {
    if (portIndex == 0) {
        m_inImage1 = std::dynamic_pointer_cast<ImageData>(nodeData);
        const auto img = m_inImage1.lock();
        m_pending1 = (img && !img->isNull()) ? img->image() : QImage();
    } else if (portIndex == 1) {
        m_inImage2 = std::dynamic_pointer_cast<ImageData>(nodeData);
        const auto img = m_inImage2.lock();
        m_pending2 = (img && !img->isNull()) ? img->image() : QImage();
    }

    // NOT 操作只需要第一张图
    bool needBoth = (m_op != 3);
    if (m_pending1.isNull() || (needBoth && m_pending2.isNull())) {
        m_outImage.reset(); emit dataUpdated(0); return;
    }
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> BitwiseModel::outData(QtNodes::PortIndex) {
    return m_outImage;
}

QWidget* BitwiseModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);
        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_opCombo = new QComboBox();
        m_opCombo->addItems({"AND (与)", "OR (或)", "XOR (异或)", "NOT (非，仅用图1)"});
        form->addRow(QStringLiteral("操作类型"), m_opCombo);
        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        layout->addWidget(m_statusLabel);

        connect(m_opCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int v) {
            m_op = v; requestProcess();
        });
    }
    return m_widget;
}

void BitwiseModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending1.isNull()) return;
    bool needBoth = (m_op != 3);
    if (needBoth && m_pending2.isNull()) return;

    QImage i1 = m_pending1, i2 = m_pending2;
    m_watcher.setFuture(QtConcurrent::run(processImage, i1, i2, m_op));
}

void BitwiseModel::processFinished() {
    m_outImage = std::make_shared<ImageData>(m_watcher.result());
    if (m_statusLabel) m_statusLabel->setText(QStringLiteral("完成"));
    emit dataUpdated(0);
}

QImage BitwiseModel::processImage(const QImage& img1, const QImage& img2, int op) {
    cv::Mat src1 = QImageToMat(img1);
    cv::Mat result;

    if (op == 3) { // NOT
        cv::bitwise_not(src1, result);
        return MatToQImage(result);
    }

    cv::Mat src2 = QImageToMat(img2);
    if (src1.size() != src2.size()) cv::resize(src2, src2, src1.size());
    if (src1.channels() != src2.channels()) {
        if (src1.channels() == 1) cv::cvtColor(src1, src1, cv::COLOR_GRAY2BGR);
        if (src2.channels() == 1) cv::cvtColor(src2, src2, cv::COLOR_GRAY2BGR);
    }

    switch (op) {
        case 0: cv::bitwise_and(src1, src2, result); break;
        case 1: cv::bitwise_or(src1, src2, result);  break;
        case 2: cv::bitwise_xor(src1, src2, result); break;
        default: result = src1;
    }
    return MatToQImage(result);
}
