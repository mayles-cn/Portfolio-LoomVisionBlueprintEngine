#include "FaceDetectionModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/objdetect.hpp>
#include <opencv2/imgproc.hpp>

#include <algorithm>
#include <array>
#include <set>

#include <QCheckBox>
#include <QCoreApplication>
#include <QDoubleSpinBox>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFormLayout>
#include <QFutureWatcher>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

namespace {

QString readConfiguredFaceCascadePath()
{
    const QString appDir = QCoreApplication::applicationDirPath();
    const QStringList configCandidates = {
        QDir(appDir).filePath(QStringLiteral("../../config/opencv_runtime.json")),
        QDir(appDir).filePath(QStringLiteral("../config/opencv_runtime.json")),
        QDir(appDir).filePath(QStringLiteral("config/opencv_runtime.json")),
        QDir::current().filePath(QStringLiteral("config/opencv_runtime.json")),
        QDir::current().filePath(QStringLiteral("opencv_runtime.json"))};

    for (const QString& configPath : configCandidates) {
        QFile file(configPath);
        if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
            continue;
        }
        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (!doc.isObject()) {
            continue;
        }
        const QString configured = doc.object().value(QStringLiteral("faceCascadePath")).toString().trimmed();
        if (!configured.isEmpty()) {
            return configured;
        }
    }
    return {};
}

std::vector<std::string> buildCascadeCandidates(const QStringList& xmlNames,
                                                const QString& configuredPath)
{
    std::vector<std::string> candidates;
    std::set<std::string> seen;

    auto pushCandidate = [&](const QString& path) {
        const QString normalized = QDir::cleanPath(path.trimmed());
        if (normalized.isEmpty()) {
            return;
        }
        const std::string key = normalized.toStdString();
        if (seen.insert(key).second) {
            candidates.push_back(key);
        }
    };

    if (!configuredPath.isEmpty()) {
        QFileInfo configuredInfo(configuredPath);
        if (configuredInfo.isDir()) {
            for (const QString& xmlName : xmlNames) {
                pushCandidate(QDir(configuredInfo.absoluteFilePath()).filePath(xmlName));
            }
        } else {
            pushCandidate(configuredInfo.absoluteFilePath());
            if (configuredInfo.suffix().isEmpty()) {
                pushCandidate(configuredInfo.absoluteFilePath() + QStringLiteral(".xml"));
            }
            const QString parentDir = configuredInfo.absoluteDir().absolutePath();
            for (const QString& xmlName : xmlNames) {
                pushCandidate(QDir(parentDir).filePath(xmlName));
            }
        }
    }

    const QString appDir = QCoreApplication::applicationDirPath();
    const QStringList roots = {
        appDir,
        QDir(appDir).filePath(QStringLiteral("haarcascades")),
        QDir(appDir).filePath(QStringLiteral("../haarcascades")),
        QDir(appDir).filePath(QStringLiteral("../share/opencv4/haarcascades")),
        QDir(appDir).filePath(QStringLiteral("../etc/haarcascades")),
        QDir::currentPath()};

    for (const QString& root : roots) {
        for (const QString& xmlName : xmlNames) {
            pushCandidate(QDir(root).filePath(xmlName));
        }
    }

    for (const QString& xmlName : xmlNames) {
        try {
            const auto found = cv::samples::findFile(
                QStringLiteral("haarcascades/%1").arg(xmlName).toStdString(), false);
            if (!found.empty()) {
                candidates.push_back(found);
            }
        } catch (...) {
        }
    }

#ifdef _WIN32
    const QStringList winRoots = {
        QStringLiteral("C:/opencv/build/etc/haarcascades"),
        QStringLiteral("C:/opencv/etc/haarcascades"),
        QStringLiteral("C:/vcpkg/installed/x64-windows/share/opencv4/haarcascades")};
    for (const QString& root : winRoots) {
        for (const QString& xmlName : xmlNames) {
            pushCandidate(QDir(root).filePath(xmlName));
        }
    }
#endif

    for (const QString& xmlName : xmlNames) {
        pushCandidate(xmlName);
    }

    return candidates;
}

bool loadCascadeFromCandidates(cv::CascadeClassifier& classifier, const std::vector<std::string>& candidates)
{
    for (const auto& candidate : candidates) {
        if (!candidate.empty() && classifier.load(candidate)) {
            return true;
        }
    }
    return false;
}

cv::CascadeClassifier& globalFaceClassifier()
{
    static cv::CascadeClassifier classifier;
    if (classifier.empty()) {
        const QString configuredPath = readConfiguredFaceCascadePath();
        const QStringList xmlNames = {
            QStringLiteral("haarcascade_frontalface_c.xml"),
            QStringLiteral("haarcascade_frontalface_default.xml"),
            QStringLiteral("haarcascade_frontalface_alt2.xml"),
            QStringLiteral("haarcascade_frontalface_alt.xml")};
        loadCascadeFromCandidates(classifier, buildCascadeCandidates(xmlNames, configuredPath));
    }
    return classifier;
}

cv::CascadeClassifier& globalEyeClassifier()
{
    static cv::CascadeClassifier classifier;
    if (classifier.empty()) {
        const QString configuredPath = readConfiguredFaceCascadePath();
        const QStringList xmlNames = {
            QStringLiteral("haarcascade_eye_tree_eyeglasses.xml"),
            QStringLiteral("haarcascade_eye.xml")};
        loadCascadeFromCandidates(classifier, buildCascadeCandidates(xmlNames, configuredPath));
    }
    return classifier;
}

} // namespace

FaceDetectionModel::FaceDetectionModel() {
    connect(&m_watcher, &QFutureWatcher<DetectResult>::finished,
            this, &FaceDetectionModel::processFinished);
}

unsigned FaceDetectionModel::nPorts(QtNodes::PortType portType) const {
    return portType == QtNodes::PortType::In ? 1 : 2;
}

QtNodes::NodeDataType FaceDetectionModel::dataType(QtNodes::PortType portType,
                                                    QtNodes::PortIndex portIndex) const {
    if (portType == QtNodes::PortType::In) return ImageData().type();
    switch (portIndex) {
        case 0: return ImageData().type();   // 标注图
        case 1: return RectsData().type();   // 人脸矩形数组
        default: return ImageData().type();
    }
}

void FaceDetectionModel::setInData(std::shared_ptr<QtNodes::NodeData> nodeData,
                                    QtNodes::PortIndex portIndex) {
    if (portIndex != 0) return;
    m_inImage = std::dynamic_pointer_cast<ImageData>(nodeData);
    const auto img = m_inImage.lock();
    if (!img || img->isNull()) {
        m_outAnnotated.reset();
        m_outRects.reset();
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }
    m_pending = img->image();
    requestProcess();
}

std::shared_ptr<QtNodes::NodeData> FaceDetectionModel::outData(QtNodes::PortIndex port) {
    if (port == 0) return m_outAnnotated;
    return m_outRects;
}

QWidget* FaceDetectionModel::embeddedWidget() {
    if (!m_widget) {
        m_widget = new QWidget();
        auto* layout = new QVBoxLayout(m_widget);
        layout->setContentsMargins(4, 4, 4, 4);
        layout->setSpacing(4);

        auto* form = new QFormLayout();
        form->setSpacing(3);

        m_scaleSpin = new QDoubleSpinBox();
        m_scaleSpin->setRange(1.01, 3.0);
        m_scaleSpin->setSingleStep(0.05);
        m_scaleSpin->setValue(m_scaleFactor);
        m_scaleSpin->setDecimals(2);
        form->addRow(QStringLiteral("缩放因子"), m_scaleSpin);

        m_neighborsSpin = new QSpinBox();
        m_neighborsSpin->setRange(1, 20);
        m_neighborsSpin->setValue(m_minNeighbors);
        form->addRow(QStringLiteral("最小邻居数"), m_neighborsSpin);

        m_minWSpin = new QSpinBox();
        m_minWSpin->setRange(8, 512);
        m_minWSpin->setValue(m_minSize.width());
        form->addRow(QStringLiteral("最小宽度"), m_minWSpin);

        m_minHSpin = new QSpinBox();
        m_minHSpin->setRange(8, 512);
        m_minHSpin->setValue(m_minSize.height());
        form->addRow(QStringLiteral("最小高度"), m_minHSpin);

        layout->addLayout(form);

        m_landmarksCheck = new QCheckBox(QStringLiteral("绘制关键点"));
        m_landmarksCheck->setChecked(m_drawLandmarks);
        layout->addWidget(m_landmarksCheck);

        m_statusLabel = new QLabel(QStringLiteral("等待输入..."));
        m_statusLabel->setWordWrap(true);
        m_statusLabel->setMinimumWidth(160);
        layout->addWidget(m_statusLabel);

        connect(m_scaleSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double v) {
            m_scaleFactor = v; requestProcess();
        });
        connect(m_neighborsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_minNeighbors = v; requestProcess();
        });
        connect(m_minWSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_minSize.setWidth(v); requestProcess();
        });
        connect(m_minHSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int v) {
            m_minSize.setHeight(v); requestProcess();
        });
        connect(m_landmarksCheck, &QCheckBox::checkStateChanged, this, [this](Qt::CheckState s) {
            m_drawLandmarks = (s == Qt::Checked); requestProcess();
        });
    }
    return m_widget;
}

void FaceDetectionModel::requestProcess() {
    if (m_watcher.isRunning()) return;
    if (m_pending.isNull()) return;
    QImage img = m_pending;
    m_pending = QImage();
    auto future = QtConcurrent::run(processImage, img, m_scaleFactor, m_minNeighbors,
                                    m_minSize, m_drawLandmarks);
    m_watcher.setFuture(future);
}

void FaceDetectionModel::processFinished() {
    auto result = m_watcher.result();

    m_outAnnotated = std::make_shared<ImageData>(result.annotated);

    QList<QRect> rectList;
    for (const auto& r : result.faces) {
        rectList.append(r);
    }
    m_outRects = std::make_shared<RectsData>(rectList);

    if (m_statusLabel) {
        if (result.faces.isEmpty() && globalFaceClassifier().empty()) {
            m_statusLabel->setText(
                QStringLiteral("错误: 无法加载级联分类器\n请将 haarcascade_frontalface_c.xml\n放到程序目录"));
        } else {
            m_statusLabel->setText(QStringLiteral("检测到 %1 张人脸").arg(result.faces.size()));
        }
    }

    emit dataUpdated(0);
    emit dataUpdated(1);

    // 如果 pending 中还有待处理帧，继续处理
    if (!m_pending.isNull()) requestProcess();
}

FaceDetectionModel::DetectResult FaceDetectionModel::processImage(const QImage& image,
                                                                    double scaleFactor,
                                                                    int minNeighbors,
                                                                    QSize minSize,
                                                                    bool drawLandmarks) {
    DetectResult result;
    auto& clf = globalFaceClassifier();
    if (clf.empty()) {
        result.annotated = image;
        return result;
    }

    cv::Mat src = QImageToMat(image);
    cv::Mat gray;
    if (src.channels() == 1) {
        gray = src.clone();
    } else {
        cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    }
    cv::equalizeHist(gray, gray);

    std::vector<cv::Rect> faces;
    clf.detectMultiScale(gray, faces, scaleFactor, minNeighbors, 0,
                         cv::Size(minSize.width(), minSize.height()));

    // 绘制检测框与关键点
    cv::Mat annotated;
    if (src.channels() == 1) {
        cv::cvtColor(src, annotated, cv::COLOR_GRAY2BGR);
    } else {
        annotated = src.clone();
    }

    auto& eyeCascade = globalEyeClassifier();

    for (const auto& face : faces) {
        result.faces.append(QRect(face.x, face.y, face.width, face.height));

        // 绘制人脸矩形框（绿色）
        cv::rectangle(annotated, face, cv::Scalar(0, 255, 0), 2);

        if (drawLandmarks) {
            cv::Point leftEye(face.x + static_cast<int>(face.width * 0.32),
                              face.y + static_cast<int>(face.height * 0.38));
            cv::Point rightEye(face.x + static_cast<int>(face.width * 0.68),
                               face.y + static_cast<int>(face.height * 0.38));

            // 眼睛优先在 ROI 内检测，失败时回退到几何估计
            if (!eyeCascade.empty()) {
                const cv::Rect faceBound = face & cv::Rect(0, 0, gray.cols, gray.rows);
                if (faceBound.width > 0 && faceBound.height > 0) {
                    std::vector<cv::Rect> eyes;
                    eyeCascade.detectMultiScale(
                        gray(faceBound),
                        eyes,
                        1.1,
                        3,
                        0,
                        cv::Size(std::max(10, faceBound.width / 8), std::max(10, faceBound.height / 8)));

                    std::vector<cv::Point> eyeCenters;
                    eyeCenters.reserve(eyes.size());
                    for (const auto& eye : eyes) {
                        const int cy = eye.y + eye.height / 2;
                        if (cy > static_cast<int>(faceBound.height * 0.7)) {
                            continue;
                        }
                        eyeCenters.emplace_back(faceBound.x + eye.x + eye.width / 2,
                                                faceBound.y + eye.y + eye.height / 2);
                    }

                    if (eyeCenters.size() >= 2) {
                        std::sort(eyeCenters.begin(),
                                  eyeCenters.end(),
                                  [](const cv::Point& a, const cv::Point& b) { return a.x < b.x; });
                        leftEye = eyeCenters.front();
                        rightEye = eyeCenters.back();
                    }
                }
            }

            const cv::Point nose(face.x + face.width / 2,
                                 face.y + static_cast<int>(face.height * 0.58));
            const cv::Point mouthLeft(face.x + static_cast<int>(face.width * 0.35),
                                      face.y + static_cast<int>(face.height * 0.76));
            const cv::Point mouthRight(face.x + static_cast<int>(face.width * 0.65),
                                       face.y + static_cast<int>(face.height * 0.76));

            const int pointRadius = std::max(2, face.width / 30);
            cv::circle(annotated, leftEye, pointRadius, cv::Scalar(255, 100, 0), -1, cv::LINE_AA);
            cv::circle(annotated, rightEye, pointRadius, cv::Scalar(255, 100, 0), -1, cv::LINE_AA);
            cv::circle(annotated, nose, pointRadius, cv::Scalar(0, 220, 220), -1, cv::LINE_AA);
            cv::circle(annotated, mouthLeft, pointRadius, cv::Scalar(0, 0, 255), -1, cv::LINE_AA);
            cv::circle(annotated, mouthRight, pointRadius, cv::Scalar(0, 0, 255), -1, cv::LINE_AA);
        }
    }

    result.annotated = MatToQImage(annotated);
    return result;
}

QJsonObject FaceDetectionModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("scaleFactor")] = m_scaleFactor;
    json[QStringLiteral("minNeighbors")] = m_minNeighbors;
    json[QStringLiteral("minWidth")] = m_minSize.width();
    json[QStringLiteral("minHeight")] = m_minSize.height();
    json[QStringLiteral("drawLandmarks")] = m_drawLandmarks;
    return json;
}

void FaceDetectionModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);

    m_scaleFactor = std::clamp(json.value(QStringLiteral("scaleFactor")).toDouble(m_scaleFactor), 1.01, 3.0);
    m_minNeighbors = std::clamp(json.value(QStringLiteral("minNeighbors")).toInt(m_minNeighbors), 1, 20);
    m_minSize.setWidth(std::clamp(json.value(QStringLiteral("minWidth")).toInt(m_minSize.width()), 8, 512));
    m_minSize.setHeight(std::clamp(json.value(QStringLiteral("minHeight")).toInt(m_minSize.height()), 8, 512));
    m_drawLandmarks = json.value(QStringLiteral("drawLandmarks")).toBool(m_drawLandmarks);

    if (embeddedWidget()) {
        QSignalBlocker b1(m_scaleSpin);
        QSignalBlocker b2(m_neighborsSpin);
        QSignalBlocker b3(m_minWSpin);
        QSignalBlocker b4(m_minHSpin);
        QSignalBlocker b5(m_landmarksCheck);
        m_scaleSpin->setValue(m_scaleFactor);
        m_neighborsSpin->setValue(m_minNeighbors);
        m_minWSpin->setValue(m_minSize.width());
        m_minHSpin->setValue(m_minSize.height());
        m_landmarksCheck->setChecked(m_drawLandmarks);
    }
}
