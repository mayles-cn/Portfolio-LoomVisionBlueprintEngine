#pragma once

#include <memory>

#include <QtCore/QObject>
#include <QtWidgets/QLabel>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/VariantData.h"

class ImageShowModel final : public QtNodes::NodeDelegateModel
{
    Q_OBJECT

public:
    ImageShowModel();
    ~ImageShowModel() override = default;

    QString caption() const override { return QStringLiteral("结果预览"); }
    QString name() const override { return QStringLiteral("结果预览"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override { return m_label; }
    bool resizable() const override { return true; }

protected:
    bool eventFilter(QObject* object, QEvent* event) override;

private:
    void updatePreview();

private:
    QLabel* m_label = nullptr;
    std::weak_ptr<ImageData> m_imageData;
    std::weak_ptr<VariantData> m_variantData;
};
