#pragma once

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/ImageData.h"

class QComboBox;
class QLabel;
class QSpinBox;

class MorphologyModelBase : public QtNodes::NodeDelegateModel {
public:
    MorphologyModelBase(QString caption, int opCode);
    ~MorphologyModelBase() override = default;

    QString caption() const override { return m_caption; }
    QString name() const override { return m_caption; }

    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

protected:
    void process();

private:
    QString m_caption;
    int m_operationCode;

    std::weak_ptr<ImageData> m_inImageData;
    std::shared_ptr<ImageData> m_outImageData;

    QWidget* m_widget = nullptr;
    QSpinBox* m_kernelW = nullptr;
    QSpinBox* m_kernelH = nullptr;
    QSpinBox* m_iterations = nullptr;
    QComboBox* m_shapeCombo = nullptr;
    QLabel* m_statusLabel = nullptr;
};

class ErodeModel final : public MorphologyModelBase {
public:
    ErodeModel();
};

class DilateModel final : public MorphologyModelBase {
public:
    DilateModel();
};

class MorphOpenModel final : public MorphologyModelBase {
public:
    MorphOpenModel();
};

class MorphCloseModel final : public MorphologyModelBase {
public:
    MorphCloseModel();
};

class MorphGradientModel final : public MorphologyModelBase {
public:
    MorphGradientModel();
};
