#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QLabel;
class QSpinBox;

// Laplacian 拉普拉斯边缘检测节点
class LaplacianModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    LaplacianModel();
    ~LaplacianModel() override = default;

    QString caption() const override { return QStringLiteral("Laplacian 边缘"); }
    QString name() const override { return QStringLiteral("Laplacian 边缘"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    static QImage processImage(const QImage& image, int ksize);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QSpinBox* m_ksizeSpin = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    QImage m_pending;
    int m_ksize = 3;

    std::shared_ptr<ImageData> m_outImage;
    QFutureWatcher<QImage> m_watcher;
};
