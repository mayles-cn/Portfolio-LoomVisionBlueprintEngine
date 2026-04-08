#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include <QtCore/QJsonObject>

#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/RectsData.h"
#include "Nodes/Data/VariantData.h"

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QSpinBox;

// 模板匹配节点 —— 支持 6 种匹配方法 + 多结果检测（NMS）
class TemplateMatchModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    TemplateMatchModel();
    ~TemplateMatchModel() override = default;

    QString caption() const override { return QStringLiteral("模板匹配"); }
    QString name() const override { return QStringLiteral("模板匹配"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private:
    struct MatchResult {
        QImage annotated;       // 标注了匹配结果的图像
        QList<QRect> matches;   // 所有匹配区域
        double bestScore = 0.0; // 最佳匹配分数
    };

    static MatchResult processImage(const QImage& source, const QImage& tmpl,
                                    int method, double threshold, int maxResults);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QComboBox* m_methodCombo = nullptr;
    QDoubleSpinBox* m_threshSpin = nullptr;
    QSpinBox* m_maxResultsSpin = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inSource;
    std::weak_ptr<ImageData> m_inTemplate;
    QImage m_pendingSource;
    QImage m_pendingTemplate;

    int m_method = 5;           // TM_CCOEFF_NORMED (默认)
    double m_threshold = 0.8;
    int m_maxResults = 10;

    std::shared_ptr<ImageData> m_outAnnotated;
    std::shared_ptr<RectsData> m_outRects;
    std::shared_ptr<VariantData> m_outScore;

    QFutureWatcher<MatchResult> m_watcher;
};
