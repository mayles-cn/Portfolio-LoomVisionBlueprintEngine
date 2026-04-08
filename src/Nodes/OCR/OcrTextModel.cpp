#include "OcrTextModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>
#include <vector>

#include <QCheckBox>
#include <QDebug>
#include <QFormLayout>
#include <QJsonObject>
#include <QLabel>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

namespace {

struct GlyphTemplate {
    QChar ch;
    cv::Mat glyph; // 32x32, CV_32F
};

cv::Mat normalizeGlyph(const cv::Mat& binary)
{
    if (binary.empty()) {
        return {};
    }

    cv::Mat gray;
    if (binary.channels() == 1) {
        gray = binary;
    } else {
        cv::cvtColor(binary, gray, cv::COLOR_BGR2GRAY);
    }

    std::vector<cv::Point> nonZero;
    cv::findNonZero(gray, nonZero);
    if (nonZero.empty()) {
        return cv::Mat::zeros(32, 32, CV_8UC1);
    }

    const cv::Rect bbox = cv::boundingRect(nonZero);
    cv::Mat roi = gray(bbox);

    constexpr int canvasSize = 32;
    constexpr int margin = 4;
    cv::Mat canvas = cv::Mat::zeros(canvasSize, canvasSize, CV_8UC1);

    const double sx = (canvasSize - margin * 2.0) / static_cast<double>(std::max(1, roi.cols));
    const double sy = (canvasSize - margin * 2.0) / static_cast<double>(std::max(1, roi.rows));
    const double scale = std::max(0.1, std::min(sx, sy));
    const int w = std::max(1, static_cast<int>(std::lround(roi.cols * scale)));
    const int h = std::max(1, static_cast<int>(std::lround(roi.rows * scale)));

    cv::Mat resized;
    cv::resize(roi, resized, cv::Size(w, h), 0.0, 0.0, cv::INTER_AREA);

    const int x = (canvasSize - w) / 2;
    const int y = (canvasSize - h) / 2;
    resized.copyTo(canvas(cv::Rect(x, y, w, h)));
    return canvas;
}

std::vector<GlyphTemplate> buildGlyphTemplates()
{
    static const QString charset = QStringLiteral("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
    std::vector<GlyphTemplate> templates;
    templates.reserve(static_cast<size_t>(charset.size()));

    for (const QChar ch : charset) {
        cv::Mat canvas = cv::Mat::zeros(48, 48, CV_8UC1);
        const std::string text(1, static_cast<char>(ch.unicode()));
        int baseline = 0;
        const cv::Size textSize
            = cv::getTextSize(text, cv::FONT_HERSHEY_SIMPLEX, 1.0, 2, &baseline);
        const cv::Point org((canvas.cols - textSize.width) / 2,
                            (canvas.rows + textSize.height) / 2 - baseline / 2);
        cv::putText(canvas, text, org, cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(255), 2, cv::LINE_AA);
        cv::threshold(canvas, canvas, 0, 255, cv::THRESH_BINARY);

        cv::Mat normalized = normalizeGlyph(canvas);
        cv::Mat normalizedFloat;
        normalized.convertTo(normalizedFloat, CV_32F, 1.0 / 255.0);
        templates.push_back({ch, normalizedFloat});
    }

    return templates;
}

const std::vector<GlyphTemplate>& glyphTemplates()
{
    static const std::vector<GlyphTemplate> templates = buildGlyphTemplates();
    return templates;
}

std::pair<QChar, double> recognizeGlyph(const cv::Mat& roiBinary)
{
    cv::Mat glyph = normalizeGlyph(roiBinary);
    if (glyph.empty()) {
        return {QChar('?'), 0.0};
    }

    cv::Mat glyphFloat;
    glyph.convertTo(glyphFloat, CV_32F, 1.0 / 255.0);
    if (glyphFloat.empty()) {
        return {QChar('?'), 0.0};
    }

    QChar bestChar('?');
    double bestScore = -1.0;
    cv::Mat corr;
    for (const auto& tmpl : glyphTemplates()) {
        if (tmpl.glyph.empty()) {
            continue;
        }
        cv::matchTemplate(glyphFloat, tmpl.glyph, corr, cv::TM_CCOEFF_NORMED);
        if (corr.empty()) {
            continue;
        }
        const double score = static_cast<double>(corr.at<float>(0, 0));
        if (score > bestScore) {
            bestScore = score;
            bestChar = tmpl.ch;
        }
    }

    if (!std::isfinite(bestScore) || bestScore < 0.12) {
        return {QChar('?'), 0.0};
    }
    return {bestChar, bestScore};
}

cv::Mat makeTextMask(const cv::Mat& gray, const int binaryThresh)
{
    cv::Mat binary;
    if (binaryThresh > 0 && binaryThresh < 255) {
        cv::threshold(gray, binary, binaryThresh, 255, cv::THRESH_BINARY);
    } else {
        cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    }

    const double whiteRatio
        = static_cast<double>(cv::countNonZero(binary)) / static_cast<double>(binary.total());
    if (whiteRatio > 0.5) {
        cv::bitwise_not(binary, binary);
    }

    cv::Mat cleaned;
    cv::morphologyEx(
        binary, cleaned, cv::MORPH_OPEN, cv::getStructuringElement(cv::MORPH_RECT, cv::Size(2, 2)));
    cv::dilate(cleaned,
               cleaned,
               cv::getStructuringElement(cv::MORPH_RECT, cv::Size(2, 2)),
               cv::Point(-1, -1),
               1);
    return cleaned;
}

} // namespace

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
    OcrResult result;
    try {
        result = m_watcher.result();
    } catch (const cv::Exception& e) {
        qWarning() << "OcrTextModel::processFinished OpenCV exception:" << e.what();
        const auto img = m_inImage.lock();
        result.annotated = img ? img->image() : QImage();
        result.text = QString();
        result.regionCount = 0;
    } catch (const std::exception& e) {
        qWarning() << "OcrTextModel::processFinished exception:" << e.what();
        const auto img = m_inImage.lock();
        result.annotated = img ? img->image() : QImage();
        result.text = QString();
        result.regionCount = 0;
    } catch (...) {
        qWarning() << "OcrTextModel::processFinished unknown exception";
        const auto img = m_inImage.lock();
        result.annotated = img ? img->image() : QImage();
        result.text = QString();
        result.regionCount = 0;
    }

    m_outAnnotated = std::make_shared<ImageData>(result.annotated);
    m_outText = std::make_shared<VariantData>(QVariant(result.text));

    if (m_statusLabel)
        m_statusLabel->setText(QStringLiteral("检测到 %1 个文本区域").arg(result.regionCount));

    emit dataUpdated(0);
    emit dataUpdated(1);

    if (!m_pending.isNull()) requestProcess();
}

OcrTextModel::OcrResult OcrTextModel::processImage(const QImage& image,
                                                    int binaryThresh,
                                                    int minArea,
                                                    bool showRegions) {
    OcrResult result;

    try {
        cv::Mat src = QImageToMat(image);
        if (src.empty()) {
            result.annotated = image;
            result.regionCount = 0;
            result.text = QStringLiteral("");
            return result;
        }

        cv::Mat bgr;
        if (src.channels() == 1) {
            cv::cvtColor(src, bgr, cv::COLOR_GRAY2BGR);
        } else if (src.channels() == 3) {
            bgr = src.clone();
        } else if (src.channels() == 4) {
            cv::cvtColor(src, bgr, cv::COLOR_BGRA2BGR);
        } else {
            cv::Mat converted = src.clone();
            converted.convertTo(converted, CV_8U);
            if (converted.channels() == 1) {
                cv::cvtColor(converted, bgr, cv::COLOR_GRAY2BGR);
            } else {
                cv::cvtColor(converted, bgr, cv::COLOR_BGR2GRAY);
                cv::cvtColor(bgr, bgr, cv::COLOR_GRAY2BGR);
            }
        }

        if (bgr.empty()) {
            result.annotated = image;
            result.regionCount = 0;
            result.text = QStringLiteral("");
            return result;
        }

        cv::Mat gray;
        cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, gray, cv::Size(3, 3), 0.0);

        cv::Mat textMask = makeTextMask(gray, binaryThresh);
        if (textMask.empty()) {
            result.annotated = MatToQImage(bgr);
            result.regionCount = 0;
            result.text = QString();
            return result;
        }

        cv::Mat labels, stats, centroids;
        const int numLabels = cv::connectedComponentsWithStats(textMask, labels, stats, centroids);

        cv::Mat annotated = bgr.clone();

    struct CandidateChar {
        cv::Rect rect;
        QChar ch;
        double score = 0.0;
    };
    std::vector<CandidateChar> chars;
    chars.reserve(std::max(0, numLabels - 1));

    const int minCharArea = std::max(8, minArea / 4);
    for (int i = 1; i < numLabels; ++i) {
        const int area = stats.at<int>(i, cv::CC_STAT_AREA);
        if (area < minCharArea) {
            continue;
        }

        const int x = stats.at<int>(i, cv::CC_STAT_LEFT);
        const int y = stats.at<int>(i, cv::CC_STAT_TOP);
        const int w = stats.at<int>(i, cv::CC_STAT_WIDTH);
        const int h = stats.at<int>(i, cv::CC_STAT_HEIGHT);
        if (w < 2 || h < 6) {
            continue;
        }

        const double aspect = static_cast<double>(w) / static_cast<double>(std::max(h, 1));
        if (aspect > 6.0 || aspect < 0.08) {
            continue;
        }
        if (w > bgr.cols * 0.95 || h > bgr.rows * 0.95) {
            continue;
        }

        const cv::Rect rect(x, y, w, h);
        if (rect.x < 0 || rect.y < 0
            || rect.x + rect.width > textMask.cols
            || rect.y + rect.height > textMask.rows) {
            continue;
        }
        const auto [ch, score] = recognizeGlyph(textMask(rect));
        if (ch == QChar('?') && score <= 0.0) {
            continue;
        }
        chars.push_back({rect, ch, score});
    }

    std::sort(chars.begin(), chars.end(), [](const CandidateChar& a, const CandidateChar& b) {
        const int ay = a.rect.y + a.rect.height / 2;
        const int by = b.rect.y + b.rect.height / 2;
        if (std::abs(ay - by) > 10) {
            return ay < by;
        }
        return a.rect.x < b.rect.x;
    });

    struct LineGroup {
        std::vector<CandidateChar> chars;
        double centerY = 0.0;
        double avgHeight = 0.0;
    };
    std::vector<LineGroup> lines;

    for (const auto& candidate : chars) {
        const double cy = candidate.rect.y + candidate.rect.height * 0.5;
        bool assigned = false;
        for (auto& line : lines) {
            const double tolerance = std::max(8.0, line.avgHeight * 0.7);
            if (std::abs(cy - line.centerY) <= tolerance) {
                line.chars.push_back(candidate);
                line.centerY = (line.centerY * (line.chars.size() - 1) + cy) / line.chars.size();
                line.avgHeight = (line.avgHeight * (line.chars.size() - 1) + candidate.rect.height)
                                 / line.chars.size();
                assigned = true;
                break;
            }
        }
        if (!assigned) {
            LineGroup line;
            line.chars.push_back(candidate);
            line.centerY = cy;
            line.avgHeight = static_cast<double>(candidate.rect.height);
            lines.push_back(std::move(line));
        }
    }

    std::sort(lines.begin(), lines.end(), [](const LineGroup& a, const LineGroup& b) {
        return a.centerY < b.centerY;
    });

    QStringList textLines;
    int regionCount = 0;
    for (auto& line : lines) {
        std::sort(line.chars.begin(), line.chars.end(), [](const CandidateChar& a, const CandidateChar& b) {
            return a.rect.x < b.rect.x;
        });

        if (line.chars.empty()) {
            continue;
        }

        double avgWidth = 0.0;
        for (const auto& c : line.chars) {
            avgWidth += c.rect.width;
        }
        avgWidth /= static_cast<double>(line.chars.size());

        QString lineText;
        for (size_t i = 0; i < line.chars.size(); ++i) {
            const auto& c = line.chars[i];
            if (i > 0) {
                const auto& prev = line.chars[i - 1];
                const int gap = c.rect.x - (prev.rect.x + prev.rect.width);
                if (gap > std::max(4, static_cast<int>(avgWidth * 0.8))) {
                    lineText += QLatin1Char(' ');
                }
            }
            lineText += c.ch;
            ++regionCount;

            if (showRegions) {
                cv::rectangle(annotated, c.rect, cv::Scalar(0, 200, 0), 1, cv::LINE_AA);
                const QByteArray drawBytes = c.ch.isNull() ? QByteArray("?") : QString(c.ch).toUtf8();
                const std::string drawChar = drawBytes.isEmpty() ? std::string("?") : drawBytes.constData();
                cv::putText(annotated,
                            drawChar,
                            cv::Point(c.rect.x, std::max(12, c.rect.y - 2)),
                            cv::FONT_HERSHEY_SIMPLEX,
                            0.45,
                            cv::Scalar(0, 100, 255),
                            1,
                            cv::LINE_AA);
            }
        }

        if (!lineText.trimmed().isEmpty()) {
            textLines << lineText;
        }
    }

    result.annotated = MatToQImage(annotated);
    result.regionCount = regionCount;
    result.text = textLines.join(QStringLiteral("\n"));
    if (result.text.isEmpty()) {
        result.text = QStringLiteral("");
    }
    } catch (const cv::Exception& e) {
        qWarning() << "OcrTextModel::processImage OpenCV exception:" << e.what();
        result.annotated = image;
        result.regionCount = 0;
        result.text.clear();
    } catch (const std::exception& e) {
        qWarning() << "OcrTextModel::processImage exception:" << e.what();
        result.annotated = image;
        result.regionCount = 0;
        result.text.clear();
    } catch (...) {
        qWarning() << "OcrTextModel::processImage unknown exception";
        result.annotated = image;
        result.regionCount = 0;
        result.text.clear();
    }

    return result;
}

QJsonObject OcrTextModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("binaryThresh")] = m_binaryThresh;
    json[QStringLiteral("minArea")] = m_minArea;
    json[QStringLiteral("showRegions")] = m_showRegions;
    return json;
}

void OcrTextModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);

    m_binaryThresh = std::clamp(json.value(QStringLiteral("binaryThresh")).toInt(m_binaryThresh), 0, 255);
    m_minArea = std::clamp(json.value(QStringLiteral("minArea")).toInt(m_minArea), 10, 10000);
    m_showRegions = json.value(QStringLiteral("showRegions")).toBool(m_showRegions);

    if (embeddedWidget()) {
        QSignalBlocker b1(m_threshSpin);
        QSignalBlocker b2(m_minAreaSpin);
        QSignalBlocker b3(m_showRegionsCheck);
        m_threshSpin->setValue(m_binaryThresh);
        m_minAreaSpin->setValue(m_minArea);
        m_showRegionsCheck->setChecked(m_showRegions);
    }
}
