#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>
#include "Nodes/Data/ImageData.h"

class QComboBox;
class QLabel;

// 按位运算节点 —— AND / OR / XOR / NOT
class BitwiseModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    BitwiseModel();
    ~BitwiseModel() override = default;

    QString caption() const override { return QStringLiteral("按位运算"); }
    QString name() const override { return QStringLiteral("按位运算"); }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;

private:
    static QImage processImage(const QImage& img1, const QImage& img2, int op);

private slots:
    void processFinished();
    void requestProcess();

private:
    QWidget* m_widget = nullptr;
    QComboBox* m_opCombo = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_inImage1;
    std::weak_ptr<ImageData> m_inImage2;
    QImage m_pending1, m_pending2;
    int m_op = 0; // 0=AND, 1=OR, 2=XOR, 3=NOT

    std::shared_ptr<ImageData> m_outImage;
    QFutureWatcher<QImage> m_watcher;
};
