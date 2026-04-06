#include "FaceDetectionModel.h"
#include "Nodes/Conversor/MatQt.h"
#include "Nodes/Data/DataInclude.h"

#include <opencv2/objdetect.hpp>
#include <opencv2/imgproc.hpp>

#include <QCheckBox>
#include <QCoreApplication>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QFutureWatcher>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QtConcurrent/QtConcurrent>

// 尝试从 OpenCV 数据目录加载正面人脸级联分类器
static cv::CascadeClassifier& globalFaceClassifier() {
    static cv::CascadeClassifier clf;
    if (clf.empty()) {
        // 在 Windows 上，cv::samples::findFile 经常因未设 OPENCV_SAMPLES_DATA_PATH 而失败
        // 因此主动构造多条搜索路径
        std::string appDir = QCoreApplication::applicationDirPath().toStdString();
        const std::string xmlName = "haarcascade_frontalface_default.xml";

        std::vector<std::string> candidates;
        // 1) 尝试 OpenCV 的标准搜索
        try {
            auto found = cv::samples::findFile("haarcascades/" + xmlName, false);
            if (!found.empty()) candidates.push_back(found);
        } catch (...) { /* findFile 可能抛异常 */ }

        // 2) 基于 OpenCV_DIR 的典型安装路径（Windows vcpkg / official release）
        candidates.push_back(appDir + "/" + xmlName);
        candidates.push_back(appDir + "/haarcascades/" + xmlName);
        candidates.push_back(appDir + "/../share/opencv4/haarcascades/" + xmlName);
        candidates.push_back(appDir + "/../etc/haarcascades/" + xmlName);

        // 3) 常见 OpenCV 安装路径
#ifdef _WIN32
        candidates.push_back("C:/opencv/build/etc/haarcascades/" + xmlName);
        candidates.push_back("C:/opencv/etc/haarcascades/" + xmlName);
        // vcpkg 路径
        candidates.push_back("C:/vcpkg/installed/x64-windows/share/opencv4/haarcascades/" + xmlName);
#endif
        // 4) 当前目录
        candidates.push_back(xmlName);

        for (const auto& p : candidates) {
            if (!p.empty() && clf.load(p)) break;
        }
    }
    return clf;
}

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
            m_statusLabel->setText(QStringLiteral("错误: 无法加载级联分类器\n请将 haarcascade_frontalface_default.xml\n放到程序目录"));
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

    // 绘制检测框与简化关键点（眼睛估算位置）
    cv::Mat annotated;
    if (src.channels() == 1) {
        cv::cvtColor(src, annotated, cv::COLOR_GRAY2BGR);
    } else {
        annotated = src.clone();
    }

    for (const auto& face : faces) {
        result.faces.append(QRect(face.x, face.y, face.width, face.height));

        // 绘制人脸矩形框（绿色）
        cv::rectangle(annotated, face, cv::Scalar(0, 255, 0), 2);

        if (drawLandmarks) {
            // 估算眼睛中心关键点（基于人脸比例）
            int ex = face.x + face.width / 4;
            int ey = face.y + face.height / 3;
            int er = face.width / 10;

            // 左眼（蓝色）
            cv::circle(annotated, cv::Point(ex, ey), er, cv::Scalar(255, 100, 0), 2);
            // 右眼（蓝色）
            cv::circle(annotated, cv::Point(face.x + 3 * face.width / 4, ey), er,
                       cv::Scalar(255, 100, 0), 2);
            // 鼻子（黄色）
            cv::circle(annotated,
                       cv::Point(face.x + face.width / 2, face.y + face.height * 11 / 20),
                       face.width / 12, cv::Scalar(0, 220, 220), 2);
            // 嘴巴（红色）
            int mouthY = face.y + face.height * 3 / 4;
            int mouthW = face.width / 3;
            cv::ellipse(annotated,
                        cv::Point(face.x + face.width / 2, mouthY),
                        cv::Size(mouthW, face.height / 10),
                        0, 0, 180,
                        cv::Scalar(0, 0, 255), 2);

            // 轮廓关键点（青色圆点）
            const std::vector<cv::Point2f> outline = {
                {(float)(face.x + face.width * 0.1f), (float)(face.y + face.height * 0.5f)},
                {(float)(face.x + face.width * 0.9f), (float)(face.y + face.height * 0.5f)},
                {(float)(face.x + face.width * 0.5f), (float)(face.y + face.height * 0.95f)},
            };
            for (const auto& pt : outline) {
                cv::circle(annotated, pt, 3, cv::Scalar(255, 255, 0), -1);
            }
        }
    }

    result.annotated = MatToQImage(annotated);
    return result;
}
