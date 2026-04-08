#include "NumberSourceDataModel.hpp"

#include <algorithm>

#include <QtCore/QJsonValue>
#include <QtGui/QDoubleValidator>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QWidget>

NumberSourceDataModel::NumberSourceDataModel()
    : m_number(std::make_shared<VariantData>(0))
      , _typeCombo{nullptr}
      , _lineEdit{nullptr} {
}

QJsonObject NumberSourceDataModel::save() const {
    QJsonObject modelJson = NodeDelegateModel::save();

    const QString numberText = _lineEdit ? _lineEdit->text() : m_number->toString();
    modelJson["number"] = numberText;
    modelJson["numberText"] = numberText;
    modelJson["numberKind"] = static_cast<int>(m_kind);

    return modelJson;
}

void NumberSourceDataModel::load(QJsonObject const& p) {
    const int kindValue = p["numberKind"].toInt(static_cast<int>(NumberKind::Double));
    m_kind = static_cast<NumberKind>(std::clamp(kindValue, 0, 2));

    const QString strNum = p.value("numberText").toString(p.value("number").toString());
    if (!strNum.isEmpty()) {
        bool ok = false;
        const QVariant number = parseByKind(strNum, ok);
        if (ok) {
            m_number = std::make_shared<VariantData>(number);
        }
    }

    if (_typeCombo) {
        _typeCombo->setCurrentIndex(static_cast<int>(m_kind));
    }

    if (_lineEdit) {
        _lineEdit->setText(strNum.isEmpty() ? m_number->toString() : strNum);
    }

    Q_EMIT dataUpdated(0);
}

unsigned int NumberSourceDataModel::nPorts(PortType portType) const {
    unsigned int result = 1;

    switch (portType) {
        case PortType::In:
            result = 0;
            break;

        case PortType::Out:
            result = 1;

        default:
            break;
    }

    return result;
}

void NumberSourceDataModel::onTextEdited(QString const& str) {
    bool ok = false;
    const QVariant number = parseByKind(str, ok);

    if (ok) {
        m_number = std::make_shared<VariantData>(number);
        Q_EMIT dataUpdated(0);
    } else {
        Q_EMIT dataInvalidated(0);
    }
}

NodeDataType NumberSourceDataModel::dataType(PortType, PortIndex) const {
    return m_number->type();
}

std::shared_ptr<NodeData> NumberSourceDataModel::outData(PortIndex) {
    return m_number;
}

QWidget* NumberSourceDataModel::embeddedWidget() {
    if (!_lineEdit || !_typeCombo) {
        auto* widget = new QWidget();
        auto* layout = new QHBoxLayout(widget);
        layout->setContentsMargins(0, 0, 0, 0);

        _typeCombo = new QComboBox(widget);
        _typeCombo->addItem(QStringLiteral("int"));
        _typeCombo->addItem(QStringLiteral("float"));
        _typeCombo->addItem(QStringLiteral("double"));
        _typeCombo->setCurrentIndex(static_cast<int>(m_kind));

        _lineEdit = new QLineEdit(widget);
        _lineEdit->setValidator(new QDoubleValidator());
        _lineEdit->setMaximumSize(_lineEdit->sizeHint());

        connect(_lineEdit, &QLineEdit::textChanged, this, &NumberSourceDataModel::onTextEdited);
        connect(_typeCombo,
                QOverload<int>::of(&QComboBox::currentIndexChanged),
                this,
                &NumberSourceDataModel::onTypeChanged);

        _lineEdit->setText(QString::number(m_number->variant().toDouble()));
        layout->addWidget(_typeCombo);
        layout->addWidget(_lineEdit);
        return widget;
    }

    return _lineEdit->parentWidget();
}

void NumberSourceDataModel::onTypeChanged(const int index)
{
    m_kind = static_cast<NumberKind>(std::clamp(index, 0, 2));
    if (_lineEdit) {
        onTextEdited(_lineEdit->text());
    }
}

QVariant NumberSourceDataModel::parseByKind(QString const& str, bool& ok) const
{
    switch (m_kind) {
        case NumberKind::Int:
            return str.toInt(&ok);
        case NumberKind::Float:
            return str.toFloat(&ok);
        case NumberKind::Double:
        default:
            return str.toDouble(&ok);
    }
}
