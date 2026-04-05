#include "MorphologyModels.h"

#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>

#include "Nodes/Conversor/MatQt.h"

MorphologyModelBase::MorphologyModelBase(QString caption, const int opCode)
    : m_caption(std::move(caption))
    , m_operationCode(opCode)
{
}

unsigned MorphologyModelBase::nPorts(const QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::In ? 1 : (portType == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType MorphologyModelBase::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

void MorphologyModelBase::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                    QtNodes::PortIndex)
{
    m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    process();
}

std::shared_ptr<QtNodes::NodeData> MorphologyModelBase::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* MorphologyModelBase::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* layout = new QGridLayout(m_widget);

    layout->addWidget(new QLabel(QStringLiteral("核宽"), m_widget), 0, 0);
    m_kernelW = new QSpinBox(m_widget);
    m_kernelW->setRange(1, 99);
    m_kernelW->setSingleStep(2);
    m_kernelW->setValue(3);
    layout->addWidget(m_kernelW, 0, 1);

    layout->addWidget(new QLabel(QStringLiteral("核高"), m_widget), 0, 2);
    m_kernelH = new QSpinBox(m_widget);
    m_kernelH->setRange(1, 99);
    m_kernelH->setSingleStep(2);
    m_kernelH->setValue(3);
    layout->addWidget(m_kernelH, 0, 3);

    layout->addWidget(new QLabel(QStringLiteral("迭代"), m_widget), 1, 0);
    m_iterations = new QSpinBox(m_widget);
    m_iterations->setRange(1, 20);
    m_iterations->setValue(1);
    layout->addWidget(m_iterations, 1, 1);

    layout->addWidget(new QLabel(QStringLiteral("核形状"), m_widget), 1, 2);
    m_shapeCombo = new QComboBox(m_widget);
    m_shapeCombo->addItem(QStringLiteral("矩形"), cv::MORPH_RECT);
    m_shapeCombo->addItem(QStringLiteral("十字"), cv::MORPH_CROSS);
    m_shapeCombo->addItem(QStringLiteral("椭圆"), cv::MORPH_ELLIPSE);
    layout->addWidget(m_shapeCombo, 1, 3);

    m_statusLabel = new QLabel(QStringLiteral("等待输入图像"), m_widget);
    m_statusLabel->setWordWrap(true);
    layout->addWidget(m_statusLabel, 2, 0, 1, 4);

    auto onChanged = [this](int) { process(); };
    connect(m_kernelW, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_kernelH, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_iterations, QOverload<int>::of(&QSpinBox::valueChanged), this, onChanged);
    connect(m_shapeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, onChanged);

    return m_widget;
}

void MorphologyModelBase::process()
{
    const auto lock = m_inImageData.lock();
    if (!lock) {
        m_outImageData.reset();
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("等待输入图像"));
        }
        emit dataUpdated(0);
        return;
    }

    cv::Mat src = QImageToMat(lock->image());
    if (src.empty()) {
        m_outImageData.reset();
        emit dataUpdated(0);
        return;
    }

    const int shape = m_shapeCombo ? m_shapeCombo->currentData().toInt() : cv::MORPH_RECT;
    const int kw = m_kernelW ? m_kernelW->value() : 3;
    const int kh = m_kernelH ? m_kernelH->value() : 3;
    const int iters = m_iterations ? m_iterations->value() : 1;

    cv::Mat kernel = cv::getStructuringElement(shape, cv::Size(kw, kh));
    cv::Mat out;

    if (m_operationCode == cv::MORPH_ERODE) {
        cv::erode(src, out, kernel, cv::Point(-1, -1), iters);
    } else if (m_operationCode == cv::MORPH_DILATE) {
        cv::dilate(src, out, kernel, cv::Point(-1, -1), iters);
    } else {
        cv::morphologyEx(src, out, m_operationCode, kernel, cv::Point(-1, -1), iters);
    }

    m_outImageData = std::make_shared<ImageData>(MatToQImage(out));

    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("核=%1x%2, 迭代=%3")
                                   .arg(kw)
                                   .arg(kh)
                                   .arg(iters));
    }

    emit dataUpdated(0);
}

ErodeModel::ErodeModel()
    : MorphologyModelBase(QStringLiteral("腐蚀"), cv::MORPH_ERODE)
{
}

DilateModel::DilateModel()
    : MorphologyModelBase(QStringLiteral("膨胀"), cv::MORPH_DILATE)
{
}

MorphOpenModel::MorphOpenModel()
    : MorphologyModelBase(QStringLiteral("开运算"), cv::MORPH_OPEN)
{
}

MorphCloseModel::MorphCloseModel()
    : MorphologyModelBase(QStringLiteral("闭运算"), cv::MORPH_CLOSE)
{
}

MorphGradientModel::MorphGradientModel()
    : MorphologyModelBase(QStringLiteral("形态学梯度"), cv::MORPH_GRADIENT)
{
}
