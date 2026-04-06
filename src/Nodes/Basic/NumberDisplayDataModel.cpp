#include "NumberDisplayDataModel.hpp"

#include <QtWidgets/QLabel>

NumberDisplayDataModel::NumberDisplayDataModel()
    : _label{nullptr}
{}

unsigned int NumberDisplayDataModel::nPorts(PortType portType) const
{
    switch (portType) {
    case PortType::In:
        return 5;
    case PortType::Out:
        return 1;
    default:
        return 0;
    }
}

NodeDataType NumberDisplayDataModel::dataType(PortType portType, PortIndex portIndex) const
{
    if (portType == PortType::Out) {
        return VariantData().typeIn();
    }

    switch (portIndex) {
        case 0:
            return VariantData().typeIn();
        case 1:
            return ImageData().type();
        case 2:
            return FileData().type();
        case 3:
            return RectsData().type();
        case 4:
            return PointsData().type();
        default:
            return VariantData().typeIn();
    }
}

std::shared_ptr<NodeData> NumberDisplayDataModel::outData(PortIndex)
{
    return _outData;
}

void NumberDisplayDataModel::setInData(std::shared_ptr<NodeData> data, PortIndex portIndex)
{
    QString text;
    QVariant outValue;

    switch (portIndex) {
        case 0: {
            _variantData = std::dynamic_pointer_cast<VariantData>(data);
            if (const auto v = _variantData.lock()) {
                text = QStringLiteral("Variant: %1").arg(v->toString());
                outValue = v->variant();
            }
            break;
        }
        case 1: {
            _imageData = std::dynamic_pointer_cast<ImageData>(data);
            if (const auto image = _imageData.lock()) {
                const QImage img = image->image();
                text = QStringLiteral("Image: %1x%2, format=%3")
                           .arg(img.width())
                           .arg(img.height())
                           .arg(static_cast<int>(img.format()));
                QVariantMap map;
                map.insert(QStringLiteral("type"), QStringLiteral("image"));
                map.insert(QStringLiteral("width"), img.width());
                map.insert(QStringLiteral("height"), img.height());
                map.insert(QStringLiteral("isNull"), img.isNull());
                outValue = map;
            }
            break;
        }
        case 2: {
            _fileData = std::dynamic_pointer_cast<FileData>(data);
            if (const auto f = _fileData.lock()) {
                text = QStringLiteral("File: %1").arg(f->fileName());
                QVariantMap map;
                map.insert(QStringLiteral("type"), QStringLiteral("file"));
                map.insert(QStringLiteral("path"), f->fileName());
                map.insert(QStringLiteral("exists"), f->exists());
                outValue = map;
            }
            break;
        }
        case 3: {
            _rectsData = std::dynamic_pointer_cast<RectsData>(data);
            if (const auto r = _rectsData.lock()) {
                const int count = r->rects().size();
                text = QStringLiteral("Rects: count=%1").arg(count);
                outValue = count;
            }
            break;
        }
        case 4: {
            _pointsData = std::dynamic_pointer_cast<PointsData>(data);
            if (const auto p = _pointsData.lock()) {
                const int count = p->points().size();
                text = QStringLiteral("Points: count=%1").arg(count);
                outValue = count;
            }
            break;
        }
        default:
            break;
    }

    if (text.isEmpty()) {
        text = QStringLiteral("No Input");
        outValue = QVariant();
    }

    _outData = std::make_shared<VariantData>(outValue);
    emit dataUpdated(0);

    if (_label) {
        _label->setText(text);
        _label->adjustSize();
    }
}

QWidget *NumberDisplayDataModel::embeddedWidget()
{
    if (!_label) {
        _label = new QLabel();
        _label->setMargin(3);
    }

    return _label;
}
