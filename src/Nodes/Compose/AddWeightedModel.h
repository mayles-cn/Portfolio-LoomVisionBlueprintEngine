#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QDoubleSpinBox;
class QLabel;

// 图像加权叠加节点 (addWeighted)
class AddWeightedModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    AddWeightedModel();
    ~AddWeightedModel() override = default;

    QString caption() const override { return QStringLiteral("加权叠加"); }
    QString name() const override { return QStringLiteral("加权叠加"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    static QImage processImage(const QImage& img1, const QImage& img2, double alpha, double beta, double gamma);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QDoubleSpinBox* m_alphaSpin = nullptr;
    QDoubleSpinBox* m_betaSpin = nullptr;
    QDoubleSpinBox* m_gammaSpin = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage1;
    std::weak_ptr<ImageData> m_inImage2;
    QImage m_pending1, m_pending2;

    double m_alpha = 0.5, m_beta = 0.5, m_gamma = 0.0;

    std::shared_ptr<ImageData> m_outImage;
    QFutureWatcher<QImage> m_watcher;
};
