#ifndef RECTVARMODEL_H
#define RECTVARMODEL_H

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/RectData.h"
#include "Nodes/Data/RectsData.h"
#include "Nodes/Data/VariantData.h"

class QLabel;
class QWidget;

class RectVarModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    RectVarModel();
    ~RectVarModel() override = default;

    QString caption() const override;
    QString name() const override;

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

    QString portCaption(QtNodes::PortType, QtNodes::PortIndex) const override;
    bool portCaptionVisible(QtNodes::PortType, QtNodes::PortIndex) const override { return true; }
    QtNodes::ConnectionPolicy portConnectionPolicy(QtNodes::PortType, QtNodes::PortIndex) const override;

private:
    void recomputeOutputs();

private:
    QWidget* m_widget = nullptr;
    QLabel* m_infoLabel = nullptr;

    std::weak_ptr<RectsData> m_rectsIn;
    std::weak_ptr<RectData> m_rectIn;

    std::shared_ptr<RectsData> m_rectsOut;
    std::shared_ptr<RectData> m_rectOut;
};

#endif //RECTVARMODEL_H
