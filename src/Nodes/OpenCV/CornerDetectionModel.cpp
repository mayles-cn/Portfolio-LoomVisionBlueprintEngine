#include "CornerDetectionModel.h"

#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include "Nodes/Conversor/MatQt.h"

unsigned CornerDetectionModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType CornerDetectionModel::dataType(QtNodes::PortType portType,
                                                     QtNodes::PortIndex) const
{
    return portType == QtNodes::PortType::In ? ImageData().type() : PointsData().type();
}

void CornerDetectionModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                     QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> CornerDetectionModel::outData(QtNodes::PortIndex)
{
    return m_outPointsData;
}

QWidget* CornerDetectionModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("最大角点"), m_widget), 0, 0);
    m_maxCorners = new QSpinBox(m_widget);
    m_maxCorners->setRange(1, 5000);
    m_maxCorners->setValue(200);
    layout->addWidget(m_maxCorners, 0, 1);

    layout->addWidget(new QLabel(QStringLiteral("质量阈值"), m_widget), 1, 0);
    m_qualityLevel = new QDoubleSpinBox(m_widget);
    m_qualityLevel->setRange(0.0001, 1.0);
    m_qualityLevel->setDecimals(4);
    m_qualityLevel->setSingleStep(0.001);
    m_qualityLevel->setValue(0.01);
    layout->addWidget(m_qualityLevel, 1, 1);

    layout->addWidget(new QLabel(QStringLiteral("最小间距"), m_widget), 2, 0);
    m_minDistance = new QDoubleSpinBox(m_widget);
    m_minDistance->setRange(0.0, 500.0);
    m_minDistance->setValue(10.0);
    layout->addWidget(m_minDistance, 2, 1);

    layout->addWidget(new QLabel(QStringLiteral("块大小"), m_widget), 3, 0);
    m_blockSize = new QSpinBox(m_widget);
    m_blockSize->setRange(2, 31);
    m_blockSize->setValue(3);
    layout->addWidget(m_blockSize, 3, 1);

    m_useHarris = new QCheckBox(QStringLiteral("使用 Harris"), m_widget);
    layout->addWidget(m_useHarris, 4, 0, 1, 2);

    layout->addWidget(new QLabel(QStringLiteral("Harris k"), m_widget), 5, 0);
    m_k = new QDoubleSpinBox(m_widget);
    m_k->setRange(0.01, 0.2);
    m_k->setDecimals(3);
    m_k->setSingleStep(0.01);
    m_k->setValue(0.04);
    layout->addWidget(m_k, 5, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 6, 0, 1, 2);

    auto trigger = [this]() { process(); };
    connect(m_maxCorners, QOverload<int>::of(&QSpinBox::valueChanged), this, [trigger](int) { trigger(); });
    connect(m_qualityLevel, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [trigger](double) { trigger(); });
    connect(m_minDistance, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [trigger](double) { trigger(); });
    connect(m_blockSize, QOverload<int>::of(&QSpinBox::valueChanged), this, [trigger](int) { trigger(); });
    connect(m_useHarris, &QCheckBox::toggled, this, [trigger](bool) { trigger(); });
    connect(m_k, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [trigger](double) { trigger(); });

    return m_widget;
}

void CornerDetectionModel::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outPointsData.reset();
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outPointsData.reset();
        emit dataUpdated(0);
        return;
    }

    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src;
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }

    std::vector<cv::Point2f> corners;
    cv::goodFeaturesToTrack(gray,
                            corners,
                            m_maxCorners ? m_maxCorners->value() : 200,
                            m_qualityLevel ? m_qualityLevel->value() : 0.01,
                            m_minDistance ? m_minDistance->value() : 10.0,
                            cv::noArray(),
                            m_blockSize ? m_blockSize->value() : 3,
                            m_useHarris && m_useHarris->isChecked(),
                            m_k ? m_k->value() : 0.04);

    QList<QPoint> points;
    points.reserve(static_cast<qsizetype>(corners.size()));
    for (const auto& c : corners) {
        points.append(QPoint(static_cast<int>(c.x), static_cast<int>(c.y)));
    }

    m_outPointsData = std::make_shared<PointsData>(points);
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("角点数量: %1").arg(points.size()));
    }

    emit dataUpdated(0);
}
