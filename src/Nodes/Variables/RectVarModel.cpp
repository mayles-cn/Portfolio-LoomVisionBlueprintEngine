#include "RectVarModel.h"

#include <QtWidgets/QLabel>

RectVarModel::RectVarModel() = default;

QString RectVarModel::caption() const {
    return QStringLiteral("矩形集合变量");
}

QString RectVarModel::name() const {
    return QStringLiteral("矩形集合变量");
}

unsigned RectVarModel::nPorts(const QtNodes::PortType portType) const {
    switch (portType) {
        case QtNodes::PortType::In:
            return 2;
        case QtNodes::PortType::Out:
            return 2;
        default:
            return 0;
    }
}

QtNodes::NodeDataType RectVarModel::dataType(const QtNodes::PortType portType,
                                             const QtNodes::PortIndex portIndex) const {
    switch (portType) {
        case QtNodes::PortType::In:
            return portIndex == 0 ? RectsData().type() : RectData().type();
        case QtNodes::PortType::Out:
            return portIndex == 0 ? RectsData().type() : RectData().type();
        default:
            return VariantData().type();
    }
}

void RectVarModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                             const QtNodes::PortIndex portIndex) {
    if (portIndex == 0) {
        m_rectsIn = std::dynamic_pointer_cast<RectsData>(nodeData);
    } else if (portIndex == 1) {
        m_rectIn = std::dynamic_pointer_cast<RectData>(nodeData);
    }

    recomputeOutputs();
}

std::shared_ptr<QtNodes::NodeData> RectVarModel::outData(const QtNodes::PortIndex port) {
    if (port == 0) {
        return m_rectsOut;
    }
    if (port == 1) {
        return m_rectOut;
    }
    return nullptr;
}

QWidget* RectVarModel::embeddedWidget() {
    if (!m_widget) {
        m_infoLabel = new QLabel(QStringLiteral("集合: 0 | 当前: 无"));
        m_widget = m_infoLabel;
    }
    return m_widget;
}

QString RectVarModel::portCaption(const QtNodes::PortType port, const QtNodes::PortIndex port_index) const {
    switch (port) {
        case QtNodes::PortType::In:
            return port_index == 0 ? QStringLiteral("输入集合") : QStringLiteral("输入矩形");
        case QtNodes::PortType::Out:
            return port_index == 0 ? QStringLiteral("输出集合") : QStringLiteral("输出矩形");
        default:
            return QString();
    }
}

QtNodes::ConnectionPolicy RectVarModel::portConnectionPolicy(QtNodes::PortType,
                                                             QtNodes::PortIndex) const {
    return QtNodes::ConnectionPolicy::One;
}

void RectVarModel::recomputeOutputs()
{
    QList<QRect> merged;

    if (const auto rectsLock = m_rectsIn.lock()) {
        merged.append(rectsLock->rects());
    }

    if (const auto rectLock = m_rectIn.lock()) {
        merged.append(rectLock->rect());
    }

    if (!merged.isEmpty()) {
        m_rectsOut = std::make_shared<RectsData>(merged);
        m_rectOut = std::make_shared<RectData>(merged.first());
    } else {
        m_rectsOut.reset();
        m_rectOut.reset();
    }

    if (m_infoLabel) {
        if (merged.isEmpty()) {
            m_infoLabel->setText(QStringLiteral("集合: 0 | 当前: 无"));
        } else {
            const QRect r = merged.first();
            m_infoLabel->setText(
                QStringLiteral("集合: %1 | 当前: (%2,%3,%4,%5)")
                    .arg(merged.size())
                    .arg(r.x())
                    .arg(r.y())
                    .arg(r.width())
                    .arg(r.height()));
        }
    }

    emit dataUpdated(0);
    emit dataUpdated(1);
}
