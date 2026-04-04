#pragma once

#include <QLabel>
#include <QString>

#include <QtNodes/internal/NodeDelegateModel.hpp>

#include "Nodes/Data/VariantData.h"

class PlannedPlaceholderBaseModel : public QtNodes::NodeDelegateModel {
public:
    PlannedPlaceholderBaseModel(QString displayName,
                                QString inputType,
                                QString outputType,
                                QString description)
        : m_displayName(std::move(displayName))
        , m_inputType(std::move(inputType))
        , m_outputType(std::move(outputType))
        , m_description(std::move(description))
    {
    }

    QString caption() const override { return m_displayName; }

    QString name() const override { return m_displayName; }

    unsigned nPorts(QtNodes::PortType) const override { return 0; }

    QtNodes::NodeDataType dataType(QtNodes::PortType, QtNodes::PortIndex) const override
    {
        return VariantData().type();
    }

    void setInData(std::shared_ptr<QtNodes::NodeData>, QtNodes::PortIndex) override {}

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex) override { return nullptr; }

    QWidget* embeddedWidget() override
    {
        if (!m_widget) {
            m_widget = new QLabel(
                QStringLiteral("占位节点\n输入类型：%1\n输出类型：%2\n说明：%3")
                    .arg(m_inputType, m_outputType, m_description));
            m_widget->setWordWrap(true);
            m_widget->setMinimumWidth(180);
        }
        return m_widget;
    }

private:
    QString m_displayName;
    QString m_inputType;
    QString m_outputType;
    QString m_description;
    QLabel* m_widget = nullptr;
};

#define DECLARE_PLANNED_PLACEHOLDER_MODEL(                                                       \
    ClassName, DisplayName, InputType, OutputType, Description)                                  \
    class ClassName final : public PlannedPlaceholderBaseModel {                                  \
    public:                                                                                       \
        ClassName()                                                                               \
            : PlannedPlaceholderBaseModel(QStringLiteral(DisplayName),                            \
                                          QStringLiteral(InputType),                              \
                                          QStringLiteral(OutputType),                             \
                                          QStringLiteral(Description))                            \
        {                                                                                         \
        }                                                                                         \
    };

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VideoSourceInputPlaceholderModel,
    "视频源输入",
    "文件",
    "视频流/图像",
    "计划节点：需要补充视频解码与帧读取逻辑。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ScreenSourceCapturePlaceholderModel,
    "屏幕源捕获",
    "无/屏幕选择",
    "图像/视频流",
    "计划节点：建议后续接入 DXGI 或平台捕获接口。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ResultExportPlaceholderModel,
    "结果导出",
    "图像/视频流/文本",
    "文件",
    "计划节点：需要补充统一导出器。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ScalarVariablePlaceholderModel,
    "标量变量",
    "数值",
    "数值",
    "计划节点：用于统一阈值/超参数管理。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    StringVariablePlaceholderModel,
    "字符串变量",
    "字符串",
    "字符串",
    "计划节点：用于标签与路径复用。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SubflowEntryPlaceholderModel,
    "子流程入口",
    "任意",
    "任意",
    "计划节点：函数体输入端口定义。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SubflowExitPlaceholderModel,
    "子流程出口",
    "任意",
    "任意",
    "计划节点：函数体输出端口定义。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CallSubflowPlaceholderModel,
    "调用函数体",
    "任意",
    "任意",
    "计划节点：调用已封装子流程。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ConditionalBranchPlaceholderModel,
    "条件分支",
    "布尔/数值",
    "多路输出",
    "计划节点：流程控制分流。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    LoopNodePlaceholderModel,
    "循环节点",
    "任意",
    "任意",
    "计划节点：流程循环与迭代。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    RotateTransformPlaceholderModel,
    "旋转变换",
    "图像/角度",
    "图像",
    "计划节点：图像旋转与插值策略。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PerspectiveTransformPlaceholderModel,
    "透视变换",
    "图像/点集",
    "图像",
    "计划节点：四点透视矫正。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ColorThresholdSegmentationPlaceholderModel,
    "颜色阈值分割",
    "图像/阈值",
    "图像",
    "计划节点：HSV/颜色区间分割。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    GammaCorrectionPlaceholderModel,
    "伽马校正",
    "图像/数值",
    "图像",
    "计划节点：亮度与对比增强。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ErodePlaceholderModel,
    "腐蚀",
    "图像/核参数",
    "图像",
    "计划节点：形态学腐蚀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DilatePlaceholderModel,
    "膨胀",
    "图像/核参数",
    "图像",
    "计划节点：形态学膨胀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MorphOpenPlaceholderModel,
    "开运算",
    "图像/核参数",
    "图像",
    "计划节点：先腐蚀后膨胀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MorphClosePlaceholderModel,
    "闭运算",
    "图像/核参数",
    "图像",
    "计划节点：先膨胀后腐蚀。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    MorphGradientPlaceholderModel,
    "形态学梯度",
    "图像/核参数",
    "图像",
    "计划节点：形态学边缘增强。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CornerDetectionPlaceholderModel,
    "角点检测",
    "图像/参数",
    "点集合",
    "计划节点：Harris/FAST 检测。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ContourExtractionPlaceholderModel,
    "轮廓提取",
    "图像",
    "轮廓集合",
    "计划节点：轮廓查找与层级输出。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    KeypointDescriptorPlaceholderModel,
    "关键点描述子",
    "图像",
    "特征向量",
    "计划节点：ORB/SIFT 等。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ModelLoadPlaceholderModel,
    "模型加载",
    "文件",
    "模型",
    "计划节点：ONNX/IR 模型载入。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    ImagePreprocessPlaceholderModel,
    "图像预处理",
    "图像/参数",
    "张量",
    "计划节点：Resize/Normalize/Pad。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    InferenceExecutePlaceholderModel,
    "推理执行",
    "张量/模型",
    "张量",
    "计划节点：执行神经网络前向推理。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    PostprocessPlaceholderModel,
    "后处理",
    "张量",
    "矩形集合/标签",
    "计划节点：NMS 与阈值筛选。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    SegmentationInferencePlaceholderModel,
    "分割推理",
    "图像/模型",
    "掩膜图像",
    "计划节点：语义/实例分割。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    DrawRectArrayPlaceholderModel,
    "绘制矩形（数组）",
    "图像/数组",
    "图像",
    "计划节点：数组/多边形绘制。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VideoDecodePlaceholderModel,
    "视频解码",
    "文件",
    "视频流",
    "计划节点：视频文件解码。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    VideoEncodeOutputPlaceholderModel,
    "视频编码输出",
    "图像序列",
    "文件",
    "计划节点：视频编码与导出。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    CameraCapturePlaceholderModel,
    "摄像头采集",
    "无/设备参数",
    "图像",
    "规划别名：当前对应输入源中的摄像头输入能力。")

DECLARE_PLANNED_PLACEHOLDER_MODEL(
    LogicComparePlaceholderModel,
    "逻辑比较",
    "数值/字符串",
    "布尔",
    "计划节点：比较大小和相等性。")

#undef DECLARE_PLANNED_PLACEHOLDER_MODEL
