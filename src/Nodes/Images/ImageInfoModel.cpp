#include "ImageInfoModel.h"
#include "Nodes/ManualNodeForms.h"
#include <QColorSpace>

ImageInfoModel::ImageInfoModel() {
}

ImageInfoModel::~ImageInfoModel() {
}

QString ImageInfoModel::caption() const {
    return QStringLiteral("图像信息面板");
}

QString ImageInfoModel::name() const {
    return QStringLiteral("图像信息面板");
}

unsigned ImageInfoModel::nPorts(QtNodes::PortType portType) const {
    switch (portType) {
        case QtNodes::PortType::In:
            return 1;
        case QtNodes::PortType::Out:
            return 3;
        default:
            return 0;
            break;
    }
}

QtNodes::NodeDataType ImageInfoModel::dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const {
    switch (portType) {
        case QtNodes::PortType::In:
            return ImageData().type();
        case QtNodes::PortType::Out:
            switch (portIndex) {
                case 0:
                    return ImageData().type();
                case 1:
                    return ImageFormatData().type();
                case 2:
                    return VariantData(QSize()).type();
                default:
                    break;
            }
        default:
            break;
    }
    return ImageData().type();
}

void ImageInfoModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData, const QtNodes::PortIndex portIndex) {
    switch (portIndex) {
        case 0: {
            m_inImageData = std::dynamic_pointer_cast<ImageData>(nodeData);
            updateData();
            break;
        }
        default:
            break;
    }
}

std::shared_ptr<QtNodes::NodeData> ImageInfoModel::outData(const QtNodes::PortIndex port) {
    switch (port) {
        case 0:
            return m_outImageData;
        case 1:
            return m_outFormat;
        case 2:
            return m_outSize;
        default:
            return nullptr;
    }
}

QWidget* ImageInfoModel::embeddedWidget() {
    if (!m_widget) {
        m_ui = std::make_unique<Ui::ImageInfoForm>();
        m_widget = new QWidget();
        m_ui->setupUi(m_widget);
    }
    return m_widget;
}

void ImageInfoModel::invalidateOutData() {
    m_outImageData.reset();
    m_outFormat.reset();
    m_outSize.reset();
}

void ImageInfoModel::updateData() {
    const auto imageLock = m_inImageData.lock();
    if (!imageLock) {
        invalidateOutData();
        if (m_ui) {
            m_ui->cb_isNull->setChecked(true);
            m_ui->cb_isGrayScale->setChecked(false);
            m_ui->cb_hasAlpha->setChecked(false);
            m_ui->le_format->clear();
            m_ui->le_size->clear();
            m_ui->le_depth->clear();
            m_ui->le_channels->clear();
            m_ui->le_bytesPerLine->clear();
            m_ui->le_totalBytes->clear();
            m_ui->le_colorSpace->clear();
        }
    } else {
        const QImage image = imageLock->image();
        m_outImageData = std::make_shared<ImageData>(image);
        m_outFormat = std::make_shared<ImageFormatData>(image.format());
        m_outSize = std::make_shared<VariantData>(image.size());
        if (m_ui) {
            m_ui->cb_isNull->setChecked(imageLock->isNull());
            m_ui->cb_isGrayScale->setChecked(imageLock->isGrayScale());
            m_ui->cb_hasAlpha->setChecked(imageLock->hasAlphaChannel());
            m_ui->le_format->setText(formatToString(m_outFormat->format()));
            m_ui->le_size->setText(QStringLiteral("%1 x %2").arg(image.width()).arg(image.height()));
            m_ui->le_depth->setText(QString::number(image.depth()));
            m_ui->le_channels->setText(QString::number(channelCount(image.format())));
            m_ui->le_bytesPerLine->setText(QString::number(image.bytesPerLine()));
            m_ui->le_totalBytes->setText(QString::number(image.sizeInBytes()));
            m_ui->le_colorSpace->setText(colorSpaceString(image));
        }
    }
    emit dataUpdated(0);
    emit dataUpdated(1);
    emit dataUpdated(2);
}

QString ImageInfoModel::formatToString(QImage::Format const format) {
    switch (format) {
        case QImage::Format_Invalid: return "Invalid";
        case QImage::Format_Mono: return "Mono";
        case QImage::Format_MonoLSB: return "MonoLSB";
        case QImage::Format_Indexed8: return "Indexed8";
        case QImage::Format_RGB32: return "RGB32";
        case QImage::Format_ARGB32: return "ARGB32";
        case QImage::Format_ARGB32_Premultiplied: return "ARGB32 Premultiplied";
        case QImage::Format_RGB16: return "RGB16";
        case QImage::Format_ARGB8565_Premultiplied: return "ARGB8565 Premultiplied";
        case QImage::Format_RGB666: return "RGB666";
        case QImage::Format_ARGB6666_Premultiplied: return "ARGB6666 Premultiplied";
        case QImage::Format_RGB555: return "RGB555";
        case QImage::Format_ARGB8555_Premultiplied: return "ARGB8555 Premultiplied";
        case QImage::Format_RGB888: return "RGB888";
        case QImage::Format_RGB444: return "RGB444";
        case QImage::Format_ARGB4444_Premultiplied: return "ARGB4444 Premultiplied";
        case QImage::Format_RGBX8888: return "RGBX8888";
        case QImage::Format_RGBA8888: return "RGBA8888";
        case QImage::Format_RGBA8888_Premultiplied: return "RGBA8888 Premultiplied";
        case QImage::Format_BGR30: return "BGR30";
        case QImage::Format_A2BGR30_Premultiplied: return "A2BGR30 Premultiplied";
        case QImage::Format_RGB30: return "RGB30";
        case QImage::Format_A2RGB30_Premultiplied: return "A2RGB30 Premultiplied";
        case QImage::Format_Alpha8: return "Alpha8";
        case QImage::Format_Grayscale8: return "Grayscale8";
        // Include all other formats you need to handle
        default: return "Unknown Format";
    }
}

int ImageInfoModel::channelCount(const QImage::Format format)
{
    switch (format) {
        case QImage::Format_Mono:
        case QImage::Format_MonoLSB:
        case QImage::Format_Indexed8:
        case QImage::Format_Alpha8:
        case QImage::Format_Grayscale8:
            return 1;
        case QImage::Format_RGB16:
        case QImage::Format_RGB555:
        case QImage::Format_RGB444:
            return 3;
        case QImage::Format_RGB32:
        case QImage::Format_ARGB32:
        case QImage::Format_ARGB32_Premultiplied:
        case QImage::Format_ARGB8565_Premultiplied:
        case QImage::Format_ARGB6666_Premultiplied:
        case QImage::Format_ARGB8555_Premultiplied:
        case QImage::Format_ARGB4444_Premultiplied:
        case QImage::Format_RGB888:
        case QImage::Format_RGBX8888:
        case QImage::Format_RGBA8888:
        case QImage::Format_RGBA8888_Premultiplied:
        case QImage::Format_BGR30:
        case QImage::Format_A2BGR30_Premultiplied:
        case QImage::Format_RGB30:
        case QImage::Format_A2RGB30_Premultiplied:
            return 4;
        default:
            return 0;
    }
}

QString ImageInfoModel::colorSpaceString(const QImage& image)
{
    const QColorSpace space = image.colorSpace();
    if (!space.isValid()) {
        return QStringLiteral("Unknown");
    }
    return space.description().isEmpty() ? QStringLiteral("Valid (unnamed)") : space.description();
}
