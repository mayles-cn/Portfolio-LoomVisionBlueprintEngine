#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QComboBox;
class QLabel;
class QSpinBox;

// Sobel 边缘增强节点
class SobelModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    SobelModel();
    ~SobelModel() override = default;

    QString caption() const override { return QStringLiteral("Sobel 边缘"); }
    QString name() const override { return QStringLiteral("Sobel 边缘"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    static QImage processImage(const QImage& image, int dx, int dy, int ksize);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QSpinBox* m_dxSpin = nullptr;
    QSpinBox* m_dySpin = nullptr;
    QComboBox* m_ksizeCombo = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    QImage m_pending;
    int m_dx = 1, m_dy = 0, m_ksize = 3;

    std::shared_ptr<ImageData> m_outImage;
    QFutureWatcher<QImage> m_watcher;
};
