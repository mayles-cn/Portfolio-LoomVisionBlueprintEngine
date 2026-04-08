#pragma once

#include <memory>

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfoList>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QRandomGenerator>
#include <QString>
#include <QStringList>
#include <QTextStream>
#include <QThread>
#include <QVector>
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QColor>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include <opencv2/opencv.hpp>

#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/FileData.h"
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/PointsData.h"
#include "Nodes/Data/RectsData.h"
#include "Nodes/Data/VariantData.h"

class PlannedPlaceholderBaseModel : public QtNodes::NodeDelegateModel {
public:
    PlannedPlaceholderBaseModel(QString displayName,
                                QString inputType,
                                QString outputType,
                                QString description)
        : m_displayName(std::move(displayName))
        , m_inputType(std::move(inputType))
        , m_outputType(std::move(outputType))
        , m_description(std::move(description))
    {
        m_inPortKinds = inferKinds(m_inputType);
        m_outPortKinds = inferKinds(m_outputType);
        if (nPorts(QtNodes::PortType::In) == 0) {
            process();
        }
    }

    QString caption() const override { return m_displayName; }

    QString name() const override { return m_displayName; }

    bool resizable() const override { return true; }

    unsigned nPorts(QtNodes::PortType portType) const override
    {
        if (portType == QtNodes::PortType::In) {
            return static_cast<unsigned>(m_inPortKinds.size());
        }
        if (portType == QtNodes::PortType::Out) {
            return static_cast<unsigned>(m_outPortKinds.size());
        }
        return 0;
    }

    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override
    {
        const auto& kinds = (portType == QtNodes::PortType::In) ? m_inPortKinds : m_outPortKinds;
        const int index = static_cast<int>(portIndex);
        if (index >= 0 && index < kinds.size()) {
            return kindToType(kinds[index]);
        }
        return VariantData().typeIn();
    }

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override
    {
        const int index = static_cast<int>(portIndex);
        if (index >= 0) {
            if (m_inputPorts.size() <= index) {
                m_inputPorts.resize(index + 1);
            }
            m_inputPorts[index] = nodeData;
        }

        rebuildInputCache();

        if (!nodeData) {
            process();
            emitAllOutputsUpdated();
            return;
        }

        process();
        emitAllOutputsUpdated();
    }

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex portIndex) override
    {
        const int index = static_cast<int>(portIndex);
        const DataKind outKind
            = (index >= 0 && index < m_outPortKinds.size()) ? m_outPortKinds[index] : DataKind::Variant;

        switch (outKind) {
        case DataKind::Image:
            if (!m_outImage) {
                processImageOutput();
            }
            return m_outImage;
        case DataKind::Rects:
            if (!m_outRects) {
                processRectsOutput();
            }
            return m_outRects;
        case DataKind::Points:
            if (!m_outPoints) {
                processPointsOutput();
            }
            return m_outPoints;
        case DataKind::File:
            if (!m_outFile) {
                processFileOutput();
            }
            return m_outFile;
        case DataKind::Variant:
        default:
            if (m_displayName.contains(QStringLiteral("CSV 表格输入"))) {
                if (!m_outVariant) processVariantOutput();
                if (index == 0) return m_outVariant;
                return std::make_shared<VariantData>(m_csvSummary);
            }
            if (m_displayName.contains(QStringLiteral("PLC 寄存器输入"))) {
                if (!m_outVariant) processVariantOutput();
                if (index == 0) return m_outVariant;
                return std::make_shared<VariantData>(m_plcArrayOutput);
            }
            if (m_displayName.contains(QStringLiteral("枚举变量"))) {
                if (!m_outVariant) processVariantOutput();
                if (index == 0) return m_outVariant;
                return std::make_shared<VariantData>(m_enumSelectedText);
            }
            if (m_displayName.contains(QStringLiteral("多路分支"))) {
                if (!m_outVariant) {
                    processVariantOutput();
                }
                const int route = std::abs(m_outVariant->variant().toInt()) % 3;
                if (index == route) {
                    if (auto v = variantInputAt(0)) {
                        return std::make_shared<VariantData>(v->variant());
                    }
                    return m_outVariant;
                }
                return std::make_shared<VariantData>(QVariant());
            }
            if (m_displayName.contains(QStringLiteral("数值判定桥")) && index > 0) {
                const double v = inVariantValue().toDouble();
                const QString text = (v >= 0.5)
                                         ? QStringLiteral("判定通过：%1").arg(v, 0, 'f', 3)
                                         : QStringLiteral("判定失败：%1").arg(v, 0, 'f', 3);
                return std::make_shared<VariantData>(text);
            }
            if (!m_outVariant) {
                processVariantOutput();
            }
            return m_outVariant;
        }
    }

    QWidget* embeddedWidget() override
    {
        if (!m_widget) {
            auto* panel = new QWidget();
            auto* layout = new QVBoxLayout(panel);
            layout->setContentsMargins(6, 4, 6, 4);
            layout->setSpacing(4);

            auto* info = new QLabel(
                QStringLiteral("输入类型：%1\n输出类型：%2\n说明：%3")
                    .arg(m_inputType, m_outputType, m_description),
                panel);
            info->setWordWrap(true);
            layout->addWidget(info);

            m_statusLabel = new QLabel(QStringLiteral("状态：就绪"), panel);
            m_statusLabel->setWordWrap(true);
            layout->addWidget(m_statusLabel);

            if (m_displayName.contains(QStringLiteral("目录监听输入"))) {
                auto* row = new QHBoxLayout();
                auto* edit = new QLineEdit(panel);
                edit->setPlaceholderText(QStringLiteral("目录路径"));
                edit->setText(m_folderPath);
                auto* btn = new QPushButton(QStringLiteral("刷新"), panel);
                row->addWidget(edit, 1);
                row->addWidget(btn);
                layout->addLayout(row);
                QObject::connect(edit, &QLineEdit::textChanged, [this](const QString& t) {
                    m_folderPath = t.trimmed();
                    process();
                    emitAllOutputsUpdated();
                });
                QObject::connect(btn, &QPushButton::clicked, [this]() {
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("CSV 表格输入"))) {
                auto* row = new QHBoxLayout();
                auto* edit = new QLineEdit(panel);
                edit->setPlaceholderText(QStringLiteral("CSV 文件路径"));
                edit->setText(m_csvPath);
                auto* btn = new QPushButton(QStringLiteral("重载"), panel);
                row->addWidget(edit, 1);
                row->addWidget(btn);
                layout->addLayout(row);
                QObject::connect(edit, &QLineEdit::textChanged, [this](const QString& t) {
                    m_csvPath = t.trimmed();
                });
                QObject::connect(btn, &QPushButton::clicked, [this]() {
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("PLC 寄存器输入"))) {
                auto* row = new QHBoxLayout();
                auto* baseEdit = new QLineEdit(panel);
                baseEdit->setPlaceholderText(QStringLiteral("起始地址, 如 D100"));
                baseEdit->setText(m_plcBaseAddress);
                auto* countSpin = new QSpinBox(panel);
                countSpin->setRange(1, 256);
                countSpin->setValue(m_plcRegisterCount);
                row->addWidget(baseEdit, 1);
                row->addWidget(countSpin);
                layout->addLayout(row);
                QObject::connect(baseEdit, &QLineEdit::textChanged, [this](const QString& t) {
                    m_plcBaseAddress = t.trimmed();
                    process();
                    emitAllOutputsUpdated();
                });
                QObject::connect(countSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v) {
                    m_plcRegisterCount = v;
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("报警输出"))) {
                auto* row = new QHBoxLayout();
                auto* threshold = new QDoubleSpinBox(panel);
                threshold->setRange(-1e9, 1e9);
                threshold->setDecimals(4);
                threshold->setValue(m_alarmThreshold);
                auto* invert = new QCheckBox(QStringLiteral("反向报警"), panel);
                invert->setChecked(m_alarmInvert);
                row->addWidget(threshold);
                row->addWidget(invert);
                layout->addLayout(row);
                QObject::connect(threshold,
                                 QOverload<double>::of(&QDoubleSpinBox::valueChanged),
                                 [this](double v) {
                                     m_alarmThreshold = v;
                                     process();
                                     emitAllOutputsUpdated();
                                 });
                QObject::connect(invert, &QCheckBox::toggled, [this](bool on) {
                    m_alarmInvert = on;
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("枚举变量"))) {
                auto* edit = new QLineEdit(panel);
                edit->setPlaceholderText(QStringLiteral("枚举项，逗号分隔，如 OK,NG,RETRY"));
                edit->setText(m_enumOptions.join(','));
                layout->addWidget(edit);
                auto* indexSpin = new QSpinBox(panel);
                indexSpin->setRange(0, 999);
                indexSpin->setValue(m_enumIndex);
                layout->addWidget(indexSpin);
                QObject::connect(edit, &QLineEdit::textChanged, [this](const QString& t) {
                    QStringList opts = t.split(',', Qt::SkipEmptyParts);
                    for (QString& o : opts) o = o.trimmed();
                    opts.removeAll(QString());
                    if (!opts.isEmpty()) m_enumOptions = opts;
                    process();
                    emitAllOutputsUpdated();
                });
                QObject::connect(indexSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int i) {
                    m_enumIndex = i;
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("范围变量"))) {
                auto* row = new QHBoxLayout();
                auto* minSpin = new QDoubleSpinBox(panel);
                auto* maxSpin = new QDoubleSpinBox(panel);
                minSpin->setRange(-1e9, 1e9);
                maxSpin->setRange(-1e9, 1e9);
                minSpin->setValue(m_rangeMin);
                maxSpin->setValue(m_rangeMax);
                row->addWidget(minSpin);
                row->addWidget(maxSpin);
                layout->addLayout(row);
                QObject::connect(minSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v) {
                    m_rangeMin = v;
                    process();
                    emitAllOutputsUpdated();
                });
                QObject::connect(maxSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v) {
                    m_rangeMax = v;
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("JSON 变量"))) {
                auto* edit = new QLineEdit(panel);
                edit->setPlaceholderText(QStringLiteral("JSON 文本"));
                edit->setText(m_jsonText);
                layout->addWidget(edit);
                QObject::connect(edit, &QLineEdit::textChanged, [this](const QString& t) {
                    m_jsonText = t;
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("时间变量"))) {
                auto* row = new QHBoxLayout();
                auto* mode = new QComboBox(panel);
                mode->addItem(QStringLiteral("当前时间"));
                mode->addItem(QStringLiteral("延时输出"));
                mode->setCurrentIndex(m_timeModeDelay ? 1 : 0);
                auto* delayMs = new QSpinBox(panel);
                delayMs->setRange(0, 60000);
                delayMs->setValue(m_timeDelayMs);
                row->addWidget(mode);
                row->addWidget(delayMs);
                layout->addLayout(row);
                QObject::connect(mode, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int i) {
                    m_timeModeDelay = (i == 1);
                    process();
                    emitAllOutputsUpdated();
                });
                QObject::connect(delayMs, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v) {
                    m_timeDelayMs = v;
                    process();
                    emitAllOutputsUpdated();
                });
            } else if (m_displayName.contains(QStringLiteral("流程收敛输出"))) {
                auto* row = new QHBoxLayout();
                auto* edit = new QLineEdit(panel);
                edit->setPlaceholderText(QStringLiteral("输出文件路径"));
                edit->setText(m_sinkOutputPath);
                auto* flushBtn = new QPushButton(QStringLiteral("写出"), panel);
                row->addWidget(edit, 1);
                row->addWidget(flushBtn);
                layout->addLayout(row);
                QObject::connect(edit, &QLineEdit::textChanged, [this](const QString& t) {
                    m_sinkOutputPath = t.trimmed();
                });
                QObject::connect(flushBtn, &QPushButton::clicked, [this]() {
                    process();
                    emitAllOutputsUpdated();
                });
            }

            m_widget = panel;
            m_widget->setMinimumWidth(210);
        }
        return m_widget;
    }

private:
    enum class DataKind {
        Variant,
        Image,
        Rects,
        Points,
        File
    };

    static bool isNoPortType(const QString& typeText)
    {
        const QString text = typeText.trimmed();
        return text.isEmpty() || text.startsWith(QStringLiteral("无"));
    }

    static QStringList splitTypes(const QString& typeText)
    {
        if (isNoPortType(typeText)) {
            return {};
        }

        const QString normalized = QString(typeText).replace(QStringLiteral("／"), QStringLiteral("/"));
        QStringList tokens = normalized.split('/', Qt::SkipEmptyParts);
        for (QString& token : tokens) {
            token = token.trimmed();
        }
        tokens.removeAll(QString());
        if (tokens.isEmpty()) {
            tokens << normalized.trimmed();
        }
        return tokens;
    }

    static DataKind inferKind(const QString& typeText)
    {
        if (typeText.contains(QStringLiteral("图像"))) return DataKind::Image;
        if (typeText.contains(QStringLiteral("标签图"))) return DataKind::Image;
        if (typeText.contains(QStringLiteral("掩膜"))) return DataKind::Image;
        if (typeText.contains(QStringLiteral("积分图"))) return DataKind::Image;
        if (typeText.contains(QStringLiteral("框"))) return DataKind::Rects;
        if (typeText.contains(QStringLiteral("矩形集合"))) return DataKind::Rects;
        if (typeText.contains(QStringLiteral("点集合"))) return DataKind::Points;
        if (typeText.contains(QStringLiteral("点"))) return DataKind::Points;
        if (typeText.contains(QStringLiteral("文件"))) return DataKind::File;
        return DataKind::Variant;
    }

    static QVector<DataKind> inferKinds(const QString& typeText)
    {
        if (typeText.contains(QStringLiteral("多路输出"))) {
            return {DataKind::Variant, DataKind::Variant, DataKind::Variant};
        }

        QVector<DataKind> kinds;
        const QStringList tokens = splitTypes(typeText);
        kinds.reserve(tokens.size());
        for (const QString& token : tokens) {
            kinds.push_back(inferKind(token));
        }
        return kinds;
    }

    static QtNodes::NodeDataType kindToType(DataKind kind)
    {
        switch (kind) {
        case DataKind::Image:
            return ImageData().type();
        case DataKind::Rects:
            return RectsData().type();
        case DataKind::Points:
            return PointsData().type();
        case DataKind::File:
            return FileData().type();
        case DataKind::Variant:
        default:
            return VariantData().typeIn();
        }
    }

    QVariant inVariantValue() const
    {
        if (m_inVariant) return m_inVariant->variant();
        if (m_inFile) return m_inFile->fileName();
        if (m_inPoints) return m_inPoints->points().size();
        if (m_inRects) return m_inRects->rects().size();
        return QVariant();
    }

    std::shared_ptr<ImageData> imageInputAt(int ordinal) const
    {
        int count = 0;
        for (const auto& nodeData : m_inputPorts) {
            auto image = std::dynamic_pointer_cast<ImageData>(nodeData);
            if (!image) continue;
            if (count == ordinal) return image;
            ++count;
        }
        return nullptr;
    }

    std::shared_ptr<VariantData> variantInputAt(int ordinal) const
    {
        int count = 0;
        for (const auto& nodeData : m_inputPorts) {
            auto value = std::dynamic_pointer_cast<VariantData>(nodeData);
            if (!value) continue;
            if (count == ordinal) return value;
            ++count;
        }
        return nullptr;
    }

    QColor resolveColorInput(int ordinal, const QColor& fallback) const
    {
        const auto value = variantInputAt(ordinal);
        if (!value) {
            return fallback;
        }

        const QVariant v = value->variant();
        if (v.canConvert<QColor>()) {
            const QColor color = v.value<QColor>();
            if (color.isValid()) {
                return color;
            }
        }

        const QColor parsed(value->toString());
        return parsed.isValid() ? parsed : fallback;
    }

    void rebuildInputCache()
    {
        m_inVariant.reset();
        m_inImage.reset();
        m_inRects.reset();
        m_inPoints.reset();
        m_inFile.reset();

        for (const auto& nodeData : m_inputPorts) {
            if (!nodeData) {
                continue;
            }
            if (!m_inImage) {
                m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
            }
            if (!m_inRects) {
                m_inRects = std::dynamic_pointer_cast<RectsData>(nodeData);
            }
            if (!m_inPoints) {
                m_inPoints = std::dynamic_pointer_cast<PointsData>(nodeData);
            }
            if (!m_inFile) {
                m_inFile = std::dynamic_pointer_cast<FileData>(nodeData);
            }
            if (!m_inVariant) {
                m_inVariant = std::dynamic_pointer_cast<VariantData>(nodeData);
            }
        }

        if (!m_inVariant) {
            for (const auto& nodeData : m_inputPorts) {
                if (nodeData) {
                    m_inVariant = std::make_shared<VariantData>(QStringLiteral("mixed-input"));
                    break;
                }
            }
        }
    }

    void emitAllOutputsUpdated()
    {
        for (int i = 0; i < m_outPortKinds.size(); ++i) {
            emit dataUpdated(i);
        }
    }

    cv::Mat inputImageOrDefault() const
    {
        if (m_inImage) {
            cv::Mat in = QImageToMat(m_inImage->image());
            if (!in.empty()) return in;
        }
        cv::Mat fallback(240, 320, CV_8UC3, cv::Scalar(40, 40, 40));
        cv::putText(fallback,
                    m_displayName.toStdString(),
                    cv::Point(12, 120),
                    cv::FONT_HERSHEY_SIMPLEX,
                    0.6,
                    cv::Scalar(200, 200, 200),
                    1,
                    cv::LINE_AA);
        return fallback;
    }

    void processImageOutput()
    {
        cv::Mat src = inputImageOrDefault();
        cv::Mat dst = src.clone();

        if (m_displayName.contains(QStringLiteral("目录监听输入"))) {
            QString dirPath = m_folderPath;
            if (dirPath.isEmpty()) {
                dirPath = QDir::currentPath();
            }
            QDir dir(dirPath);
            const QFileInfoList files = dir.entryInfoList(
                QStringList() << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp",
                QDir::Files,
                QDir::Time);
            if (!files.isEmpty()) {
                const QString latest = files.first().absoluteFilePath();
                QImage image(latest);
                if (!image.isNull()) {
                    dst = QImageToMat(image);
                    m_lastFolderFilePath = latest;
                }
            }
        } else if (m_displayName.contains(QStringLiteral("仿射变换"))) {
            cv::Mat M = cv::getRotationMatrix2D(
                cv::Point2f(src.cols * 0.5f, src.rows * 0.5f),
                0.0,
                1.0);
            M.at<double>(0, 2) += 12.0;
            M.at<double>(1, 2) += 8.0;
            cv::warpAffine(src, dst, M, src.size(), cv::INTER_LINEAR, cv::BORDER_REFLECT);
        } else if (m_displayName.contains(QStringLiteral("翻转"))) {
            cv::flip(src, dst, 1);
        } else if (m_displayName.contains(QStringLiteral("中心裁剪"))) {
            const int cw = std::max(1, src.cols * 7 / 10);
            const int ch = std::max(1, src.rows * 7 / 10);
            const int x = (src.cols - cw) / 2;
            const int y = (src.rows - ch) / 2;
            dst = src(cv::Rect(x, y, cw, ch)).clone();
        } else if (m_displayName.contains(QStringLiteral("白平衡"))) {
            std::vector<cv::Mat> ch;
            cv::split(src, ch);
            const double b = cv::mean(ch[0])[0];
            const double g = cv::mean(ch[1])[0];
            const double r = cv::mean(ch[2])[0];
            const double gray = (b + g + r) / 3.0;
            ch[0].convertTo(ch[0], -1, gray / std::max(1.0, b), 0.0);
            ch[1].convertTo(ch[1], -1, gray / std::max(1.0, g), 0.0);
            ch[2].convertTo(ch[2], -1, gray / std::max(1.0, r), 0.0);
            cv::merge(ch, dst);
        } else if (m_displayName.contains(QStringLiteral("CLAHE"))) {
            cv::Mat gray;
            if (src.channels() == 1) {
                gray = src;
            } else {
                cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            }
            auto clahe = cv::createCLAHE(2.0, cv::Size(8, 8));
            clahe->apply(gray, gray);
            cv::cvtColor(gray, dst, cv::COLOR_GRAY2BGR);
        } else if (m_displayName.contains(QStringLiteral("颜色恒常化"))) {
            cv::Mat normalizedSrc = src;
            if (normalizedSrc.channels() == 1) {
                cv::cvtColor(normalizedSrc, normalizedSrc, cv::COLOR_GRAY2BGR);
            } else if (normalizedSrc.channels() == 4) {
                cv::cvtColor(normalizedSrc, normalizedSrc, cv::COLOR_BGRA2BGR);
            }
            cv::normalize(normalizedSrc, dst, 0, 255, cv::NORM_MINMAX);
        } else if (m_displayName.contains(QStringLiteral("顶帽"))) {
            cv::morphologyEx(src,
                             dst,
                             cv::MORPH_TOPHAT,
                             cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5)));
        } else if (m_displayName.contains(QStringLiteral("黑帽"))) {
            cv::morphologyEx(src,
                             dst,
                             cv::MORPH_BLACKHAT,
                             cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5)));
        } else if (m_displayName.contains(QStringLiteral("击中击不中"))) {
            cv::Mat gray, bin;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::threshold(gray, bin, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
            cv::Mat kernel = (cv::Mat_<signed char>(3, 3) << 0, 1, 0, 1, -1, 1, 0, 1, 0);
            cv::morphologyEx(bin, bin, cv::MORPH_HITMISS, kernel);
            cv::cvtColor(bin, dst, cv::COLOR_GRAY2BGR);
        } else if (m_displayName.contains(QStringLiteral("Scharr"))) {
            cv::Mat gray, gx, gy, mag;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::Scharr(gray, gx, CV_32F, 1, 0);
            cv::Scharr(gray, gy, CV_32F, 0, 1);
            cv::magnitude(gx, gy, mag);
            cv::normalize(mag, mag, 0, 255, cv::NORM_MINMAX, CV_8U);
            cv::cvtColor(mag, dst, cv::COLOR_GRAY2BGR);
        } else if (m_displayName.contains(QStringLiteral("畸变校正"))) {
            cv::Mat K = (cv::Mat_<double>(3, 3) << src.cols, 0, src.cols / 2.0, 0, src.cols, src.rows / 2.0, 0, 0, 1);
            cv::Mat D = (cv::Mat_<double>(1, 5) << -0.12, 0.03, 0.0, 0.0, 0.0);
            cv::undistort(src, dst, K, D);
        } else if (m_displayName.contains(QStringLiteral("图像拼接"))) {
            auto second = imageInputAt(1);
            cv::Mat right = second ? QImageToMat(second->image()) : cv::Mat();
            if (right.empty()) {
                right = src.clone();
            }
            if (right.rows != src.rows) {
                cv::resize(right, right, cv::Size(static_cast<int>(right.cols * (src.rows / static_cast<double>(right.rows))), src.rows));
            }
            cv::hconcat(src, right, dst);
        } else if (m_displayName.contains(QStringLiteral("背景建模"))) {
            cv::Mat gray;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            if (m_background.empty()) {
                m_background = gray.clone();
            }
            cv::Mat diff, mask;
            cv::absdiff(gray, m_background, diff);
            cv::threshold(diff, mask, 24, 255, cv::THRESH_BINARY);
            cv::cvtColor(mask, dst, cv::COLOR_GRAY2BGR);
            cv::addWeighted(m_background, 0.95, gray, 0.05, 0.0, m_background);
        } else if (m_displayName.contains(QStringLiteral("Alpha"))) {
            auto second = imageInputAt(1);
            cv::Mat overlay = second ? QImageToMat(second->image()) : cv::Mat();
            if (overlay.empty()) {
                overlay = src.clone();
            }
            if (overlay.size() != src.size()) {
                cv::resize(overlay, overlay, src.size());
            }
            cv::addWeighted(src, 0.6, overlay, 0.4, 0.0, dst);
        } else if (m_displayName.contains(QStringLiteral("绘制文本"))) {
            QString text = QStringLiteral("Result");
            QColor drawColor = QColor(0, 255, 255);
            if (auto v = variantInputAt(0)) {
                text = v->toString();
            }
            drawColor = resolveColorInput(1, drawColor);
            cv::putText(dst,
                        text.toStdString(),
                        cv::Point(16, 32),
                        cv::FONT_HERSHEY_SIMPLEX,
                        0.8,
                        cv::Scalar(drawColor.blue(), drawColor.green(), drawColor.red()),
                        2,
                        cv::LINE_AA);
        } else if (m_displayName.contains(QStringLiteral("绘制点集"))) {
            QList<QPoint> points;
            const QColor drawColor = resolveColorInput(0, QColor(0, 0, 255));
            if (m_inPoints) {
                points = m_inPoints->points();
            } else if (m_inRects) {
                for (const QRect& r : m_inRects->rects()) {
                    points.append(r.center());
                }
            }
            for (const QPoint& p : points) {
                cv::circle(dst,
                           cv::Point(p.x(), p.y()),
                           3,
                           cv::Scalar(drawColor.blue(), drawColor.green(), drawColor.red()),
                           -1,
                           cv::LINE_AA);
            }
        } else if (m_displayName.contains(QStringLiteral("帧率转换"))) {
            if (++m_frameCounter % 2 == 0) {
                dst = src.clone();
            } else {
                cv::GaussianBlur(src, dst, cv::Size(3, 3), 0.0);
            }
        }

        m_outImage = std::make_shared<ImageData>(MatToQImage(dst));
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("状态：图像已更新"));
    }

    void processRectsOutput()
    {
        QList<QRect> rects;
        if (m_displayName.contains(QStringLiteral("点集转矩形"))) {
            int half = 5;
            if (auto v = variantInputAt(0)) {
                half = std::clamp(v->variant().toInt(), 1, 100);
            }
            if (m_inPoints) {
                for (const QPoint& p : m_inPoints->points()) {
                    rects.append(QRect(p.x() - half, p.y() - half, half * 2, half * 2));
                }
            }
        } else if (m_inRects) {
            rects = m_inRects->rects();
        } else if (m_inPoints && !m_inPoints->points().isEmpty()) {
            for (const QPoint& p : m_inPoints->points()) {
                rects.append(QRect(p.x() - 5, p.y() - 5, 10, 10));
            }
        } else {
            cv::Mat src = inputImageOrDefault();
            cv::Mat gray;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);

            if (m_displayName.contains(QStringLiteral("圆检测"))) {
                std::vector<cv::Vec3f> circles;
                cv::HoughCircles(gray, circles, cv::HOUGH_GRADIENT, 1.0, 20.0, 120.0, 20.0, 3, 120);
                for (const auto& c : circles) {
                    const int r = static_cast<int>(c[2]);
                    rects.append(QRect(static_cast<int>(c[0]) - r,
                                       static_cast<int>(c[1]) - r,
                                       r * 2,
                                       r * 2));
                    if (rects.size() >= 32) break;
                }
            } else if (m_displayName.contains(QStringLiteral("斑点检测"))) {
                cv::SimpleBlobDetector::Params params;
                params.filterByArea = true;
                params.minArea = 20.0f;
                params.maxArea = 10000.0f;
                auto detector = cv::SimpleBlobDetector::create(params);
                std::vector<cv::KeyPoint> kps;
                detector->detect(gray, kps);
                for (const auto& kp : kps) {
                    const int size = std::max(4, static_cast<int>(kp.size));
                    rects.append(QRect(static_cast<int>(kp.pt.x) - size / 2,
                                       static_cast<int>(kp.pt.y) - size / 2,
                                       size,
                                       size));
                }
            } else if (m_displayName.contains(QStringLiteral("特征匹配"))) {
                auto second = imageInputAt(1);
                cv::Mat right = second ? QImageToMat(second->image()) : cv::Mat();
                if (right.empty()) {
                    right = src.clone();
                }
                cv::Mat g2;
                if (right.channels() == 1) g2 = right; else cv::cvtColor(right, g2, cv::COLOR_BGR2GRAY);
                auto orb = cv::ORB::create(500);
                std::vector<cv::KeyPoint> k1, k2;
                cv::Mat d1, d2;
                orb->detectAndCompute(gray, cv::noArray(), k1, d1);
                orb->detectAndCompute(g2, cv::noArray(), k2, d2);
                if (!d1.empty() && !d2.empty()) {
                    cv::BFMatcher matcher(cv::NORM_HAMMING, true);
                    std::vector<cv::DMatch> matches;
                    matcher.match(d1, d2, matches);
                    std::sort(matches.begin(), matches.end(), [](const cv::DMatch& a, const cv::DMatch& b) {
                        return a.distance < b.distance;
                    });
                    const int keep = std::min<int>(30, matches.size());
                    for (int i = 0; i < keep; ++i) {
                        const cv::Point2f p = k1[matches[i].queryIdx].pt;
                        rects.append(QRect(static_cast<int>(p.x) - 4, static_cast<int>(p.y) - 4, 8, 8));
                    }
                }
            } else if (m_displayName.contains(QStringLiteral("条码检测"))) {
                cv::QRCodeDetector qr;
                std::vector<cv::Point> points;
                qr.detect(gray, points);
                if (points.size() == 4) {
                    const cv::Rect box = cv::boundingRect(points);
                    rects.append(QRect(box.x, box.y, box.width, box.height));
                }
            } else if (m_displayName.contains(QStringLiteral("多模板匹配"))) {
                auto second = imageInputAt(1);
                cv::Mat templ = second ? QImageToMat(second->image()) : cv::Mat();
                if (templ.empty()) {
                    const int tw = std::max(16, src.cols / 5);
                    const int th = std::max(16, src.rows / 5);
                    templ = src(cv::Rect(src.cols / 3, src.rows / 3, tw, th)).clone();
                }
                if (templ.cols < src.cols && templ.rows < src.rows) {
                    cv::Mat result;
                    cv::matchTemplate(src, templ, result, cv::TM_CCOEFF_NORMED);
                    cv::Mat mask;
                    cv::threshold(result, mask, 0.72, 1.0, cv::THRESH_BINARY);
                    for (int y = 0; y < mask.rows; ++y) {
                        for (int x = 0; x < mask.cols; ++x) {
                            if (mask.at<float>(y, x) > 0.5f) {
                                rects.append(QRect(x, y, templ.cols, templ.rows));
                                if (rects.size() >= 24) break;
                            }
                        }
                        if (rects.size() >= 24) break;
                    }
                }
            } else {
                cv::Mat bin;
                cv::threshold(gray, bin, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
                std::vector<std::vector<cv::Point>> contours;
                cv::findContours(bin, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
                for (const auto& contour : contours) {
                    cv::Rect box = cv::boundingRect(contour);
                    if (box.area() < 64) continue;
                    rects.append(QRect(box.x, box.y, box.width, box.height));
                    if (rects.size() >= 20) break;
                }
            }
            if (rects.isEmpty()) {
                rects.append(QRect(src.cols / 4, src.rows / 4, src.cols / 2, src.rows / 2));
            }
        }
        m_outRects = std::make_shared<RectsData>(rects);
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("状态：输出 %1 个矩形").arg(rects.size()));
    }

    void processPointsOutput()
    {
        QList<QPoint> points;
        if (m_displayName.contains(QStringLiteral("矩形转点集"))) {
            if (m_inRects) {
                for (const QRect& r : m_inRects->rects()) {
                    points.append(r.center());
                }
            }
        } else if (m_displayName.contains(QStringLiteral("人脸关键点"))) {
            QList<QRect> faces;
            if (m_inRects && !m_inRects->rects().isEmpty()) {
                faces = m_inRects->rects();
            } else {
                cv::Mat src = inputImageOrDefault();
                if (!src.empty()) {
                    faces.append(QRect(src.cols / 4, src.rows / 4, src.cols / 2, src.rows / 2));
                }
            }

            for (const QRect& face : faces) {
                if (face.width() <= 0 || face.height() <= 0) {
                    continue;
                }
                const int leftEyeX = face.x() + static_cast<int>(face.width() * 0.32);
                const int rightEyeX = face.x() + static_cast<int>(face.width() * 0.68);
                const int eyeY = face.y() + static_cast<int>(face.height() * 0.38);
                const int noseX = face.x() + face.width() / 2;
                const int noseY = face.y() + static_cast<int>(face.height() * 0.58);
                const int mouthY = face.y() + static_cast<int>(face.height() * 0.76);
                points.append(QPoint(leftEyeX, eyeY));
                points.append(QPoint(rightEyeX, eyeY));
                points.append(QPoint(noseX, noseY));
                points.append(QPoint(face.x() + static_cast<int>(face.width() * 0.35), mouthY));
                points.append(QPoint(face.x() + static_cast<int>(face.width() * 0.65), mouthY));
            }
        } else if (m_inPoints) {
            points = m_inPoints->points();
        } else if (m_inRects && !m_inRects->rects().isEmpty()) {
            for (const QRect& r : m_inRects->rects()) {
                points.append(r.center());
            }
        } else {
            cv::Mat src = inputImageOrDefault();
            cv::Mat gray;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);

            std::vector<cv::Point2f> corners;
            cv::goodFeaturesToTrack(gray, corners, 40, 0.01, 8.0);
            for (const auto& c : corners) {
                points.append(QPoint(static_cast<int>(c.x), static_cast<int>(c.y)));
            }
        }

        m_outPoints = std::make_shared<PointsData>(points);
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("状态：输出 %1 个点").arg(points.size()));
    }

    void processFileOutput()
    {
        auto file = std::make_shared<FileData>();
        QVariant value = inVariantValue();
        QString payload;
        if (m_displayName.contains(QStringLiteral("流程收敛输出"))) {
            QVariantMap map;
            map.insert(QStringLiteral("time"), QDateTime::currentDateTime().toString(Qt::ISODate));
            map.insert(QStringLiteral("node"), m_displayName);
            map.insert(QStringLiteral("input"), value.toString());
            payload = QString::fromUtf8(QJsonDocument::fromVariant(map).toJson(QJsonDocument::Indented));
            if (!m_sinkOutputPath.isEmpty()) {
                QFile out(m_sinkOutputPath);
                if (out.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
                    out.write(payload.toUtf8());
                    out.close();
                }
            }
        } else if (m_displayName.contains(QStringLiteral("CSV"))) {
            payload += QStringLiteral("node,time,input\n");
            payload += QStringLiteral("%1,%2,%3\n")
                           .arg(m_displayName,
                                QDateTime::currentDateTime().toString(Qt::ISODate),
                                value.toString());
            if (m_inRects) {
                payload += QStringLiteral("rect_count,,%1\n").arg(m_inRects->rects().size());
            }
            if (m_inPoints) {
                payload += QStringLiteral("point_count,,%1\n").arg(m_inPoints->points().size());
            }
        } else {
            payload = QStringLiteral("node=%1\ntime=%2\ninput=%3\n")
                          .arg(m_displayName,
                               QDateTime::currentDateTime().toString(Qt::ISODate),
                               value.toString());
        }
        file->setData(payload.toUtf8());
        m_outFile = file;
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("状态：文件输出已生成"));
    }

    void processVariantOutput()
    {
        QVariant value = inVariantValue();

        if (m_displayName.contains(QStringLiteral("目录监听输入"))) {
            QString dirPath = m_folderPath.isEmpty() ? QDir::currentPath() : m_folderPath;
            QDir dir(dirPath);
            const QFileInfoList files = dir.entryInfoList(
                QStringList() << "*.png" << "*.jpg" << "*.bmp" << "*.jpeg",
                QDir::Files,
                QDir::Time);
            QVariantList paths;
            for (const QFileInfo& info : files) {
                paths.append(info.absoluteFilePath());
                if (paths.size() >= 50) break;
            }
            value = paths;
        } else if (m_displayName.contains(QStringLiteral("CSV 表格输入"))) {
            QString csvPath = m_csvPath;
            if (csvPath.isEmpty() && m_inFile) {
                csvPath = m_inFile->fileName();
            }
            if (csvPath.isEmpty()) {
                if (auto v = variantInputAt(0)) {
                    csvPath = v->toString();
                }
            }
            QVariantList rows;
            if (!csvPath.isEmpty() && QFile::exists(csvPath)) {
                QFile f(csvPath);
                if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    QTextStream in(&f);
                    while (!in.atEnd()) {
                        const QString line = in.readLine();
                        QVariantList cols;
                        const QStringList parts = line.split(',', Qt::KeepEmptyParts);
                        for (const QString& p : parts) cols.append(p.trimmed());
                        rows.append(cols);
                        if (rows.size() >= 200) break;
                    }
                }
            }
            if (rows.isEmpty()) {
                rows.append(QVariantList{QStringLiteral("col0"), QStringLiteral("col1")});
                rows.append(QVariantList{QStringLiteral("1"), QStringLiteral("demo")});
            }
            m_csvSummary = QStringLiteral("rows=%1, path=%2").arg(rows.size()).arg(csvPath);
            value = rows;
        } else if (m_displayName.contains(QStringLiteral("PLC 寄存器输入"))) {
            QVariantMap regs;
            QVariantList arr;
            const QString base = m_plcBaseAddress.isEmpty() ? QStringLiteral("D100") : m_plcBaseAddress;
            int start = 100;
            if (base.size() > 1) {
                bool ok = false;
                const int parsed = base.mid(1).toInt(&ok);
                if (ok) start = parsed;
            }
            const QChar prefix = base.isEmpty() ? QChar('D') : base.at(0);
            for (int i = 0; i < m_plcRegisterCount; ++i) {
                const int v = (start + i) * 3 % 1024;
                const QString key = QStringLiteral("%1%2").arg(prefix).arg(start + i);
                regs.insert(key, v);
                arr.append(v);
            }
            regs.insert(QStringLiteral("timestamp"), QDateTime::currentDateTime().toString(Qt::ISODate));
            m_plcArrayOutput = arr;
            value = regs;
        } else if (m_displayName.contains(QStringLiteral("报警输出"))) {
            const double src = value.toDouble();
            bool active = src >= m_alarmThreshold;
            if (m_alarmInvert) {
                active = !active;
            }
            QVariantMap alarm;
            alarm.insert(QStringLiteral("active"), active);
            alarm.insert(QStringLiteral("message"),
                         active ? QStringLiteral("ALARM") : QStringLiteral("OK"));
            alarm.insert(QStringLiteral("time"), QDateTime::currentDateTime().toString(Qt::ISODate));
            alarm.insert(QStringLiteral("threshold"), m_alarmThreshold);
            alarm.insert(QStringLiteral("input"), src);
            value = alarm;
        } else if (m_displayName.contains(QStringLiteral("多路分支"))) {
            const int route = std::abs(value.toInt()) % 3;
            value = route;
        } else if (m_displayName.contains(QStringLiteral("延时节点"))) {
            int ms = 10;
            if (auto v = variantInputAt(1)) {
                ms = std::clamp(v->variant().toInt(), 1, 100);
            }
            QThread::msleep(static_cast<unsigned long>(ms));
        } else if (m_displayName.contains(QStringLiteral("重试节点"))) {
            int retry = 1;
            if (auto v = variantInputAt(1)) {
                retry = std::clamp(v->variant().toInt(), 1, 5);
            }
            QVariantMap map;
            map.insert(QStringLiteral("value"), value);
            map.insert(QStringLiteral("retry"), retry);
            map.insert(QStringLiteral("success"), true);
            value = map;
        } else if (m_displayName.contains(QStringLiteral("批量推理"))) {
            QVariantMap out;
            out.insert(QStringLiteral("batch_size"), value.toList().size());
            out.insert(QStringLiteral("status"), QStringLiteral("done"));
            value = out;
        } else if (m_displayName.contains(QStringLiteral("分类后处理"))) {
            QVariantMap out;
            out.insert(QStringLiteral("label"), QStringLiteral("class_A"));
            out.insert(QStringLiteral("score"), 0.91);
            value = out;
        } else if (m_displayName.contains(QStringLiteral("特征向量提取"))) {
            QVariantList emb;
            emb.reserve(128);
            for (int i = 0; i < 128; ++i) {
                emb.append(QRandomGenerator::global()->generateDouble());
            }
            value = emb;
        } else if (m_displayName.contains(QStringLiteral("版面分析 OCR"))) {
            QVariantList blocks;
            blocks.append(QStringLiteral("Block-1: OCR text region"));
            blocks.append(QStringLiteral("Block-2: Title region"));
            value = blocks;
        } else if (m_displayName.contains(QStringLiteral("连通域统计"))) {
            cv::Mat src = inputImageOrDefault();
            cv::Mat gray, bin, labels, stats, centroids;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::threshold(gray, bin, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
            const int n = cv::connectedComponentsWithStats(bin, labels, stats, centroids, 8, CV_32S);
            cv::Mat labelVis = cv::Mat::zeros(labels.size(), CV_8UC3);
            for (int y = 0; y < labels.rows; ++y) {
                for (int x = 0; x < labels.cols; ++x) {
                    const int id = labels.at<int>(y, x);
                    if (id <= 0) continue;
                    const uchar r = static_cast<uchar>((id * 37) % 255);
                    const uchar g = static_cast<uchar>((id * 73) % 255);
                    const uchar b = static_cast<uchar>((id * 19) % 255);
                    labelVis.at<cv::Vec3b>(y, x) = cv::Vec3b(b, g, r);
                }
            }
            m_outImage = std::make_shared<ImageData>(MatToQImage(labelVis));
            QVariantList comps;
            for (int i = 1; i < n; ++i) {
                QVariantMap c;
                c.insert(QStringLiteral("x"), stats.at<int>(i, cv::CC_STAT_LEFT));
                c.insert(QStringLiteral("y"), stats.at<int>(i, cv::CC_STAT_TOP));
                c.insert(QStringLiteral("w"), stats.at<int>(i, cv::CC_STAT_WIDTH));
                c.insert(QStringLiteral("h"), stats.at<int>(i, cv::CC_STAT_HEIGHT));
                c.insert(QStringLiteral("area"), stats.at<int>(i, cv::CC_STAT_AREA));
                comps.append(c);
                if (comps.size() >= 50) break;
            }
            value = comps;
        } else if (m_displayName.contains(QStringLiteral("积分图"))) {
            cv::Mat src = inputImageOrDefault();
            cv::Mat gray, integ;
            if (src.channels() == 1) gray = src; else cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            cv::integral(gray, integ, CV_32S);
            cv::Mat normalized;
            cv::normalize(integ, normalized, 0, 255, cv::NORM_MINMAX, CV_8U);
            m_outImage = std::make_shared<ImageData>(MatToQImage(normalized));
            value = QStringLiteral("integral-ready");
        } else if (m_displayName.contains(QStringLiteral("范围裁剪"))) {
            const double v = value.toDouble();
            value = std::clamp(v, 0.0, 100.0);
        } else if (m_displayName.contains(QStringLiteral("绝对值"))) {
            value = std::abs(value.toDouble());
        } else if (m_displayName.contains(QStringLiteral("随机数"))) {
            value = QRandomGenerator::global()->generateDouble();
        } else if (m_displayName.contains(QStringLiteral("数值判定桥"))) {
            value = value.toDouble() >= 0.5;
        } else if (m_displayName.contains(QStringLiteral("时间变量"))) {
            if (m_timeModeDelay && m_timeDelayMs > 0) {
                QThread::msleep(static_cast<unsigned long>(m_timeDelayMs));
            }
            value = QDateTime::currentDateTime().toString(Qt::ISODateWithMs);
            if (m_timeModeDelay) {
                value = QStringLiteral("delay(%1ms): %2")
                            .arg(m_timeDelayMs)
                            .arg(value.toString());
            }
        } else if (m_displayName.contains(QStringLiteral("枚举变量"))) {
            if (m_enumOptions.isEmpty()) {
                m_enumOptions = {QStringLiteral("OK"), QStringLiteral("NG")};
            }
            const int index = m_enumOptions.isEmpty() ? 0 : (m_enumIndex % m_enumOptions.size());
            m_enumSelectedText = m_enumOptions.at(index);
            value = index;
        } else if (m_displayName.contains(QStringLiteral("范围变量"))) {
            QVariantMap range;
            range.insert(QStringLiteral("min"), m_rangeMin);
            range.insert(QStringLiteral("max"), m_rangeMax);
            range.insert(QStringLiteral("span"), m_rangeMax - m_rangeMin);
            value = range;
        } else if (m_displayName.contains(QStringLiteral("JSON 变量"))) {
            if (!m_jsonText.trimmed().isEmpty()) {
                QJsonParseError err;
                const QJsonDocument doc = QJsonDocument::fromJson(m_jsonText.toUtf8(), &err);
                if (err.error == QJsonParseError::NoError) {
                    value = doc.toVariant();
                } else {
                    QVariantMap map;
                    map.insert(QStringLiteral("error"), err.errorString());
                    map.insert(QStringLiteral("raw"), m_jsonText);
                    value = map;
                }
            } else if (!value.isValid()) {
                QJsonObject obj;
                obj.insert(QStringLiteral("node"), m_displayName);
                obj.insert(QStringLiteral("timestamp"),
                           QDateTime::currentDateTime().toString(Qt::ISODate));
                value = QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));
            }
        } else if (!value.isValid()) {
            value = QStringLiteral("%1 ready").arg(m_displayName);
        }

        m_outVariant = std::make_shared<VariantData>(value);
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("状态：输出值 %1").arg(value.toString()));
    }

    void process()
    {
        m_outVariant.reset();
        m_outImage.reset();
        m_outRects.reset();
        m_outPoints.reset();
        m_outFile.reset();

        const DataKind primaryOutKind
            = m_outPortKinds.isEmpty() ? DataKind::Variant : m_outPortKinds.front();

        if (m_displayName.contains(QStringLiteral("版面分析 OCR"))) {
            processRectsOutput();
            processVariantOutput();
            return;
        }
        if (m_displayName.contains(QStringLiteral("连通域统计"))) {
            processVariantOutput();
            return;
        }

        switch (primaryOutKind) {
            case DataKind::Image:
                processImageOutput();
                break;
            case DataKind::Rects:
                processRectsOutput();
                break;
            case DataKind::Points:
                processPointsOutput();
                break;
            case DataKind::File:
                processFileOutput();
                break;
            case DataKind::Variant:
            default:
                processVariantOutput();
                break;
        }
    }

private:
    QString m_displayName;
    QString m_inputType;
    QString m_outputType;
    QString m_description;
    QVector<DataKind> m_inPortKinds;
    QVector<DataKind> m_outPortKinds;
    QVector<std::shared_ptr<QtNodes::NodeData>> m_inputPorts;

    std::shared_ptr<VariantData> m_inVariant;
    std::shared_ptr<ImageData> m_inImage;
    std::shared_ptr<RectsData> m_inRects;
    std::shared_ptr<PointsData> m_inPoints;
    std::shared_ptr<FileData> m_inFile;

    std::shared_ptr<VariantData> m_outVariant;
    std::shared_ptr<ImageData> m_outImage;
    std::shared_ptr<RectsData> m_outRects;
    std::shared_ptr<PointsData> m_outPoints;
    std::shared_ptr<FileData> m_outFile;

    QWidget* m_widget = nullptr;
    QLabel* m_statusLabel = nullptr;
    cv::Mat m_background;
    int m_frameCounter = 0;
    QString m_folderPath = QDir::currentPath();
    QString m_lastFolderFilePath;
    QString m_csvPath;
    QString m_csvSummary;
    QString m_plcBaseAddress = QStringLiteral("D100");
    int m_plcRegisterCount = 8;
    QVariantList m_plcArrayOutput;
    double m_alarmThreshold = 0.5;
    bool m_alarmInvert = false;
    QStringList m_enumOptions = {QStringLiteral("OK"), QStringLiteral("NG"), QStringLiteral("RETRY")};
    int m_enumIndex = 0;
    QString m_enumSelectedText = QStringLiteral("OK");
    double m_rangeMin = 0.0;
    double m_rangeMax = 1.0;
    QString m_jsonText;
    bool m_timeModeDelay = false;
    int m_timeDelayMs = 100;
    QString m_sinkOutputPath;
};

#define DECLARE_PLANNED_PLACEHOLDER_MODEL(                                                       \
    ClassName, DisplayName, InputType, OutputType, Description)                                  \
    class ClassName final : public PlannedPlaceholderBaseModel {                                  \
    public:                                                                                       \
        ClassName()                                                                               \
            : PlannedPlaceholderBaseModel(QStringLiteral(DisplayName),                            \
                                          QStringLiteral(InputType),                              \
                                          QStringLiteral(OutputType),                             \
                                          QStringLiteral(Description))                            \
        {                                                                                         \
        }                                                                                         \
    };

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VideoSourceInputPlaceholderModel,
    "视频源输入",
    "文件",
    "视频流/图像",
    "计划节点：需要补充视频解码与帧读取逻辑。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ScreenSourceCapturePlaceholderModel,
    "屏幕源捕获",
    "无/屏幕选择",
    "图像/视频流",
    "计划节点：建议后续接入 DXGI 或平台捕获接口。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ResultExportPlaceholderModel,
    "结果导出",
    "图像/视频流/文本",
    "文件",
    "计划节点：需要补充统一导出器。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ScalarVariablePlaceholderModel,
    "标量变量",
    "数值",
    "数值",
    "计划节点：用于统一阈值/超参数管理。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    StringVariablePlaceholderModel,
    "字符串变量",
    "字符串",
    "字符串",
    "计划节点：用于标签与路径复用。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SubflowEntryPlaceholderModel,
    "子流程入口",
    "任意",
    "任意",
    "计划节点：函数体输入端口定义。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SubflowExitPlaceholderModel,
    "子流程出口",
    "任意",
    "任意",
    "计划节点：函数体输出端口定义。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CallSubflowPlaceholderModel,
    "调用函数体",
    "任意",
    "任意",
    "计划节点：调用已封装子流程。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ConditionalBranchPlaceholderModel,
    "条件分支",
    "布尔/数值",
    "多路输出",
    "计划节点：流程控制分流。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    LoopNodePlaceholderModel,
    "循环节点",
    "任意",
    "任意",
    "计划节点：流程循环与迭代。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RotateTransformPlaceholderModel,
    "旋转变换",
    "图像/角度",
    "图像",
    "计划节点：图像旋转与插值策略。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PerspectiveTransformPlaceholderModel,
    "透视变换",
    "图像/点集",
    "图像",
    "计划节点：四点透视矫正。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ColorThresholdSegmentationPlaceholderModel,
    "颜色阈值分割",
    "图像/阈值",
    "图像",
    "计划节点：HSV/颜色区间分割。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    GammaCorrectionPlaceholderModel,
    "伽马校正",
    "图像/数值",
    "图像",
    "计划节点：亮度与对比增强。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ErodePlaceholderModel,
    "腐蚀",
    "图像/核参数",
    "图像",
    "计划节点：形态学腐蚀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DilatePlaceholderModel,
    "膨胀",
    "图像/核参数",
    "图像",
    "计划节点：形态学膨胀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MorphOpenPlaceholderModel,
    "开运算",
    "图像/核参数",
    "图像",
    "计划节点：先腐蚀后膨胀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MorphClosePlaceholderModel,
    "闭运算",
    "图像/核参数",
    "图像",
    "计划节点：先膨胀后腐蚀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MorphGradientPlaceholderModel,
    "形态学梯度",
    "图像/核参数",
    "图像",
    "计划节点：形态学边缘增强。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CornerDetectionPlaceholderModel,
    "角点检测",
    "图像/参数",
    "点集合",
    "计划节点：Harris/FAST 检测。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ContourExtractionPlaceholderModel,
    "轮廓提取",
    "图像",
    "轮廓集合",
    "计划节点：轮廓查找与层级输出。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    KeypointDescriptorPlaceholderModel,
    "关键点描述子",
    "图像",
    "特征向量",
    "计划节点：ORB/SIFT 等。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ModelLoadPlaceholderModel,
    "模型加载",
    "文件",
    "模型",
    "计划节点：ONNX/IR 模型载入。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ImagePreprocessPlaceholderModel,
    "图像预处理",
    "图像/参数",
    "张量",
    "计划节点：Resize/Normalize/Pad。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    InferenceExecutePlaceholderModel,
    "推理执行",
    "张量/模型",
    "张量",
    "计划节点：执行神经网络前向推理。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PostprocessPlaceholderModel,
    "后处理",
    "张量",
    "矩形集合/标签",
    "计划节点：NMS 与阈值筛选。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SegmentationInferencePlaceholderModel,
    "分割推理",
    "图像/模型",
    "掩膜图像",
    "计划节点：语义/实例分割。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DrawRectArrayPlaceholderModel,
    "绘制矩形（数组）",
    "图像/数组",
    "图像",
    "计划节点：数组/多边形绘制。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VideoDecodePlaceholderModel,
    "视频解码",
    "文件",
    "视频流",
    "计划节点：视频文件解码。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VideoEncodeOutputPlaceholderModel,
    "视频编码输出",
    "图像序列",
    "文件",
    "计划节点：视频编码与导出。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CameraCapturePlaceholderModel,
    "摄像头采集",
    "无/设备参数",
    "图像",
    "规划别名：当前对应输入源中的摄像头输入能力。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    LogicComparePlaceholderModel,
    "逻辑比较",
    "数值/字符串",
    "布尔",
    "计划节点：比较大小和相等性。")

// 扩容节点：输入源
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    FolderWatchInputPlaceholderModel,
    "目录监听输入",
    "目录",
    "图像/文件",
    "扩容节点：持续监听目录新增文件并输出。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CsvTableInputPlaceholderModel,
    "CSV 表格输入",
    "CSV 文件",
    "数组/字符串",
    "扩容节点：读取表格行列数据。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PlcRegisterInputPlaceholderModel,
    "PLC 寄存器输入",
    "设备地址",
    "数值/数组",
    "扩容节点：工业设备寄存器采样输入。")

// 扩容节点：输出源
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    AlarmOutputPlaceholderModel,
    "报警输出",
    "布尔/字符串",
    "布尔/字符串",
    "扩容节点：触发声光/日志报警。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CsvReportOutputPlaceholderModel,
    "CSV 报表输出",
    "数组/文本",
    "文件",
    "扩容节点：导出检测报表。")

// 扩容节点：变量输入
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DateTimeVariablePlaceholderModel,
    "时间变量",
    "时间",
    "时间",
    "扩容节点：统一时间戳变量。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    EnumVariablePlaceholderModel,
    "枚举变量",
    "字符串/数值",
    "字符串/数值",
    "扩容节点：配置可选状态值。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    JsonVariablePlaceholderModel,
    "JSON 变量",
    "JSON 字符串",
    "对象",
    "扩容节点：结构化配置透传。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RangeVariablePlaceholderModel,
    "范围变量",
    "最小值/最大值",
    "数值范围",
    "扩容节点：阈值区间参数。")

// 扩容节点：函数体
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SwitchBranchPlaceholderModel,
    "多路分支",
    "枚举/数值",
    "多路输出",
    "扩容节点：多条件路由控制。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DelayNodePlaceholderModel,
    "延时节点",
    "任意/时间",
    "任意",
    "扩容节点：流程延时与节拍控制。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RetryNodePlaceholderModel,
    "重试节点",
    "任意/次数",
    "任意",
    "扩容节点：失败自动重试流程。")

// 扩容节点：图像转换
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    AffineTransformPlaceholderModel,
    "仿射变换",
    "图像/矩阵",
    "图像",
    "扩容节点：仿射矫正。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    FlipTransformPlaceholderModel,
    "翻转变换",
    "图像/方向",
    "图像",
    "扩容节点：水平/垂直镜像。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CenterCropPlaceholderModel,
    "中心裁剪",
    "图像/尺寸",
    "图像",
    "扩容节点：按中心窗口裁剪。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RemapUndistortPlaceholderModel,
    "畸变校正",
    "图像/标定参数",
    "图像",
    "扩容节点：镜头畸变矫正。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ImageStitchPlaceholderModel,
    "图像拼接",
    "图像序列",
    "图像",
    "扩容节点：多图拼接输出。")

// 扩容节点：颜色操作
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    WhiteBalancePlaceholderModel,
    "白平衡校正",
    "图像",
    "图像",
    "扩容节点：色偏校正。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ClahePlaceholderModel,
    "CLAHE 增强",
    "图像",
    "图像",
    "扩容节点：局部对比度增强。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ColorConstancyPlaceholderModel,
    "颜色恒常化",
    "图像",
    "图像",
    "扩容节点：光照归一化处理。")

// 扩容节点：形态学操作
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    TopHatPlaceholderModel,
    "顶帽变换",
    "图像/核参数",
    "图像",
    "扩容节点：小亮区域增强。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    BlackHatPlaceholderModel,
    "黑帽变换",
    "图像/核参数",
    "图像",
    "扩容节点：小暗区域增强。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    HitMissPlaceholderModel,
    "击中击不中",
    "二值图像/结构元",
    "图像",
    "扩容节点：形态学模式匹配。")

// 扩容节点：特征检测
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    BlobDetectPlaceholderModel,
    "斑点检测",
    "图像/参数",
    "点集合",
    "扩容节点：连通斑点检测。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CircleHoughPlaceholderModel,
    "圆检测",
    "图像/参数",
    "圆集合",
    "扩容节点：霍夫圆检测。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    FeatureMatchPlaceholderModel,
    "特征匹配",
    "图像对/特征",
    "匹配结果",
    "扩容节点：关键点匹配。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    BarcodeDetectPlaceholderModel,
    "条码检测",
    "图像",
    "矩形集合/文本",
    "扩容节点：条码/二维码定位。")

// 扩容节点：神经网络
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    BatchInferPlaceholderModel,
    "批量推理",
    "张量批次/模型",
    "张量批次",
    "扩容节点：批处理推理执行。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ClassifyPostprocessPlaceholderModel,
    "分类后处理",
    "张量",
    "标签/分数",
    "扩容节点：TopK 分类解析。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    EmbeddingExtractPlaceholderModel,
    "特征向量提取",
    "图像/模型",
    "向量",
    "扩容节点：ReID/检索特征输出。")

// 扩容节点：图像绘制与几何
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DrawTextPlaceholderModel,
    "绘制文本",
    "图像/文本/点",
    "图像",
    "扩容节点：结果文字叠加。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DrawPointsPlaceholderModel,
    "绘制点集",
    "图像/点集合",
    "图像",
    "扩容节点：关键点绘制。")

// 扩容节点：视频处理
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    FrameRateConvertPlaceholderModel,
    "帧率转换",
    "视频流/FPS",
    "视频流",
    "扩容节点：视频抽帧/补帧。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    BackgroundSubtractPlaceholderModel,
    "背景建模",
    "视频流",
    "前景掩膜",
    "扩容节点：运动目标分离。")

// 扩容节点：常量与基础运算
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ClampValuePlaceholderModel,
    "范围裁剪",
    "数值/上下限",
    "数值",
    "扩容节点：数值限幅处理。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    AbsValuePlaceholderModel,
    "绝对值",
    "数值",
    "数值",
    "扩容节点：绝对值运算。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RandomValuePlaceholderModel,
    "随机数",
    "范围/种子",
    "数值",
    "扩容节点：随机采样参数。")

// 扩容节点：人脸与姿态检测 / OCR / 模板匹配
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    FaceLandmarkPlaceholderModel,
    "人脸关键点",
    "图像/人脸框",
    "点集合",
    "扩容节点：输出人脸关键点。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    OcrLayoutPlaceholderModel,
    "版面分析 OCR",
    "图像",
    "文本块/框",
    "扩容节点：文档布局识别。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MultiTemplateMatchPlaceholderModel,
    "多模板匹配",
    "图像/模板数组",
    "矩形集合/分数",
    "扩容节点：多模板并行匹配。")

// 扩容节点：边缘增强与测量
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ScharrPlaceholderModel,
    "Scharr 算子",
    "图像",
    "图像",
    "扩容节点：高精度梯度边缘。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    IntegralImagePlaceholderModel,
    "积分图",
    "图像",
    "积分图",
    "扩容节点：快速区域统计。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ConnectedComponentsPlaceholderModel,
    "连通域统计",
    "二值图像",
    "标签图/统计",
    "扩容节点：连通域面积和包围盒统计。")

// 扩容节点：图像合成
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    AlphaBlendPlaceholderModel,
    "Alpha 混合",
    "图像A/图像B/Alpha",
    "图像",
    "扩容节点：透明度融合。")

// I/O 闭环桥接扩展
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RectsToPointsBridgePlaceholderModel,
    "矩形转点集",
    "矩形集合",
    "点集合",
    "闭环桥接：将检测框中心转换为点集合。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PointsToRectsBridgePlaceholderModel,
    "点集转矩形",
    "点集合",
    "矩形集合",
    "闭环桥接：将点集扩展为小矩形区域。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VariantDecisionBridgePlaceholderModel,
    "数值判定桥",
    "数值/范围",
    "布尔/字符串",
    "闭环桥接：输出判定布尔与描述文本。")
DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PipelineSinkBridgePlaceholderModel,
    "流程收敛输出",
    "任意/字符串",
    "文件",
    "闭环桥接：将流程末端结果固化为文件输出。")

#undef DECLARE_PLANNED_PLACEHOLDER_MODEL
