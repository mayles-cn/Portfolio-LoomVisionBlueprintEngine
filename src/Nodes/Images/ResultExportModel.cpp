#include "ResultExportModel.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QFileDevice>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

ResultExportModel::ResultExportModel() = default;

unsigned int ResultExportModel::nPorts(const QtNodes::PortType portType) const
{
    switch (portType) {
        case QtNodes::PortType::In:
            return 3;
        case QtNodes::PortType::Out:
            return 1;
        default:
            return 0;
    }
}

QtNodes::NodeDataType ResultExportModel::dataType(const QtNodes::PortType portType,
                                                  const QtNodes::PortIndex portIndex) const
{
    if (portType == QtNodes::PortType::Out) {
        return FileData().type();
    }

    switch (portIndex) {
        case 0:
            return ImageData().type();
        case 1:
            return VariantData().typeIn();
        case 2:
            return FileData().type();
        default:
            return VariantData().typeIn();
    }
}

std::shared_ptr<QtNodes::NodeData> ResultExportModel::outData(QtNodes::PortIndex)
{
    return m_outFile;
}

void ResultExportModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                  const QtNodes::PortIndex portIndex)
{
    if (portIndex == 0) {
        m_imageIn = std::dynamic_pointer_cast<ImageData>(nodeData);
    } else if (portIndex == 1) {
        m_variantIn = std::dynamic_pointer_cast<VariantData>(nodeData);
    } else if (portIndex == 2) {
        m_fileIn = std::dynamic_pointer_cast<FileData>(nodeData);
    }
    updateStatus();
}

QWidget* ResultExportModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* root = new QVBoxLayout(m_widget);

    auto* pathLayout = new QHBoxLayout();
    m_pathEdit = new QLineEdit(m_widget);
    m_browseButton = new QPushButton(QStringLiteral("选择路径"), m_widget);
    pathLayout->addWidget(m_pathEdit, 1);
    pathLayout->addWidget(m_browseButton);
    root->addLayout(pathLayout);

    m_exportButton = new QPushButton(QStringLiteral("导出"), m_widget);
    root->addWidget(m_exportButton);

    m_statusLabel = new QLabel(QStringLiteral("等待输入"), m_widget);
    m_statusLabel->setWordWrap(true);
    root->addWidget(m_statusLabel);

    connect(m_browseButton, &QPushButton::clicked, this, &ResultExportModel::onBrowse);
    connect(m_exportButton, &QPushButton::clicked, this, &ResultExportModel::onExport);

    return m_widget;
}

void ResultExportModel::onBrowse()
{
    const QString path = QFileDialog::getSaveFileName(nullptr,
                                                      tr("Export Result"),
                                                      QDir::homePath(),
                                                      tr("All Supported (*.png *.jpg *.bmp *.txt *.csv *.json *.bin);;All Files (*.*)"));
    if (!path.isEmpty() && m_pathEdit) {
        m_pathEdit->setText(path);
    }
}

void ResultExportModel::onExport()
{
    if (!m_pathEdit) {
        return;
    }

    const QString path = m_pathEdit->text().trimmed();
    if (path.isEmpty()) {
        m_statusLabel->setText(QStringLiteral("请先选择导出路径"));
        return;
    }

    bool success = false;
    if (const auto imageLock = m_imageIn.lock()) {
        success = imageLock->image().save(path);
    } else if (const auto fileLock = m_fileIn.lock()) {
        QFile src(fileLock->fileName());
        if (src.exists() && src.open(QIODevice::ReadOnly)) {
            QFile dst(path);
            if (dst.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                const QByteArray bytes = src.readAll();
                success = dst.write(bytes) == bytes.size();
                dst.close();
            }
            src.close();
        }
    } else if (const auto variantLock = m_variantIn.lock()) {
        QFile file(path);
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            const QByteArray bytes = variantLock->toString().toUtf8();
            success = file.write(bytes) == bytes.size();
            file.close();
        }
    }

    if (!success) {
        m_outFile.reset();
        m_statusLabel->setText(QStringLiteral("导出失败：请确认输入和路径"));
        emit dataInvalidated(0);
        return;
    }

    m_outFile = std::make_shared<FileData>(path);
    m_statusLabel->setText(QStringLiteral("导出成功：%1").arg(QFileInfo(path).fileName()));
    emit dataUpdated(0);
}

void ResultExportModel::updateStatus()
{
    if (!m_statusLabel) {
        return;
    }

    if (m_imageIn.lock()) {
        m_statusLabel->setText(QStringLiteral("输入模式：图像导出"));
    } else if (m_fileIn.lock()) {
        m_statusLabel->setText(QStringLiteral("输入模式：文件复制导出"));
    } else if (m_variantIn.lock()) {
        m_statusLabel->setText(QStringLiteral("输入模式：文本/数值导出"));
    } else {
        m_statusLabel->setText(QStringLiteral("等待输入"));
    }
}
