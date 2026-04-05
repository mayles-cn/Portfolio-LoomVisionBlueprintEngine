#pragma once

#include <iostream>

#include <QtCore/QObject>
#include <QtCore/QStringList>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QtNodes/internal/NodeDelegateModelRegistry.hpp>

#include "Nodes/Data/ImageData.h"

class ImageLoaderModel final : public QtNodes::NodeDelegateModel
{
    Q_OBJECT

public:
    ImageLoaderModel();

    ~ImageLoaderModel() override = default;

public:
    QString caption() const override { return QStringLiteral("阵列图像输入"); }

    QString name() const override { return QStringLiteral("阵列图像输入"); }

public:
    virtual QString modelName() const { return QStringLiteral("源图像"); }

    unsigned int nPorts(QtNodes::PortType portType) const override;

    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;

    void setInData(std::shared_ptr<QtNodes::NodeData>, QtNodes::PortIndex const portIndex) override {}

    QWidget *embeddedWidget() override;

    bool resizable() const override { return true; }

    QJsonObject save() const override;

    void load(QJsonObject const& jsonObj) override;

protected:
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    void loadImageAt(int index);
    void refreshMeta();
    QStringList collectImagesInDir(const QString& dirPath) const;
    void chooseSingleImage();
    void chooseDirectoryImages();
    void showPreviousImage();
    void showNextImage();

private:
    QWidget* m_widget = nullptr;
    QLabel* m_previewLabel = nullptr;
    QLabel* m_nameLabel = nullptr;
    QLabel* m_countLabel = nullptr;
    QLabel* m_indexLabel = nullptr;
    QPushButton* m_openFileButton = nullptr;
    QPushButton* m_openDirButton = nullptr;
    QPushButton* m_prevButton = nullptr;
    QPushButton* m_nextButton = nullptr;
    QStringList m_imagePaths;
    int m_currentIndex = -1;

    QString m_path;
    std::shared_ptr<ImageData> m_outImageData;
};
