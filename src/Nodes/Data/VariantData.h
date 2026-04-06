#ifndef VARIANTDATA_H
#define VARIANTDATA_H

#include <QtNodes/internal/NodeData.hpp>
#include <QStringList>
#include <QVariant>

class VariantData final : public QtNodes::NodeData {
public:
    VariantData() = default;

    explicit VariantData(const QVariant& variant) : m_variant(variant) {
    }

    QtNodes::NodeDataType type() const override {
        QString typeName = normalizedTypeName();
        return QtNodes::NodeDataType{
            "variant",
            typeName
        };
    }

    QtNodes::NodeDataType typeIn() const {
        QString typeName = normalizedTypeName();
        return QtNodes::NodeDataType{
            "variant",
            typeName
        };
    }

    bool isType(QMetaType::Type const type) const {
        return m_variant.metaType().id() == type;
    }

    QMetaType::Type metaType() const {
        return static_cast<QMetaType::Type>(m_variant.metaType().id());
    }

    QVariant variant() const {
        return m_variant;
    }

    bool isValid() const {
        return m_variant.isValid();
    }

    QString toString() const {
        QString output;
        switch (metaType()) {
            case QMetaType::QSize: {
                const QSize size = m_variant.toSize();
                output = QString("%1x%2").arg(size.width()).arg(size.height());
                break;
            }
            case QMetaType::Bool: {
                output = m_variant.toBool() ? "true" : "false";
                break;
            }
            default : {
                output = m_variant.toString();
                break;
            }
        }

        return output;
    }

private:
    static QString mapTypeName(const QString& rawName) {
        const QString name = rawName.trimmed();
        if (name.isEmpty()) {
            return QStringLiteral("Variant");
        }

        // Numeric
        if (name == QStringLiteral("int")
            || name == QStringLiteral("uint")
            || name == QStringLiteral("short")
            || name == QStringLiteral("ushort")
            || name == QStringLiteral("long")
            || name == QStringLiteral("ulong")
            || name == QStringLiteral("qlonglong")
            || name == QStringLiteral("qulonglong")
            || name == QStringLiteral("float")
            || name == QStringLiteral("double")) {
            return QStringLiteral("Number");
        }

        // Common containers
        if (name == QStringLiteral("VariantList") || name == QStringLiteral("List")) {
            return QStringLiteral("List");
        }
        if (name == QStringLiteral("VariantMap") || name == QStringLiteral("Map")) {
            return QStringLiteral("Map");
        }
        if (name == QStringLiteral("StringList")) {
            return QStringLiteral("StringList");
        }

        // Common scalar/object aliases
        if (name == QStringLiteral("bool")) return QStringLiteral("Bool");
        if (name == QStringLiteral("string") || name == QStringLiteral("QString")) {
            return QStringLiteral("Text");
        }
        if (name == QStringLiteral("DateTime")) return QStringLiteral("DateTime");
        if (name == QStringLiteral("Size")) return QStringLiteral("Size");
        if (name == QStringLiteral("Point")) return QStringLiteral("Point");
        if (name == QStringLiteral("Rect")) return QStringLiteral("Rect");
        if (name == QStringLiteral("JsonObject")) return QStringLiteral("JsonObject");
        if (name == QStringLiteral("JsonArray")) return QStringLiteral("JsonArray");
        if (name == QStringLiteral("ByteArray")) return QStringLiteral("Bytes");

        return name;
    }

    QString normalizedTypeName() const {
        QString typeName = QString::fromLatin1(m_variant.typeName());
        if (typeName.isEmpty()) {
            typeName = QStringLiteral("Variant");
        }
        if (typeName.startsWith('Q') || typeName.startsWith('q')) {
            typeName = typeName.mid(1);
        }
        if (typeName.isEmpty()) {
            typeName = QStringLiteral("Variant");
        }
        return mapTypeName(typeName);
    }

    QVariant m_variant;
};
#endif //VARIANTDATA_H
