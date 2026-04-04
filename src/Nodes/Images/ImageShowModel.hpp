#pragma once

#include <iostream>

#include <QtCore/QObject>
#include <QtWidgets/QLabel>

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QtNodes/internal/NodeDelegateModelRegistry.hpp>


#include "Nodes/Data/ImageData.h"

class ImageShowModel final : public QtNodes::NodeDelegateModel
{
    Q_OBJECT

public:
    ImageShowModel();

    ~ImageShowModel() override = default;

public:
    QString caption() const override { return QStringLiteral("Image Display"); }

    QString name() const override { return QStringLiteral("Image Display"); }

public:
    virtual QString modelName() const { return QStringLiteral("Output Image"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;

    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex port) override;

    QWidget *embeddedWidget() override { return _label; }

    bool resizable() const override { return true; }

protected:
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    QLabel *_label;

    std::weak_ptr<ImageData> m_outData;
};
