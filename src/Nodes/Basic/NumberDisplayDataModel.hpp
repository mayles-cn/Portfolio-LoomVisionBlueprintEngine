#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include <QtCore/QObject>

#include <iostream>

#include "Nodes/Data/VariantData.h"
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/FileData.h"
#include "Nodes/Data/RectsData.h"
#include "Nodes/Data/PointsData.h"

using QtNodes::NodeData;
using QtNodes::NodeDataType;
using QtNodes::NodeDelegateModel;
using QtNodes::PortIndex;
using QtNodes::PortType;

class QLabel;

/// The model dictates the number of inputs and outputs for the Node.
/// In this example it has no logic.
class NumberDisplayDataModel : public NodeDelegateModel
{
    Q_OBJECT

public:
    NumberDisplayDataModel();

    ~NumberDisplayDataModel() = default;

public:
    QString caption() const override { return QStringLiteral("数值显示"); }

    bool captionVisible() const override { return false; }

    QString name() const override { return QStringLiteral("数值显示"); }
    bool resizable() const override { return true; }

public:
    unsigned int nPorts(PortType portType) const override;

    NodeDataType dataType(PortType portType, PortIndex portIndex) const override;

    std::shared_ptr<NodeData> outData(PortIndex port) override;

    void setInData(std::shared_ptr<NodeData> data, PortIndex portIndex) override;

    QWidget *embeddedWidget() override;

private:
    std::weak_ptr<VariantData> _variantData;
    std::weak_ptr<ImageData> _imageData;
    std::weak_ptr<FileData> _fileData;
    std::weak_ptr<RectsData> _rectsData;
    std::weak_ptr<PointsData> _pointsData;
    std::shared_ptr<VariantData> _outData;

    QLabel *_label;
};
