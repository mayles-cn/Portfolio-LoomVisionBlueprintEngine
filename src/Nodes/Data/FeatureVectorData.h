#ifndef FEATUREVECTORDATA_H
#define FEATUREVECTORDATA_H

#include <QVector>

#include <QtNodes/internal/NodeData.hpp>

class FeatureVectorData final : public QtNodes::NodeData {
public:
    FeatureVectorData() = default;
    explicit FeatureVectorData(const QVector<float>& values)
        : m_values(values)
    {
    }

    QVector<float> values() const { return m_values; }

    QtNodes::NodeDataType type() const override
    {
        return QtNodes::NodeDataType{"featureVector", "Feature Vector"};
    }

private:
    QVector<float> m_values;
};

#endif // FEATUREVECTORDATA_H
