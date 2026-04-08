#pragma once

#include <memory>

#include <QtNodes/internal/NodeDelegateModel.hpp>
#include <QtGui/QColor>
#include <QtCore/QJsonObject>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <opencv2/opencv.hpp>

#include "Nodes/Data/ContoursData.h"
#include "Nodes/Data/FileData.h"
#include "Nodes/Data/ImageData.h"
#include "Nodes/Data/PointData.h"
#include "Nodes/Data/PointsData.h"
#include "Nodes/Data/RectsData.h"
#include "Nodes/Data/VariantData.h"

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;

class SubflowEntryModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("子流程入口"); }
    QString name() const override { return QStringLiteral("子流程入口"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private:
    std::shared_ptr<VariantData> m_outData;
    QLabel* m_label = nullptr;
};

class SubflowExitModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("子流程出口"); }
    QString name() const override { return QStringLiteral("子流程出口"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private:
    std::shared_ptr<VariantData> m_outData;
    QLabel* m_label = nullptr;
};

class CallSubflowModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("调用函数体"); }
    QString name() const override { return QStringLiteral("调用函数体"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private:
    std::shared_ptr<VariantData> m_outData;
    QLabel* m_label = nullptr;
};

class ConditionalBranchModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("条件分支"); }
    QString name() const override { return QStringLiteral("条件分支"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
private:
    void evaluate();
    QVariant m_value;
    QVariant m_condition;
    std::shared_ptr<VariantData> m_trueOut;
    std::shared_ptr<VariantData> m_falseOut;
    QLabel* m_label = nullptr;
};

class LoopNodeModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("循环节点"); }
    QString name() const override { return QStringLiteral("循环节点"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void updateLoop();
    QVariant m_value;
    int m_count = 1;
    std::shared_ptr<VariantData> m_outArray;
    std::shared_ptr<VariantData> m_outLast;
    QLabel* m_label = nullptr;
    QSpinBox* m_spin = nullptr;
};

class RotateTransformModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("旋转变换"); }
    QString name() const override { return QStringLiteral("旋转变换"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    double m_angle = 0.0;
    double m_scale = 1.0;
    std::shared_ptr<ImageData> m_outImage;
    QWidget* m_widget = nullptr;
    QDoubleSpinBox* m_angleSpin = nullptr;
    QDoubleSpinBox* m_scaleSpin = nullptr;
};

class PerspectiveTransformModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("透视变换"); }
    QString name() const override { return QStringLiteral("透视变换"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    std::weak_ptr<PointsData> m_inPoints;
    std::shared_ptr<ImageData> m_outImage;
    QLabel* m_label = nullptr;
};

class ModelLoadModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("模型加载"); }
    QString name() const override { return QStringLiteral("模型加载"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData>, QtNodes::PortIndex) override {}
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private slots:
    void browseModel();
private:
    QWidget* m_widget = nullptr;
    QLineEdit* m_pathEdit = nullptr;
    QPushButton* m_browseButton = nullptr;
    std::shared_ptr<VariantData> m_outModel;
    QString m_modelPath;
};

class ImagePreprocessModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("图像预处理"); }
    QString name() const override { return QStringLiteral("图像预处理"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    QSize m_size = QSize(224, 224);
    std::shared_ptr<VariantData> m_outTensor;
    QWidget* m_widget = nullptr;
    QSpinBox* m_wSpin = nullptr;
    QSpinBox* m_hSpin = nullptr;
    QCheckBox* m_normalizeCheck = nullptr;
    bool m_normalize = true;
};

class InferenceExecuteModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("推理执行"); }
    QString name() const override { return QStringLiteral("推理执行"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private:
    std::shared_ptr<VariantData> m_outTensor;
    QVariant m_tensor;
    QVariant m_model;
    QLabel* m_label = nullptr;
};

class PostprocessModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("后处理"); }
    QString name() const override { return QStringLiteral("后处理"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
private:
    void process();
    QVariant m_tensor;
    std::shared_ptr<RectsData> m_outRects;
    std::shared_ptr<VariantData> m_outLabels;
    QLabel* m_label = nullptr;
};

class SegmentationInferenceModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("分割推理"); }
    QString name() const override { return QStringLiteral("分割推理"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    QVariant m_model;
    std::shared_ptr<ImageData> m_outMask;
    QLabel* m_label = nullptr;
};

class DrawRectArrayModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("绘制矩形（数组）"); }
    QString name() const override { return QStringLiteral("绘制矩形（数组）"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void draw();
    std::weak_ptr<ImageData> m_inImage;
    std::weak_ptr<ContoursData> m_inContours;
    std::weak_ptr<RectsData> m_inRects;
    std::weak_ptr<VariantData> m_inColor;
    std::shared_ptr<ImageData> m_outImage;
    QWidget* m_widget = nullptr;
    QSpinBox* m_thickness = nullptr;
    QSpinBox* m_rSpin = nullptr;
    QSpinBox* m_gSpin = nullptr;
    QSpinBox* m_bSpin = nullptr;
    int m_thicknessValue = 2;
    QColor m_color = QColor(0, 255, 0);
};

class CircleHoughModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("圆检测"); }
    QString name() const override { return QStringLiteral("圆检测"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    std::shared_ptr<RectsData> m_outRects;
    std::shared_ptr<ImageData> m_outAnnotated;

    QWidget* m_widget = nullptr;
    QLabel* m_statusLabel = nullptr;
    QDoubleSpinBox* m_dpSpin = nullptr;
    QDoubleSpinBox* m_minDistSpin = nullptr;
    QDoubleSpinBox* m_param1Spin = nullptr;
    QDoubleSpinBox* m_param2Spin = nullptr;
    QSpinBox* m_minRadiusSpin = nullptr;
    QSpinBox* m_maxRadiusSpin = nullptr;

    double m_dp = 1.2;
    double m_minDist = 30.0;
    double m_param1 = 120.0;
    double m_param2 = 24.0;
    int m_minRadius = 0;
    int m_maxRadius = 0;
};

class DrawTextModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("绘制文本"); }
    QString name() const override { return QStringLiteral("绘制文本"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    std::weak_ptr<VariantData> m_inText;
    std::weak_ptr<PointData> m_inPoint;
    std::weak_ptr<VariantData> m_inColor;
    std::weak_ptr<VariantData> m_inScale;
    std::weak_ptr<VariantData> m_inThickness;
    std::shared_ptr<ImageData> m_outImage;

    QWidget* m_widget = nullptr;
    QLineEdit* m_textEdit = nullptr;
    QSpinBox* m_xSpin = nullptr;
    QSpinBox* m_ySpin = nullptr;
    QSpinBox* m_rSpin = nullptr;
    QSpinBox* m_gSpin = nullptr;
    QSpinBox* m_bSpin = nullptr;
    QDoubleSpinBox* m_scaleSpin = nullptr;
    QSpinBox* m_thicknessSpin = nullptr;

    QString m_text = QStringLiteral("Text");
    QPoint m_point = QPoint(20, 40);
    QColor m_color = QColor(0, 255, 255);
    double m_scale = 1.0;
    int m_thickness = 2;
};

class DrawPointsModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("绘制点集"); }
    QString name() const override { return QStringLiteral("绘制点集"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<ImageData> m_inImage;
    std::weak_ptr<PointsData> m_inPoints;
    std::weak_ptr<VariantData> m_inColor;
    std::weak_ptr<VariantData> m_inRadius;
    std::weak_ptr<VariantData> m_inThickness;
    std::shared_ptr<ImageData> m_outImage;

    QWidget* m_widget = nullptr;
    QLabel* m_statusLabel = nullptr;
    QSpinBox* m_rSpin = nullptr;
    QSpinBox* m_gSpin = nullptr;
    QSpinBox* m_bSpin = nullptr;
    QSpinBox* m_radiusSpin = nullptr;
    QSpinBox* m_thicknessSpin = nullptr;

    QColor m_color = QColor(0, 0, 255);
    int m_radius = 3;
    int m_thickness = -1;
};

class RectsToPointsBridgeModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("矩形转点集"); }
    QString name() const override { return QStringLiteral("矩形转点集"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<RectsData> m_inRects;
    std::shared_ptr<PointsData> m_outPoints;
    std::shared_ptr<VariantData> m_outCount;
    QComboBox* m_modeCombo = nullptr;
    QLabel* m_statusLabel = nullptr;
    int m_mode = 0; // 0 center, 1 corners
};

class PointsToRectsBridgeModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("点集转矩形"); }
    QString name() const override { return QStringLiteral("点集转矩形"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void process();
    std::weak_ptr<PointsData> m_inPoints;
    std::weak_ptr<VariantData> m_inWidth;
    std::weak_ptr<VariantData> m_inHeight;
    std::shared_ptr<RectsData> m_outRects;
    QSpinBox* m_widthSpin = nullptr;
    QSpinBox* m_heightSpin = nullptr;
    QLabel* m_statusLabel = nullptr;
    int m_width = 10;
    int m_height = 10;
};

class VideoDecodeModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    VideoDecodeModel();
    ~VideoDecodeModel() override;
    QString caption() const override { return QStringLiteral("视频解码"); }
    QString name() const override { return QStringLiteral("视频解码"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData>, QtNodes::PortIndex) override {}
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private slots:
    void openVideo();
    void nextFrame();
private:
    bool readFrame(int index);
    QWidget* m_widget = nullptr;
    QLineEdit* m_pathEdit = nullptr;
    QPushButton* m_openButton = nullptr;
    QPushButton* m_nextButton = nullptr;
    QLabel* m_infoLabel = nullptr;
    cv::VideoCapture* m_cap = nullptr;
    int m_totalFrames = 0;
    int m_currentFrame = 0;
    std::shared_ptr<ImageData> m_outImage;
};

class VideoEncodeOutputModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    VideoEncodeOutputModel();
    ~VideoEncodeOutputModel() override;
    QString caption() const override { return QStringLiteral("视频编码输出"); }
    QString name() const override { return QStringLiteral("视频编码输出"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
private slots:
    void choosePath();
    void startWriter();
    void stopWriter();
private:
    void tryWriteFrame(const QImage& image);
    QWidget* m_widget = nullptr;
    QLineEdit* m_pathEdit = nullptr;
    QPushButton* m_chooseButton = nullptr;
    QPushButton* m_startButton = nullptr;
    QPushButton* m_stopButton = nullptr;
    QLabel* m_infoLabel = nullptr;
    QSpinBox* m_fpsSpin = nullptr;
    cv::VideoWriter* m_writer = nullptr;
    std::shared_ptr<FileData> m_outFile;
};

class LogicCompareModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("逻辑比较"); }
    QString name() const override { return QStringLiteral("逻辑比较"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex portIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void evaluate();
    QVariant m_a;
    QVariant m_b;
    std::shared_ptr<VariantData> m_out;
    QComboBox* m_op = nullptr;
    int m_operatorIndex = 0;
};

class BooleanVariableModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("布尔变量"); }
    QString name() const override { return QStringLiteral("布尔变量"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void updateOut(bool v);
    std::shared_ptr<VariantData> m_out;
    QCheckBox* m_check = nullptr;
    bool m_value = false;
};

class PointVariableModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("点变量"); }
    QString name() const override { return QStringLiteral("点变量"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType portType, QtNodes::PortIndex portIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex port) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void updateOut(const QPoint& p);
    std::shared_ptr<PointData> m_outPoint;
    std::shared_ptr<VariantData> m_outVariant;
    QSpinBox* m_x = nullptr;
    QSpinBox* m_y = nullptr;
    QPoint m_point = QPoint(0, 0);
};

class ArrayVariableModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return QStringLiteral("数组变量"); }
    QString name() const override { return QStringLiteral("数组变量"); }
    unsigned nPorts(QtNodes::PortType portType) const override;
    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override;
    void setInData(std::shared_ptr<QtNodes::NodeData> nodeData, QtNodes::PortIndex) override;
    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override;
    QWidget* embeddedWidget() override;
    QJsonObject save() const override;
    void load(const QJsonObject& json) override;
private:
    void updateOut(const QString& text);
    std::shared_ptr<VariantData> m_out;
    QLineEdit* m_edit = nullptr;
    QString m_text;
};
