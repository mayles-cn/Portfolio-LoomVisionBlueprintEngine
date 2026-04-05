#include "ImageShowModel.hpp"

#include <QtCore/QEvent>

ImageShowModel::ImageShowModel()
    : m_label(new QLabel(QStringLiteral("结果将在此预览")))
{
    m_label->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    m_label->setWordWrap(true);

    QFont font = m_label->font();
    font.setBold(true);
    m_label->setFont(font);

    m_label->setMinimumSize(220, 180);
    m_label->installEventFilter(this);
}

unsigned int ImageShowModel::nPorts(const QtNodes::PortType portType) const
{
    switch (portType) {
        case QtNodes::PortType::In:
            return 2;
        case QtNodes::PortType::Out:
            return 0;
        default:
            return 0;
    }
}

QtNodes::NodeDataType ImageShowModel::dataType(const QtNodes::PortType portType,
                                               const QtNodes::PortIndex portIndex) const
{
    if (portType != QtNodes::PortType::In) {
        return VariantData().type();
    }

    switch (portIndex) {
        case 0:
            return ImageData().type();
        case 1:
            return VariantData().typeIn();
        default:
            return VariantData().typeIn();
    }
}

std::shared_ptr<QtNodes::NodeData> ImageShowModel::outData(QtNodes::PortIndex)
{
    return nullptr;
}

void ImageShowModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, const QtNodes::PortIndex port)
{
    if (port == 0) {
        m_imageData = std::dynamic_pointer_cast<ImageData>(nodeData);
    } else if (port == 1) {
        m_variantData = std::dynamic_pointer_cast<VariantData>(nodeData);
    }

    updatePreview();
}

bool ImageShowModel::eventFilter(QObject* object, QEvent* event)
{
    if (object == m_label && event->type() == QEvent::Resize) {
        updatePreview();
    }
    return false;
}

void ImageShowModel::updatePreview()
{
    if (!m_label) {
        return;
    }

    if (const auto imageLock = m_imageData.lock()) {
        if (!imageLock->pixmap().isNull()) {
            m_label->setPixmap(imageLock->pixmap().scaled(m_label->size(),
                                                           Qt::KeepAspectRatio,
                                                           Qt::SmoothTransformation));
            return;
        }
    }

    m_label->setPixmap(QPixmap());
    if (const auto variantLock = m_variantData.lock()) {
        const QString text = variantLock->toString().trimmed();
        m_label->setText(text.isEmpty() ? QStringLiteral("(空文本)") : text);
    } else {
        m_label->setText(QStringLiteral("结果将在此预览"));
    }
}
