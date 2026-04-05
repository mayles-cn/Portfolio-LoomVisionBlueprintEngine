#include "ImageLoaderModel.hpp"

#include <algorithm>

#include <QtCore/QDir>
#include <QtCore/QEvent>
#include <QtCore/QFileInfo>

#include <QtWidgets/QFileDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>

ImageLoaderModel::ImageLoaderModel() = default;

unsigned int ImageLoaderModel::nPorts(const QtNodes::PortType portType) const {
    unsigned int result = 1;

    switch (portType) {
        case QtNodes::PortType::In:
            result = 0;
            break;

        case QtNodes::PortType::Out:
            result = 1;

        default:
            break;
    }

    return result;
}

QJsonObject ImageLoaderModel::save() const {
    QJsonObject modelJson = NodeDelegateModel::save();
    if (!m_path.isEmpty()) {
        modelJson["path"] = m_path;
    }
    modelJson["currentIndex"] = m_currentIndex;
    return modelJson;
}

void ImageLoaderModel::load(QJsonObject const& jsonObj) {
    const QString path = jsonObj.value("path").toString();
    if (path.isEmpty()) {
        return;
    }

    if (QFileInfo(path).isDir()) {
        const QStringList names = collectImagesInDir(path);
        m_imagePaths.clear();
        m_imagePaths.reserve(names.size());
        QDir dir(path);
        for (const QString& name : names) {
            m_imagePaths.push_back(dir.filePath(name));
        }
    } else {
        m_imagePaths = {path};
    }

    m_path = path;
    if (m_imagePaths.isEmpty()) {
        m_currentIndex = -1;
        refreshMeta();
        return;
    }

    const int restoredIndex = jsonObj.value("currentIndex").toInt(0);
    m_currentIndex = std::clamp(restoredIndex, 0, static_cast<int>(m_imagePaths.size()) - 1);
    loadImageAt(m_currentIndex);
}

bool ImageLoaderModel::eventFilter(QObject* object, QEvent* event) {
    if (object == m_previewLabel && event->type() == QEvent::Resize) {
        if (m_outImageData && !m_outImageData->isNull()) {
            m_previewLabel->setPixmap(m_outImageData->pixmap().scaled(m_previewLabel->size(),
                                                                       Qt::KeepAspectRatio,
                                                                       Qt::SmoothTransformation));
        }
        return false;
    }

    return false;
}

void ImageLoaderModel::loadImageAt(const int index)
{
    if (m_imagePaths.isEmpty() || index < 0 || index >= m_imagePaths.size()) {
        m_outImageData.reset();
        m_currentIndex = -1;
        if (m_previewLabel) {
            m_previewLabel->setText(QStringLiteral("未加载图像"));
            m_previewLabel->setPixmap(QPixmap());
        }
        refreshMeta();
        emit dataUpdated(0);
        return;
    }

    const QString imagePath = m_imagePaths.at(index);
    m_outImageData = std::make_shared<ImageData>(imagePath);

    if (!m_outImageData || m_outImageData->isNull()) {
        m_outImageData.reset();
        if (m_previewLabel) {
            m_previewLabel->setText(QStringLiteral("图像加载失败"));
            m_previewLabel->setPixmap(QPixmap());
        }
        refreshMeta();
        emit dataUpdated(0);
        return;
    }

    m_currentIndex = index;
    if (m_previewLabel) {
        m_previewLabel->setPixmap(m_outImageData->pixmap().scaled(m_previewLabel->size(),
                                                                   Qt::KeepAspectRatio,
                                                                   Qt::SmoothTransformation));
    }
    refreshMeta();
    emit dataUpdated(0);
}

void ImageLoaderModel::refreshMeta()
{
    if (!m_nameLabel || !m_countLabel || !m_indexLabel || !m_prevButton || !m_nextButton) {
        return;
    }

    const int total = m_imagePaths.size();
    const bool hasImages = total > 0 && m_currentIndex >= 0 && m_currentIndex < total;

    const QString nameText = hasImages ? QFileInfo(m_imagePaths.at(m_currentIndex)).fileName()
                                       : QStringLiteral("-");
    m_nameLabel->setText(QStringLiteral("图片名称: %1").arg(nameText));
    m_countLabel->setText(QStringLiteral("总数: %1").arg(total));
    m_indexLabel->setText(QStringLiteral("当前第: %1").arg(hasImages ? m_currentIndex + 1 : 0));

    m_prevButton->setEnabled(total > 1);
    m_nextButton->setEnabled(total > 1);
}

QStringList ImageLoaderModel::collectImagesInDir(const QString& dirPath) const
{
    QDir dir(dirPath);
    return dir.entryList({QStringLiteral("*.png"),
                          QStringLiteral("*.jpg"),
                          QStringLiteral("*.jpeg"),
                          QStringLiteral("*.bmp"),
                          QStringLiteral("*.webp")},
                         QDir::Files,
                         QDir::Name);
}

void ImageLoaderModel::chooseSingleImage()
{
    const QString path = QFileDialog::getOpenFileName(nullptr,
                                                      tr("Open Image"),
                                                      QDir::homePath(),
                                                      tr("Image Files (*.png *.jpg *.jpeg *.bmp *.webp)"));
    if (path.isEmpty()) {
        return;
    }

    m_path = path;
    m_imagePaths = {path};
    loadImageAt(0);
}

void ImageLoaderModel::chooseDirectoryImages()
{
    const QString dirPath = QFileDialog::getExistingDirectory(nullptr,
                                                              tr("Open Image Directory"),
                                                              QDir::homePath());
    if (dirPath.isEmpty()) {
        return;
    }

    const QStringList names = collectImagesInDir(dirPath);
    m_imagePaths.clear();
    m_imagePaths.reserve(names.size());
    for (const QString& name : names) {
        m_imagePaths.push_back(QDir(dirPath).filePath(name));
    }

    m_path = dirPath;
    if (m_imagePaths.isEmpty()) {
        loadImageAt(-1);
        return;
    }

    loadImageAt(0);
}

void ImageLoaderModel::showPreviousImage()
{
    if (m_imagePaths.isEmpty() || m_currentIndex < 0) {
        return;
    }

    const int prev = (m_currentIndex - 1 + m_imagePaths.size()) % m_imagePaths.size();
    loadImageAt(prev);
}

void ImageLoaderModel::showNextImage()
{
    if (m_imagePaths.isEmpty() || m_currentIndex < 0) {
        return;
    }

    const int next = (m_currentIndex + 1) % m_imagePaths.size();
    loadImageAt(next);
}

QtNodes::NodeDataType ImageLoaderModel::dataType(QtNodes::PortType const, QtNodes::PortIndex const) const {
    return ImageData().type();
}

std::shared_ptr<QtNodes::NodeData> ImageLoaderModel::outData(QtNodes::PortIndex) {
    return m_outImageData;
}

QWidget* ImageLoaderModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* root = new QVBoxLayout(m_widget);

    auto* openRow = new QHBoxLayout();
    m_openFileButton = new QPushButton(QStringLiteral("选择单图"), m_widget);
    m_openDirButton = new QPushButton(QStringLiteral("选择文件夹"), m_widget);
    openRow->addWidget(m_openFileButton);
    openRow->addWidget(m_openDirButton);
    root->addLayout(openRow);

    m_nameLabel = new QLabel(QStringLiteral("图片名称: -"), m_widget);
    m_countLabel = new QLabel(QStringLiteral("总数: 0"), m_widget);
    m_indexLabel = new QLabel(QStringLiteral("当前第: 0"), m_widget);
    root->addWidget(m_nameLabel);
    root->addWidget(m_countLabel);
    root->addWidget(m_indexLabel);

    auto* navRow = new QHBoxLayout();
    m_prevButton = new QPushButton(QStringLiteral("上一张"), m_widget);
    m_nextButton = new QPushButton(QStringLiteral("下一张"), m_widget);
    navRow->addWidget(m_prevButton);
    navRow->addWidget(m_nextButton);
    root->addLayout(navRow);

    m_previewLabel = new QLabel(QStringLiteral("请选择图像或文件夹"), m_widget);
    m_previewLabel->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
    QFont font = m_previewLabel->font();
    font.setBold(true);
    m_previewLabel->setFont(font);
    m_previewLabel->setMinimumSize(200, 200);
    m_previewLabel->installEventFilter(this);
    root->addWidget(m_previewLabel);

    connect(m_openFileButton, &QPushButton::clicked, this, &ImageLoaderModel::chooseSingleImage);
    connect(m_openDirButton, &QPushButton::clicked, this, &ImageLoaderModel::chooseDirectoryImages);
    connect(m_prevButton, &QPushButton::clicked, this, &ImageLoaderModel::showPreviousImage);
    connect(m_nextButton, &QPushButton::clicked, this, &ImageLoaderModel::showNextImage);

    refreshMeta();
    return m_widget;
}
