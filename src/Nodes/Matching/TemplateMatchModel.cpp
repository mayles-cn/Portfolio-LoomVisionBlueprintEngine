#include "TemplateMatchModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cmath>
#include <exception>
#include <limits>

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QDebug>
#include <QJsonObject>
#include <QLabel>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

namespace {

cv::Mat toGrayForTemplateMatch(const cv::Mat& mat) {
    if (mat.empty()) return cv::Mat();

    switch (mat.channels()) {
        case 1:
            return mat;
        case 3: {
            cv::Mat gray;
            cv::cvtColor(mat, gray, cv::COLOR_BGR2GRAY);
            return gray;
        }
        case 4: {
            cv::Mat gray;
            cv::cvtColor(mat, gray, cv::COLOR_BGRA2GRAY);
            return gray;
        }
        default:
            CV_Error(cv::Error::StsBadArg, "Unsupported channel count for template matching");
    }
}

cv::Mat preprocessForTemplateMatch(const cv::Mat& mat)
{
    cv::Mat gray = toGrayForTemplateMatch(mat);
    if (gray.empty()) {
        return {};
    }

    cv::Mat eq;
    cv::equalizeHist(gray, eq);
    cv::GaussianBlur(eq, eq, cv::Size(3, 3), 0.0);
    return eq;
}

cv::Mat buildScoreMap(const cv::Mat& matchMap, const int method)
{
    cv::Mat scoreMap;
    switch (method) {
        case cv::TM_SQDIFF_NORMED:
            scoreMap = 1.0 - matchMap;
            break;
        case cv::TM_CCOEFF_NORMED:
            scoreMap = (matchMap + 1.0) * 0.5;
            break;
        case cv::TM_CCORR_NORMED:
            scoreMap = matchMap.clone();
            break;
        case cv::TM_SQDIFF: {
            cv::normalize(matchMap, scoreMap, 0.0, 1.0, cv::NORM_MINMAX);
            scoreMap = 1.0 - scoreMap;
            break;
        }
        case cv::TM_CCORR:
        case cv::TM_CCOEFF:
        default:
            cv::normalize(matchMap, scoreMap, 0.0, 1.0, cv::NORM_MINMAX);
            break;
    }

    cv::min(scoreMap, 1.0, scoreMap);
    cv::max(scoreMap, 0.0, scoreMap);
    return scoreMap;
}

} // namespace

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

    cv::Mat srcMatch = preprocessForTemplateMatch(src);
    cv::Mat tplMatch = preprocessForTemplateMatch(tpl);
    if (srcMatch.empty() || tplMatch.empty()) {
        result.annotated = source;
        return result;
    }

    // 确保模板尺寸不大于源图
    if (tplMatch.cols > srcMatch.cols || tplMatch.rows > srcMatch.rows) {
        result.annotated = source;
        return result;
    }

    try {
        const int safeMethod = std::clamp(method,
                                          static_cast<int>(cv::TM_SQDIFF),
                                          static_cast<int>(cv::TM_CCOEFF_NORMED));

        cv::Mat matchMap;
        cv::matchTemplate(srcMatch, tplMatch, matchMap, safeMethod);

        cv::Mat scoreMap = buildScoreMap(matchMap, safeMethod);

        cv::Mat annotated;
        if (src.channels() == 1) {
            cv::cvtColor(src, annotated, cv::COLOR_GRAY2BGR);
        } else {
            annotated = src.clone();
        }

        double globalMin = 0.0;
        double globalMax = 0.0;
        cv::minMaxLoc(scoreMap, &globalMin, &globalMax);
        Q_UNUSED(globalMin);
        result.bestScore = globalMax;
        if (!std::isfinite(result.bestScore)) result.bestScore = 0.0;

        // NMS (非最大值抑制) 风格的多结果提取
        cv::Mat searchMap = scoreMap.clone();
        const int tw = tplMatch.cols;
        const int th = tplMatch.rows;

        for (int i = 0; i < maxResults; ++i) {
            double maxVal = 0.0;
            cv::Point maxLoc;
            cv::minMaxLoc(searchMap, nullptr, &maxVal, nullptr, &maxLoc);
            const cv::Point matchLoc = maxLoc;
            const double score = maxVal;

            if (!std::isfinite(score) || score < threshold) break;

            result.matches.append(QRect(matchLoc.x, matchLoc.y, tw, th));

            // 绘制匹配框（红色）
            cv::rectangle(annotated,
                          matchLoc,
                          cv::Point(matchLoc.x + tw, matchLoc.y + th),
                          cv::Scalar(0, 0, 220), 2);

            // 显示分数
            cv::putText(annotated,
                        std::to_string(static_cast<int>(score * 100.0)) + "%",
                        cv::Point(matchLoc.x, matchLoc.y - 4),
                        cv::FONT_HERSHEY_SIMPLEX, 0.45,
                        cv::Scalar(0, 220, 255), 1);

            // 抑制已匹配区域，防止重叠
            const int x1 = std::max(0, matchLoc.x - tw / 2);
            const int y1 = std::max(0, matchLoc.y - th / 2);
            const int x2 = std::min(searchMap.cols, matchLoc.x + tw + tw / 2);
            const int y2 = std::min(searchMap.rows, matchLoc.y + th + th / 2);
            const cv::Rect suppressRect(x1, y1, x2 - x1, y2 - y1);

            if (suppressRect.width <= 0 || suppressRect.height <= 0) break;
            searchMap(suppressRect).setTo(0.0f);
        }

        result.annotated = MatToQImage(annotated);
    } catch (const cv::Exception& e) {
        qWarning() << "TemplateMatchModel::processImage OpenCV error:" << e.what();
        result.annotated = source;
        result.matches.clear();
        result.bestScore = 0.0;
    } catch (const std::exception& e) {
        qWarning() << "TemplateMatchModel::processImage error:" << e.what();
        result.annotated = source;
        result.matches.clear();
        result.bestScore = 0.0;
    } catch (...) {
        qWarning() << "TemplateMatchModel::processImage unknown error";
        result.annotated = source;
        result.matches.clear();
        result.bestScore = 0.0;
    }

    return result;
}

QJsonObject TemplateMatchModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("method")] = m_method;
    json[QStringLiteral("threshold")] = m_threshold;
    json[QStringLiteral("maxResults")] = m_maxResults;
    return json;
}

void TemplateMatchModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);

    m_method = std::clamp(json.value(QStringLiteral("method")).toInt(m_method),
                          static_cast<int>(cv::TM_SQDIFF),
                          static_cast<int>(cv::TM_CCOEFF_NORMED));
    m_threshold = std::clamp(json.value(QStringLiteral("threshold")).toDouble(m_threshold), 0.01, 1.0);
    m_maxResults = std::clamp(json.value(QStringLiteral("maxResults")).toInt(m_maxResults), 1, 100);

    if (embeddedWidget()) {
        QSignalBlocker b1(m_methodCombo);
        QSignalBlocker b2(m_threshSpin);
        QSignalBlocker b3(m_maxResultsSpin);
        m_methodCombo->setCurrentIndex(m_method);
        m_threshSpin->setValue(m_threshold);
        m_maxResultsSpin->setValue(m_maxResults);
    }
}
