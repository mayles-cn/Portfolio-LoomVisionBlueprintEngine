#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QComboBox;
class QLabel;

// 距离变换节点
class DistanceTransformModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    DistanceTransformModel();
    ~DistanceTransformModel() override = default;

    QString caption() const override { return QStringLiteral("距离变换"); }
    QString name() const override { return QStringLiteral("距离变换"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    static QImage processImage(const QImage& image, int distType);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QComboBox* m_distTypeCombo = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    QImage m_pending;
    int m_distType = 1; // index into combo: 0=DIST_L1, 1=DIST_L2, 2=DIST_C

    std::shared_ptr<ImageData> m_outImage;
    QFutureWatcher<QImage> m_watcher;
};
