#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/VariantData.h"

class QLabel;

// 图像统计：均值 / 标准差
class MeanStdDevModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    MeanStdDevModel();
    ~MeanStdDevModel() override = default;

    QString caption() const override { return QStringLiteral("均值/标准差"); }
    QString name() const override { return QStringLiteral("均值/标准差"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    struct StatResult { double mean = 0.0; double stddev = 0.0; };
    static StatResult processImage(const QImage& image);

private slots:
    void processFinished();

private:
    QWidget* m_widget = nullptr;
    QLabel* m_meanLabel = nullptr;
    QLabel* m_stddevLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    std::shared_ptr<VariantData> m_outMean;
    std::shared_ptr<VariantData> m_outStdDev;

    QFutureWatcher<StatResult> m_watcher;
};
