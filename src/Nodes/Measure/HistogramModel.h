#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QLabel;

// 直方图可视化节点 —— 输出灰度直方图图像
class HistogramModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    HistogramModel();
    ~HistogramModel() override = default;

    QString caption() const override { return QStringLiteral("直方图"); }
    QString name() const override { return QStringLiteral("直方图"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override { return nullptr; }

private:
    static QImage processImage(const QImage& image);

private slots:
    void processFinished();

private:
    std::weak_ptr<ImageData> m_inImage;
    std::shared_ptr<ImageData> m_outHistogram;
    QFutureWatcher<QImage> m_watcher;
};
