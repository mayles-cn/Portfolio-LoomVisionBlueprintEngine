#include "RectangleModel.h"
#include "Nodes/ManualNodeForms.h"


RectangleModel::RectangleModel() {
}

RectangleModel::~RectangleModel() {
}

QString RectangleModel::caption() const {
    return QStringLiteral("矩形");
}

QString RectangleModel::name() const {
    return QStringLiteral("矩形");
}

unsigned RectangleModel::nPorts(QtNodes::PortType portType) const {
}

QtNodes::NodeDataType RectangleModel::dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const {
}

void RectangleModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, const QtNodes::PortIndex portIndex) {
}

std::shared_ptr<QtNodes::NodeData> RectangleModel::outData(const QtNodes::PortIndex port) {
}

QWidget* RectangleModel::embeddedWidget() {
}
