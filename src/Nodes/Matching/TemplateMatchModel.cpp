#include "TemplateMatchModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

TemplateMatchModel::TemplateMatchModel() {
    connect(&m_watcher, &QFutureWatcher<MatchResult>::finished,
            this, &TemplateMatchModel::processFinished);
}

unsigned TemplateMatchModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 2 : 3;
}

QtNodes::NodeDataType TemplateMatchModel::dataType(QtNodes::PortType portType,
                                                    QtNodes::PortIndex portIndex) const {
    if (portType == QtNodes::PortType::In) return ImageData().type();
    switch (portIndex) {
        case 0: return ImageData().type();   // 标注图
        case 1: return RectsData().type();   // 匹配矩形数组
        case 2: return VariantData().type(); // 最佳分数
        default: return ImageData().type();
    }
}

void TemplateMatchModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                    QtNodes::PortIndex portIndex) {
    if (portIndex == 0) {
        m_inSource = std::dynamic_pointer_cast<ImageData>(nodeData);
        const auto img = m_inSource.lock();
        if (img && !img->isNull()) m_pendingSource = img->image();
        else m_pendingSource = QImage();
    } else if (portIndex == 1) {
        m_inTemplate = std::dynamic_pointer_cast<ImageData>(nodeData);
        const auto img = m_inTemplate.lock();
        if (img && !img->isNull()) m_pendingTemplate = img->image();
        else m_pendingTemplate = QImage();
    }

    if (m_pendingSource.isNull() || m_pendingTemplate.isNull()) {
        m_outAnnotated.reset();
        m_outRects.reset();
        m_outScore.reset();
        emit dataUpdated(0);
        emit dataUpdated(1);
        emit dataUpdated(2);
        return;
    }
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> TemplateMatchModel::outData(QtNodes::PortIndex port) {
    switch (port) {
        case 0: return m_outAnnotated;
        case 1: return m_outRects;
        case 2: return m_outScore;
        default: return nullptr;
    }
}

QWidget* TemplateMatchModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);

        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_methodCombo = new QComboBox();
        m_methodCombo->addItem(QStringLiteral("TM_SQDIFF"));
        m_methodCombo->addItem(QStringLiteral("TM_SQDIFF_NORMED"));
        m_methodCombo->addItem(QStringLiteral("TM_CCORR"));
        m_methodCombo->addItem(QStringLiteral("TM_CCORR_NORMED"));
        m_methodCombo->addItem(QStringLiteral("TM_CCOEFF"));
        m_methodCombo->addItem(QStringLiteral("TM_CCOEFF_NORMED"));
        m_methodCombo->setCurrentIndex(5); // TM_CCOEFF_NORMED
        form->addRow(QStringLiteral("匹配方法"), m_methodCombo);

        m_threshSpin = new QDoubleSpinBox();
        m_threshSpin->setRange(0.01, 1.0);
        m_threshSpin->setSingleStep(0.05);
        m_threshSpin->setDecimals(2);
        m_threshSpin->setValue(m_threshold);
        form->addRow(QStringLiteral("匹配阈值"), m_threshSpin);

        m_maxResultsSpin = new QSpinBox();
        m_maxResultsSpin->setRange(1, 100);
        m_maxResultsSpin->setValue(m_maxResults);
        form->addRow(QStringLiteral("最大结果数"), m_maxResultsSpin);

        layout->addLayout(form);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        m_statusLabel->setWordWrap(true);
        m_statusLabel->setMinimumWidth(180);
        layout->addWidget(m_statusLabel);

        connect(m_methodCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int v) {
            m_method = v; requestProcess();
        });
        connect(m_threshSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double v) {
            m_threshold = v; requestProcess();
        });
        connect(m_maxResultsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_maxResults = v; requestProcess();
        });
    }
    return m_widget;
}

void TemplateMatchModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pendingSource.isNull() || m_pendingTemplate.isNull()) return;

    QImage src = m_pendingSource;
    QImage tmpl = m_pendingTemplate;

    auto future = QtConcurrent::run(processImage, src, tmpl, m_method, m_threshold, m_maxResults);
    m_watcher.setFuture(future);
}

void TemplateMatchModel::processFinished() {
    auto result = m_watcher.result();

    m_outAnnotated = std::make_shared<ImageData>(result.annotated);

    QList<QRect> rectList = result.matches;
    m_outRects = std::make_shared<RectsData>(rectList);
    m_outScore = std::make_shared<VariantData>(QVariant(result.bestScore));

    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("找到 %1 个匹配，最佳分数: %2")
                                   .arg(result.matches.size())
                                   .arg(result.bestScore, 0, 'f', 3));
    }

    emit dataUpdated(0);
    emit dataUpdated(1);
    emit dataUpdated(2);
}

TemplateMatchModel::MatchResult TemplateMatchModel::processImage(const QImage& source,
                                                                  const QImage& tmpl,
                                                                  int method,
                                                                  double threshold,
                                                                  int maxResults) {
    MatchResult result;

    cv::Mat src = QImageToMat(source);
    cv::Mat tpl = QImageToMat(tmpl);

    if (src.empty() || tpl.empty()) {
        result.annotated = source;
        return result;
    }

    // 确保尺寸合理
    if (tpl.cols >= src.cols || tpl.rows >= src.rows) {
        result.annotated = source;
        return result;
    }

    // 转换为相同通道数
    cv::Mat srcGray, tplGray;
    if (src.channels() != tpl.channels()) {
        cv::cvtColor(src, srcGray, cv::COLOR_BGR2GRAY);
        cv::cvtColor(tpl, tplGray, cv::COLOR_BGR2GRAY);
    } else if (src.channels() == 1) {
        srcGray = src;
        tplGray = tpl;
    } else {
        srcGray = src;
        tplGray = tpl;
    }

    cv::Mat matchMap;
    cv::matchTemplate(srcGray, tplGray, matchMap, method);

    // 归一化到 [0,1] 便于统一阈值处理
    cv::Mat normMap;
    cv::normalize(matchMap, normMap, 0, 1, cv::NORM_MINMAX);

    // 对于 SQDIFF 方法，最小值是最佳匹配；其余最大值是最佳匹配
    bool isSqdiff = (method == cv::TM_SQDIFF || method == cv::TM_SQDIFF_NORMED);

    cv::Mat annotated;
    if (src.channels() == 1) {
        cv::cvtColor(src, annotated, cv::COLOR_GRAY2BGR);
    } else {
        annotated = src.clone();
    }

    double globalMin, globalMax;
    cv::minMaxLoc(normMap, &globalMin, &globalMax);
    result.bestScore = isSqdiff ? (1.0 - globalMin) : globalMax;

    // NMS (非最大值抑制) 风格的多结果提取
    cv::Mat searchMap = normMap.clone();
    int tw = tpl.cols, th = tpl.rows;

    for (int i = 0; i < maxResults; ++i) {
        double minVal, maxVal;
        cv::Point minLoc, maxLoc;
        cv::minMaxLoc(searchMap, &minVal, &maxVal, &minLoc, &maxLoc);

        cv::Point matchLoc = isSqdiff ? minLoc : maxLoc;
        double score = isSqdiff ? (1.0 - minVal) : maxVal;

        if (score < threshold) break;

        result.matches.append(QRect(matchLoc.x, matchLoc.y, tw, th));

        // 绘制匹配框（红色）
        cv::rectangle(annotated,
                      matchLoc,
                      cv::Point(matchLoc.x + tw, matchLoc.y + th),
                      cv::Scalar(0, 0, 220), 2);

        // 显示分数
        cv::putText(annotated,
                    std::to_string((int)(score * 100)) + "%",
                    cv::Point(matchLoc.x, matchLoc.y - 4),
                    cv::FONT_HERSHEY_SIMPLEX, 0.45,
                    cv::Scalar(0, 220, 255), 1);

        // 抑制已匹配区域，防止重叠
        int x1 = std::max(0, matchLoc.x - tw / 2);
        int y1 = std::max(0, matchLoc.y - th / 2);
        int x2 = std::min(searchMap.cols, matchLoc.x + tw + tw / 2);
        int y2 = std::min(searchMap.rows, matchLoc.y + th + th / 2);
        cv::Rect suppressRect(x1, y1, x2 - x1, y2 - y1);

        if (isSqdiff)
            searchMap(suppressRect).setTo(1.0);  // 最差值
        else
            searchMap(suppressRect).setTo(0.0);  // 最差值
    }

    result.annotated = MatToQImage(annotated);
    return result;
}
