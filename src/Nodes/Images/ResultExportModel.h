#pragma once

#include <memory>

#include <QtCore/QObject>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/FileData.h"
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/VariantData.h"

class QLabel;
class QLineEdit;
class QPushButton;

class ResultExportModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT

public:
    ResultExportModel();
    ~ResultExportModel() override = default;

    QString caption() const override { return QStringLiteral("结果导出"); }
    QString name() const override { return QStringLiteral("结果导出"); }
    bool resizable() const override { return true; }

    unsigned int nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;

    QWidget* embeddedWidget() override;

private slots:
    void onBrowse();
    void onExport();

private:
    void updateStatus();

private:
    QWidget* m_widget = nullptr;
    QLineEdit* m_pathEdit = nullptr;
    QPushButton* m_browseButton = nullptr;
    QPushButton* m_exportButton = nullptr;
    QLabel* m_statusLabel = nullptr;

    std::weak_ptr<ImageData> m_imageIn;
    std::weak_ptr<VariantData> m_variantIn;
    std::weak_ptr<FileData> m_fileIn;
    std::shared_ptr<FileData> m_outFile;
};
