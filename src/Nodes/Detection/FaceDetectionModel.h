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

// 人脸检测节点 —— 使用 OpenCV Haar 级联分类器，支持关键点绘制
class FaceDetectionModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    FaceDetectionModel();
    ~FaceDetectionModel() override = default;

    QString caption() const override { return QStringLiteral("人脸检测"); }
    QString name() const override { return QStringLiteral("人脸检测"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;

private:
    struct DetectResult {
        QImage annotated;   // 绘制了人脸框和关键点的图
        QVector<QRect> faces;
    };

    static DetectResult processImage(const QImage& image,
                                     double scaleFactor,
                                     int minNeighbors,
                                     QSize minSize,
                                     bool drawLandmarks);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QDoubleSpinBox* m_scaleSpin = nullptr;
    QSpinBox* m_neighborsSpin = nullptr;
    QSpinBox* m_minWSpin = nullptr;
    QSpinBox* m_minHSpin = nullptr;
    QCheckBox* m_landmarksCheck = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    QImage m_pending;

    double m_scaleFactor = 1.1;
    int m_minNeighbors = 3;
    QSize m_minSize{24, 24};
    bool m_drawLandmarks = true;

    std::shared_ptr<ImageData> m_outAnnotated;
    std::shared_ptr<RectsData> m_outRects;

    QFutureWatcher<DetectResult> m_watcher;
};
