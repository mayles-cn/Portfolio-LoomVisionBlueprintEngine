#ifndef CONTOURSDATA_H
#define CONTOURSDATA_H

#include <QList>
#include <QPolygon>

#include <QtNodes/internal/NodeData.hpp>

class ContoursData final : public QtNodes::NodeData {
public:
    ContoursData() = default;
    explicit ContoursData(const QList<QPolygon>& contours)
        : m_contours(contours)
    {
    }

    QList<QPolygon> contours() const { return m_contours; }

    QtNodes::NodeDataType type() const override
    {
        return QtNodes::NodeDataType{"contours", "Contours"};
    }

private:
    QList<QPolygon> m_contours;
};

#endif // CONTOURSDATA_H
