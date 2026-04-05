#include "ContourExtractionModel.h"

#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>

#include "Nodes/Conversor/MatQt.h"

unsigned ContourExtractionModel::nPorts(QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType ContourExtractionModel::dataType(QtNodes::PortType portType,
                                                       QtNodes::PortIndex) const
{
    return portType == QtNodes::PortType::In ? ImageData().type() : ContoursData().type();
}

void ContourExtractionModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                       QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> ContourExtractionModel::outData(QtNodes::PortIndex)
{
    return m_outContoursData;
}

QWidget* ContourExtractionModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("检索模式"), m_widget), 0, 0);
    m_modeCombo = new QComboBox(m_widget);
    m_modeCombo->addItem(QStringLiteral("External"), cv::RETR_EXTERNAL);
    m_modeCombo->addItem(QStringLiteral("List"), cv::RETR_LIST);
    m_modeCombo->addItem(QStringLiteral("Tree"), cv::RETR_TREE);
    layout->addWidget(m_modeCombo, 0, 1);

    layout->addWidget(new QLabel(QStringLiteral("逼近方法"), m_widget), 1, 0);
    m_methodCombo = new QComboBox(m_widget);
    m_methodCombo->addItem(QStringLiteral("Simple"), cv::CHAIN_APPROX_SIMPLE);
    m_methodCombo->addItem(QStringLiteral("None"), cv::CHAIN_APPROX_NONE);
    layout->addWidget(m_methodCombo, 1, 1);

    m_binarizeCheck = new QCheckBox(QStringLiteral("输入先二值化(Otsu)"), m_widget);
    m_binarizeCheck->setChecked(true);
    layout->addWidget(m_binarizeCheck, 2, 0, 1, 2);

    m_statusLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 3, 0, 1, 2);

    connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { process(); });
    connect(m_methodCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { process(); });
    connect(m_binarizeCheck, &QCheckBox::toggled, this, [this](bool) { process(); });

    return m_widget;
}

void ContourExtractionModel::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outContoursData.reset();
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outContoursData.reset();
        emit dataUpdated(0);
        return;
    }

    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src;
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }

    cv::Mat forContours = gray;
    if (m_binarizeCheck && m_binarizeCheck->isChecked()) {
        cv::threshold(gray, forContours, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);
    }

    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(forContours,
                     contours,
                     hierarchy,
                     m_modeCombo ? m_modeCombo->currentData().toInt() : cv::RETR_EXTERNAL,
                     m_methodCombo ? m_methodCombo->currentData().toInt() : cv::CHAIN_APPROX_SIMPLE);

    QList<QPolygon> qtContours;
    qtContours.reserve(static_cast<qsizetype>(contours.size()));
    for (const auto& c : contours) {
        QPolygon poly;
        poly.reserve(static_cast<int>(c.size()));
        for (const auto& p : c) {
            poly.append(QPoint(p.x, p.y));
        }
        qtContours.append(poly);
    }

    m_outContoursData = std::make_shared<ContoursData>(qtContours);
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("轮廓数量: %1").arg(qtContours.size()));
    }

    emit dataUpdated(0);
}
