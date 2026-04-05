#ifndef POINTSDATA_H
#define POINTSDATA_H

#include <QList>
#include <QPoint>

#include <QtNodes/internal/NodeData.hpp>

class PointsData final : public QtNodes::NodeData {
public:
    PointsData() = default;
    explicit PointsData(const QList<QPoint>& points)
        : m_points(points)
    {
    }

    QList<QPoint> points() const { return m_points; }

    QtNodes::NodeDataType type() const override
    {
        return QtNodes::NodeDataType{"points", "Points"};
    }

private:
    QList<QPoint> m_points;
};

#endif // POINTSDATA_H
