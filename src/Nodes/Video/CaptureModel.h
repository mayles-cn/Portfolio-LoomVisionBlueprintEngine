#ifndef CAPTUREMODEL_H
#define CAPTUREMODEL_H

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QFutureWatcher>

#include "Nodes/Data/ImageData.h"

class QPushButton;
class QCheckBox;
class QSpinBox;
class QWidget;

class CaptureModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    QString caption() const override;

    QString name() const override;

    unsigned nPorts(QtNodes::PortType portType) const override;

    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, const QtNodes::PortIndex portIndex) override;

    std::shared_ptr<QtNodes::NodeData> outData(const QtNodes::PortIndex port) override;

    QWidget* embeddedWidget() override;

private slots:
    void captureClicked();
    void onStepChanged(int value);
    void onAutoToggled(bool checked);

private:
    QWidget* m_widget = nullptr;
    QPushButton* m_button = nullptr;
    QSpinBox* m_stepSpin = nullptr;
    QCheckBox* m_autoCheck = nullptr;
    int m_step = 1;
    int m_frameCounter = 0;
    // in
    // 0
    std::weak_ptr<ImageData> m_inImageData;
    // out
    // 0
    std::shared_ptr<ImageData> m_outImageData;
};


#endif //CAPTUREMODEL_H
