#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include <QtCore/QJsonObject>

#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/VariantData.h"

class QCheckBox;
class QComboBox;
class QLabel;
class QSpinBox;
class QDoubleSpinBox;

// OCR 文字识别节点 —— 基于 OpenCV EAST 文本检测 + Tesseract-like 字符分析
// 实际使用 OpenCV 的文本检测方法（不依赖 Tesseract 库）
class OcrTextModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    OcrTextModel();
    ~OcrTextModel() override = default;

    QString caption() const override { return QStringLiteral("OCR 文字识别"); }
    QString name() const override { return QStringLiteral("OCR 文字识别"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private:
    struct OcrResult {
        QImage annotated;       // 标注了文本区域的图像
        QString text;           // 识别出的文字（联通分量分析）
        int regionCount = 0;    // 检测到的文本区域数
    };

    static OcrResult processImage(const QImage& image, int binaryThresh,
                                   int minArea, bool showRegions);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QSpinBox* m_threshSpin = nullptr;
    QSpinBox* m_minAreaSpin = nullptr;
    QCheckBox* m_showRegionsCheck = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    QImage m_pending;

    int m_binaryThresh = 128;
    int m_minArea = 100;
    bool m_showRegions = true;

    std::shared_ptr<ImageData> m_outAnnotated;
    std::shared_ptr<VariantData> m_outText;

    QFutureWatcher<OcrResult> m_watcher;
};
