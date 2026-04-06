#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/PointData.h"
#include "Nodes/Data/VariantData.h"

class QLabel;

// 最小/最大像素值及位置节点
class MinMaxLocModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    MinMaxLocModel();
    ~MinMaxLocModel() override = default;

    QString caption() const override { return QStringLiteral("最值定位"); }
    QString name() const override { return QStringLiteral("最值定位"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    struct LocResult {
        double minVal = 0.0, maxVal = 0.0;
        QPoint minLoc, maxLoc;
    };
    static LocResult processImage(const QImage& image);

private slots:
    void processFinished();

private:
    QWidget* m_widget = nullptr;
    QLabel* m_infoLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage;
    std::shared_ptr<VariantData> m_outMinVal;
    std::shared_ptr<VariantData> m_outMaxVal;
    std::shared_ptr<VariantData> m_outMinLoc;
    std::shared_ptr<VariantData> m_outMaxLoc;

    QFutureWatcher<LocResult> m_watcher;
};
