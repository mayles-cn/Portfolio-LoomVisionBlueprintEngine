#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QLabel;
class QSpinBox;

// Scharr 边缘增强节点（固定 3×3 核）
class ScharrModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    ScharrModel();
    ~ScharrModel() override = default;

    QString caption() const override { return QStringLiteral("Scharr 边缘"); }
    QString name() const override { return QStringLiteral("Scharr 边缘"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    static QImage processImage(const QImage& image, int dx, int dy);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QSpinBox* m_dxSpin = nullptr;
    QSpinBox* m_dySpin = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    QImage m_pending;
    int m_dx = 1, m_dy = 0;

    std::shared_ptr<ImageData> m_outImage;
    QFutureWatcher<QImage> m_watcher;
};
