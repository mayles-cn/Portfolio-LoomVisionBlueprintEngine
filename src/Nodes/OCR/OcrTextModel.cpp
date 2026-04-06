#include "OcrTextModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QCheckBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

OcrTextModel::OcrTextModel() {
    connect(&m_watcher, &QFutureWatcher<OcrResult>::finished,
            this, &OcrTextModel::processFinished);
}

unsigned OcrTextModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 2;
}

QtNodes::NodeDataType OcrTextModel::dataType(QtNodes::PortType portType,
                                              QtNodes::PortIndex portIndex) const {
    if (portType == QtNodes::PortType::In) return ImageData().type();
    switch (portIndex) {
        case 0: return ImageData().type();   // 标注图（文本区域框）
        case 1: return VariantData().type(); // 识别文本（区域数量信息）
        default: return ImageData().type();
    }
}

void OcrTextModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                              QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) {
        m_outAnnotated.reset();
        m_outText.reset();
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }
    m_pending = img->image();
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> OcrTextModel::outData(QtNodes::PortIndex port) {
    if (port == 0) return m_outAnnotated;
    return m_outText;
}

QWidget* OcrTextModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);

        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_threshSpin = new QSpinBox();
        m_threshSpin->setRange(0, 255);
        m_threshSpin->setValue(m_binaryThresh);
        form->addRow(QStringLiteral("二值化阈值"), m_threshSpin);

        m_minAreaSpin = new QSpinBox();
        m_minAreaSpin->setRange(10, 10000);
        m_minAreaSpin->setValue(m_minArea);
        m_minAreaSpin->setSingleStep(50);
        form->addRow(QStringLiteral("最小区域面积"), m_minAreaSpin);

        layout->addLayout(form);

        m_showRegionsCheck = new QCheckBox(QStringLiteral("显示文本区域框"));
        m_showRegionsCheck->setChecked(m_showRegions);
        layout->addWidget(m_showRegionsCheck);

        m_resultLabel = new QLabel(QStringLiteral(""));
        m_resultLabel->setWordWrap(true);
        m_resultLabel->setMinimumWidth(160);
        layout->addWidget(m_resultLabel);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        m_statusLabel->setWordWrap(true);
        layout->addWidget(m_statusLabel);

        connect(m_threshSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_binaryThresh = v; requestProcess();
        });
        connect(m_minAreaSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_minArea = v; requestProcess();
        });
        connect(m_showRegionsCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState s) {
            m_showRegions = (s == Qt::Checked); requestProcess();
        });
    }
    return m_widget;
}

void OcrTextModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending.isNull()) return;
    QImage img = m_pending;
    m_pending = QImage();
    auto future = QtConcurrent::run(processImage, img, m_binaryThresh, m_minArea, m_showRegions);
    m_watcher.setFuture(future);
}

void OcrTextModel::processFinished() {
    auto result = m_watcher.result();

    m_outAnnotated = std::make_shared<ImageData>(result.annotated);
    m_outText = std::make_shared<VariantData>(QVariant(result.text));

    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("检测到 %1 个文本区域").arg(result.regionCount));
    if (m_resultLabel)
        m_resultLabel->setText(result.text.left(120));

    emit dataUpdated(0);
    emit dataUpdated(1);

    if (!m_pending.isNull()) requestProcess();
}

OcrTextModel::OcrResult OcrTextModel::processImage(const QImage& image,
                                                    int binaryThresh,
                                                    int minArea,
                                                    bool showRegions) {
    OcrResult result;

    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src.clone();
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }

    // 高斯模糊去噪
    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(5, 5), 0);

    // 二值化
    cv::Mat binary;
    cv::threshold(blurred, binary, binaryThresh, 255, cv::THRESH_BINARY_INV | cv::THRESH_OTSU);

    // 形态学操作：连接临近文字
    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 3));
    cv::Mat dilated;
    cv::dilate(binary, dilated, kernel, cv::Point(-1, -1), 2);

    // 连通域分析
    cv::Mat labels, stats, centroids;
    int numLabels = cv::connectedComponentsWithStats(dilated, labels, stats, centroids);

    cv::Mat annotated;
    if (src.channels() == 1) {
        cv::cvtColor(src, annotated, cv::COLOR_GRAY2BGR);
    } else {
        annotated = src.clone();
    }

    int regionCount = 0;
    QStringList regions;

    for (int i = 1; i < numLabels; ++i) {  // 跳过背景标签 0
        int area = stats.at<int>(i, cv::CC_STAT_AREA);
        if (area < minArea) continue;

        int x = stats.at<int>(i, cv::CC_STAT_LEFT);
        int y = stats.at<int>(i, cv::CC_STAT_TOP);
        int w = stats.at<int>(i, cv::CC_STAT_WIDTH);
        int h = stats.at<int>(i, cv::CC_STAT_HEIGHT);

        // 过滤掉过于细长或过于宽大的区域（通常不是文字）
        float aspect = (float)w / (float)std::max(h, 1);
        if (aspect > 20.0f || aspect < 0.1f) continue;
        if (w > src.cols * 0.95 || h > src.rows * 0.95) continue;

        ++regionCount;
        regions << QStringLiteral("区域%1[%2x%3]").arg(regionCount).arg(w).arg(h);

        if (showRegions) {
            cv::Rect rect(x, y, w, h);
            cv::rectangle(annotated, rect, cv::Scalar(0, 200, 0), 2);

            // 绘制区域编号
            cv::putText(annotated,
                        std::to_string(regionCount),
                        cv::Point(x + 2, y + 14),
                        cv::FONT_HERSHEY_SIMPLEX,
                        0.5,
                        cv::Scalar(0, 100, 255),
                        1);
        }
    }

    result.annotated = MatToQImage(annotated);
    result.regionCount = regionCount;
    result.text = regions.join(QStringLiteral(", "));
    return result;
}
