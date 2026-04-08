#include "ImplementedPlannedModels.h"

#include <algorithm>
#include <cmath>

#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QSignalBlocker>
#include <QtGui/QPainter>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFileDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

#include "Nodes/Conversor/MatQt.h"

namespace {
QVariant toVariant(std::shared_ptr<QtNodes::NodeData> const& node)
{
    auto v = std::dynamic_pointer_cast<VariantData>(node);
    return v ? v->variant() : QVariant();
}

bool variantTruthy(const QVariant& value)
{
    if (!value.isValid()) return false;
    if (value.metaType().id() == QMetaType::Bool) return value.toBool();
    if (value.canConvert<double>()) return value.toDouble() != 0.0;
    return !value.toString().isEmpty();
}

bool variantToDouble(const QVariant& value, double& out)
{
    bool ok = false;
    const double parsed = value.toDouble(&ok);
    if (!ok) {
        return false;
    }
    out = parsed;
    return true;
}

bool variantToInt(const QVariant& value, int& out)
{
    bool ok = false;
    const int parsed = value.toInt(&ok);
    if (!ok) {
        return false;
    }
    out = parsed;
    return true;
}

QColor variantToColor(const QVariant& value, const QColor& fallback)
{
    if (!value.isValid()) {
        return fallback;
    }

    if (value.canConvert<QColor>()) {
        const QColor color = value.value<QColor>();
        if (color.isValid()) {
            return color;
        }
    }

    const QColor parsed(value.toString().trimmed());
    return parsed.isValid() ? parsed : fallback;
}
} // namespace

unsigned SubflowEntryModel::nPorts(QtNodes::PortType t) const { return t == QtNodes::PortType::In ? 1 : (t == QtNodes::PortType::Out ? 1 : 0); }
QtNodes::NodeDataType SubflowEntryModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void SubflowEntryModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex) { m_outData = std::make_shared<VariantData>(toVariant(n)); if (m_label) m_label->setText(QStringLiteral("入口已接收")); emit dataUpdated(0); }
std::shared_ptr<QtNodes::NodeData> SubflowEntryModel::outData(QtNodes::PortIndex) { return m_outData; }
QWidget* SubflowEntryModel::embeddedWidget() { if (!m_label) m_label = new QLabel(QStringLiteral("子流程入口：将输入转发")); return m_label; }

unsigned SubflowExitModel::nPorts(QtNodes::PortType t) const { return t == QtNodes::PortType::In ? 1 : (t == QtNodes::PortType::Out ? 1 : 0); }
QtNodes::NodeDataType SubflowExitModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void SubflowExitModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex) { m_outData = std::make_shared<VariantData>(toVariant(n)); if (m_label) m_label->setText(QStringLiteral("出口已接收")); emit dataUpdated(0); }
std::shared_ptr<QtNodes::NodeData> SubflowExitModel::outData(QtNodes::PortIndex) { return m_outData; }
QWidget* SubflowExitModel::embeddedWidget() { if (!m_label) m_label = new QLabel(QStringLiteral("子流程出口：将输入转发")); return m_label; }

unsigned CallSubflowModel::nPorts(QtNodes::PortType t) const { return t == QtNodes::PortType::In ? 1 : (t == QtNodes::PortType::Out ? 1 : 0); }
QtNodes::NodeDataType CallSubflowModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void CallSubflowModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex) { m_outData = std::make_shared<VariantData>(toVariant(n)); if (m_label) m_label->setText(QStringLiteral("函数体调用透传")); emit dataUpdated(0); }
std::shared_ptr<QtNodes::NodeData> CallSubflowModel::outData(QtNodes::PortIndex) { return m_outData; }
QWidget* CallSubflowModel::embeddedWidget() { if (!m_label) m_label = new QLabel(QStringLiteral("调用函数体：当前为透传实现")); return m_label; }

unsigned ConditionalBranchModel::nPorts(QtNodes::PortType t) const { return t == QtNodes::PortType::In ? 2 : (t == QtNodes::PortType::Out ? 2 : 0); }
QtNodes::NodeDataType ConditionalBranchModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void ConditionalBranchModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i) { if (i==0) m_value = toVariant(n); else m_condition = toVariant(n); evaluate(); }
std::shared_ptr<QtNodes::NodeData> ConditionalBranchModel::outData(QtNodes::PortIndex p) { return p==0?m_trueOut:m_falseOut; }
QWidget* ConditionalBranchModel::embeddedWidget(){ if(!m_label) m_label=new QLabel(QStringLiteral("条件分支")); return m_label; }
void ConditionalBranchModel::evaluate(){ const bool cond=variantTruthy(m_condition); m_trueOut = cond?std::make_shared<VariantData>(m_value):std::make_shared<VariantData>(QVariant()); m_falseOut = cond?std::make_shared<VariantData>(QVariant()):std::make_shared<VariantData>(m_value); if(m_label)m_label->setText(QStringLiteral("条件=%1").arg(cond)); emit dataUpdated(0); emit dataUpdated(1);} 

unsigned LoopNodeModel::nPorts(QtNodes::PortType t) const { return t == QtNodes::PortType::In ? 2 : (t == QtNodes::PortType::Out ? 2 : 0); }
QtNodes::NodeDataType LoopNodeModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void LoopNodeModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_value=toVariant(n); else if(auto v=std::dynamic_pointer_cast<VariantData>(n)) if(v->variant().canConvert<int>()) m_count=std::max(1,v->variant().toInt()); updateLoop(); }
std::shared_ptr<QtNodes::NodeData> LoopNodeModel::outData(QtNodes::PortIndex p){ return p==0?m_outArray:m_outLast; }
QWidget* LoopNodeModel::embeddedWidget(){ if(!m_label){ auto* w=new QWidget(); auto* l=new QHBoxLayout(w); l->setContentsMargins(0,0,0,0); m_spin=new QSpinBox(w); m_spin->setRange(1,999); m_spin->setValue(m_count); m_label=new QLabel(QStringLiteral("循环次数"),w); l->addWidget(m_label); l->addWidget(m_spin); connect(m_spin,QOverload<int>::of(&QSpinBox::valueChanged),[this](int v){m_count=v; updateLoop();}); return w;} return m_label->parentWidget(); }
void LoopNodeModel::updateLoop(){ QVariantList list; for(int i=0;i<m_count;++i) list.append(m_value); m_outArray=std::make_shared<VariantData>(list); m_outLast=std::make_shared<VariantData>(m_value); if(m_label)m_label->setText(QStringLiteral("循环次数: %1").arg(m_count)); emit dataUpdated(0); emit dataUpdated(1);} 
QJsonObject LoopNodeModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("count")] = m_count; return j; }
void LoopNodeModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_count = std::max(1, json.value(QStringLiteral("count")).toInt(m_count)); if(m_spin){ QSignalBlocker b(m_spin); m_spin->setValue(m_count);} updateLoop(); }

unsigned RotateTransformModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?3:(t==QtNodes::PortType::Out?1:0); }
QtNodes::NodeDataType RotateTransformModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In){ if(i==0) return ImageData().type(); return VariantData().typeIn(); } return ImageData().type(); }
void RotateTransformModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else if(auto v=std::dynamic_pointer_cast<VariantData>(n)){ if(v->variant().canConvert<double>()){ if(i==1) m_angle=v->variant().toDouble(); else m_scale=v->variant().toDouble(); } } process(); }
std::shared_ptr<QtNodes::NodeData> RotateTransformModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* RotateTransformModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* g=new QGridLayout(m_widget); g->addWidget(new QLabel(QStringLiteral("角度"),m_widget),0,0); m_angleSpin=new QDoubleSpinBox(m_widget); m_angleSpin->setRange(-360.0,360.0); m_angleSpin->setValue(m_angle); g->addWidget(m_angleSpin,0,1); g->addWidget(new QLabel(QStringLiteral("缩放"),m_widget),1,0); m_scaleSpin=new QDoubleSpinBox(m_widget); m_scaleSpin->setRange(0.01,10.0); m_scaleSpin->setValue(m_scale); g->addWidget(m_scaleSpin,1,1); connect(m_angleSpin,QOverload<double>::of(&QDoubleSpinBox::valueChanged),[this](double v){m_angle=v; process();}); connect(m_scaleSpin,QOverload<double>::of(&QDoubleSpinBox::valueChanged),[this](double v){m_scale=v; process();}); return m_widget; }
void RotateTransformModel::process(){ auto lock=m_inImage.lock(); if(!lock){ m_outImage.reset(); emit dataUpdated(0); return; } cv::Mat src=QImageToMat(lock->image()); if(src.empty()){ m_outImage.reset(); emit dataUpdated(0); return; } const cv::Point2f center(src.cols/2.0f, src.rows/2.0f); cv::Mat M=cv::getRotationMatrix2D(center,m_angle,m_scale); cv::Mat dst; cv::warpAffine(src,dst,M,src.size()); m_outImage=std::make_shared<ImageData>(MatToQImage(dst)); emit dataUpdated(0);} 
QJsonObject RotateTransformModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("angle")] = m_angle; j[QStringLiteral("scale")] = m_scale; return j; }
void RotateTransformModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_angle = json.value(QStringLiteral("angle")).toDouble(m_angle); m_scale = std::max(0.01, json.value(QStringLiteral("scale")).toDouble(m_scale)); if(m_angleSpin){ QSignalBlocker b(m_angleSpin); m_angleSpin->setValue(m_angle);} if(m_scaleSpin){ QSignalBlocker b(m_scaleSpin); m_scaleSpin->setValue(m_scale);} process(); }

unsigned PerspectiveTransformModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType PerspectiveTransformModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return i==0?ImageData().type():PointsData().type(); return ImageData().type(); }
void PerspectiveTransformModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else m_inPoints=std::dynamic_pointer_cast<PointsData>(n); process(); }
std::shared_ptr<QtNodes::NodeData> PerspectiveTransformModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* PerspectiveTransformModel::embeddedWidget(){ if(!m_label) m_label=new QLabel(QStringLiteral("输入4个点执行透视变换")); return m_label; }
void PerspectiveTransformModel::process(){ auto imageLock=m_inImage.lock(); if(!imageLock){ m_outImage.reset(); emit dataUpdated(0); return;} cv::Mat src=QImageToMat(imageLock->image()); if(src.empty()){ m_outImage.reset(); emit dataUpdated(0); return;} auto ptsLock=m_inPoints.lock(); if(!ptsLock || ptsLock->points().size()<4){ m_outImage=std::make_shared<ImageData>(imageLock->image()); emit dataUpdated(0); return;} auto pts=ptsLock->points(); std::vector<cv::Point2f> srcPts{{(float)pts[0].x(),(float)pts[0].y()},{(float)pts[1].x(),(float)pts[1].y()},{(float)pts[2].x(),(float)pts[2].y()},{(float)pts[3].x(),(float)pts[3].y()}}; std::vector<cv::Point2f> dstPts{{0,0},{(float)src.cols-1,0},{(float)src.cols-1,(float)src.rows-1},{0,(float)src.rows-1}}; cv::Mat M=cv::getPerspectiveTransform(srcPts,dstPts); cv::Mat dst; cv::warpPerspective(src,dst,M,src.size()); m_outImage=std::make_shared<ImageData>(MatToQImage(dst)); emit dataUpdated(0);} 

unsigned ModelLoadModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::Out?1:0; }
QtNodes::NodeDataType ModelLoadModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
std::shared_ptr<QtNodes::NodeData> ModelLoadModel::outData(QtNodes::PortIndex){ return m_outModel; }
QWidget* ModelLoadModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* l=new QHBoxLayout(m_widget); l->setContentsMargins(0,0,0,0); m_pathEdit=new QLineEdit(m_widget); m_pathEdit->setReadOnly(true); m_pathEdit->setText(m_modelPath); m_browseButton=new QPushButton(QStringLiteral("选择模型"),m_widget); l->addWidget(m_pathEdit,1); l->addWidget(m_browseButton); connect(m_browseButton,&QPushButton::clicked,this,&ModelLoadModel::browseModel); return m_widget; }
void ModelLoadModel::browseModel(){ const QString path=QFileDialog::getOpenFileName(nullptr,QStringLiteral("Open Model"),QDir::homePath(),QStringLiteral("Model Files (*.onnx *.xml *.bin *.pt);;All Files (*.*)")); if(path.isEmpty()) return; m_modelPath = path; if(m_pathEdit) m_pathEdit->setText(path); QVariantMap model; model.insert(QStringLiteral("path"),path); model.insert(QStringLiteral("loaded"),true); m_outModel=std::make_shared<VariantData>(model); emit dataUpdated(0);} 
QJsonObject ModelLoadModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("path")] = m_modelPath.isEmpty() && m_pathEdit ? m_pathEdit->text() : m_modelPath; return j; }
void ModelLoadModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_modelPath = json.value(QStringLiteral("path")).toString(m_modelPath).trimmed(); if(m_pathEdit) m_pathEdit->setText(m_modelPath); if(!m_modelPath.isEmpty()){ QVariantMap model; model.insert(QStringLiteral("path"),m_modelPath); model.insert(QStringLiteral("loaded"),true); m_outModel=std::make_shared<VariantData>(model); emit dataUpdated(0);} }

unsigned ImagePreprocessModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType ImagePreprocessModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return i==0?ImageData().type():VariantData().typeIn(); return VariantData().typeIn(); }
void ImagePreprocessModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else if(auto v=std::dynamic_pointer_cast<VariantData>(n)) if(v->metaType()==QMetaType::QSize) m_size=v->variant().toSize(); process(); }
std::shared_ptr<QtNodes::NodeData> ImagePreprocessModel::outData(QtNodes::PortIndex){ return m_outTensor; }
QWidget* ImagePreprocessModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* g=new QGridLayout(m_widget); g->addWidget(new QLabel(QStringLiteral("宽"),m_widget),0,0); m_wSpin=new QSpinBox(m_widget); m_wSpin->setRange(1,4096); m_wSpin->setValue(m_size.width()); g->addWidget(m_wSpin,0,1); g->addWidget(new QLabel(QStringLiteral("高"),m_widget),1,0); m_hSpin=new QSpinBox(m_widget); m_hSpin->setRange(1,4096); m_hSpin->setValue(m_size.height()); g->addWidget(m_hSpin,1,1); m_normalizeCheck=new QCheckBox(QStringLiteral("归一化(0-1)"),m_widget); m_normalizeCheck->setChecked(m_normalize); g->addWidget(m_normalizeCheck,2,0,1,2); connect(m_wSpin,QOverload<int>::of(&QSpinBox::valueChanged),[this](int v){m_size.setWidth(v); process();}); connect(m_hSpin,QOverload<int>::of(&QSpinBox::valueChanged),[this](int v){m_size.setHeight(v); process();}); connect(m_normalizeCheck,&QCheckBox::toggled,[this](bool checked){ m_normalize=checked; process();}); return m_widget; }
void ImagePreprocessModel::process(){ auto lock=m_inImage.lock(); if(!lock){ m_outTensor.reset(); emit dataUpdated(0); return;} cv::Mat src=QImageToMat(lock->image()); if(src.empty()){m_outTensor.reset(); emit dataUpdated(0); return;} cv::Mat resized; cv::resize(src,resized,cv::Size(m_size.width(),m_size.height())); resized.convertTo(resized,CV_32F); const bool normalize = m_normalizeCheck ? m_normalizeCheck->isChecked() : m_normalize; if(normalize) resized/=255.0f; QVariantMap tensor; tensor.insert(QStringLiteral("w"),m_size.width()); tensor.insert(QStringLiteral("h"),m_size.height()); tensor.insert(QStringLiteral("c"),resized.channels()); tensor.insert(QStringLiteral("size"),resized.total()*resized.channels()); tensor.insert(QStringLiteral("normalize"),normalize); m_outTensor=std::make_shared<VariantData>(tensor); emit dataUpdated(0);} 
QJsonObject ImagePreprocessModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("width")] = m_size.width(); j[QStringLiteral("height")] = m_size.height(); j[QStringLiteral("normalize")] = m_normalizeCheck ? m_normalizeCheck->isChecked() : m_normalize; return j; }
void ImagePreprocessModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_size.setWidth(std::clamp(json.value(QStringLiteral("width")).toInt(m_size.width()), 1, 4096)); m_size.setHeight(std::clamp(json.value(QStringLiteral("height")).toInt(m_size.height()), 1, 4096)); m_normalize = json.value(QStringLiteral("normalize")).toBool(m_normalize); if(m_wSpin){ QSignalBlocker b(m_wSpin); m_wSpin->setValue(m_size.width()); } if(m_hSpin){ QSignalBlocker b(m_hSpin); m_hSpin->setValue(m_size.height()); } if(m_normalizeCheck){ QSignalBlocker b(m_normalizeCheck); m_normalizeCheck->setChecked(m_normalize); } process(); }

unsigned InferenceExecuteModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType InferenceExecuteModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void InferenceExecuteModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_tensor=toVariant(n); else m_model=toVariant(n); QVariantMap out; out.insert(QStringLiteral("tensor"),m_tensor); out.insert(QStringLiteral("model"),m_model); out.insert(QStringLiteral("inference"),QStringLiteral("simulated")); m_outTensor=std::make_shared<VariantData>(out); if(m_label)m_label->setText(QStringLiteral("推理完成(模拟)")); emit dataUpdated(0);} 
std::shared_ptr<QtNodes::NodeData> InferenceExecuteModel::outData(QtNodes::PortIndex){ return m_outTensor; }
QWidget* InferenceExecuteModel::embeddedWidget(){ if(!m_label)m_label=new QLabel(QStringLiteral("等待张量和模型")); return m_label; }

unsigned PostprocessModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?2:0);} 
QtNodes::NodeDataType PostprocessModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return VariantData().typeIn(); return i==0?RectsData().type():VariantData().typeIn(); }
void PostprocessModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ m_tensor=toVariant(n); process(); }
std::shared_ptr<QtNodes::NodeData> PostprocessModel::outData(QtNodes::PortIndex p){ if(p==0) return m_outRects; return m_outLabels; }
QWidget* PostprocessModel::embeddedWidget(){ if(!m_label)m_label=new QLabel(QStringLiteral("后处理：输出框和标签(基础版)")); return m_label; }
void PostprocessModel::process(){ QList<QRect> rects; rects.append(QRect(20,20,80,80)); m_outRects=std::make_shared<RectsData>(rects); m_outLabels=std::make_shared<VariantData>(QStringLiteral("class0:0.50")); emit dataUpdated(0); emit dataUpdated(1);} 

unsigned SegmentationInferenceModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType SegmentationInferenceModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return i==0?ImageData().type():VariantData().typeIn(); return ImageData().type(); }
void SegmentationInferenceModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else m_model=toVariant(n); process(); }
std::shared_ptr<QtNodes::NodeData> SegmentationInferenceModel::outData(QtNodes::PortIndex){ return m_outMask; }
QWidget* SegmentationInferenceModel::embeddedWidget(){ if(!m_label)m_label=new QLabel(QStringLiteral("分割推理(基础阈值模拟)")); return m_label; }
void SegmentationInferenceModel::process(){ auto lock=m_inImage.lock(); if(!lock){m_outMask.reset(); emit dataUpdated(0); return;} cv::Mat src=QImageToMat(lock->image()); if(src.empty()){m_outMask.reset(); emit dataUpdated(0); return;} cv::Mat gray; if(src.channels()==1) gray=src; else cv::cvtColor(src,gray,cv::COLOR_BGR2GRAY); cv::Mat mask; cv::threshold(gray,mask,0,255,cv::THRESH_BINARY|cv::THRESH_OTSU); m_outMask=std::make_shared<ImageData>(MatToQImage(mask)); emit dataUpdated(0);} 

unsigned DrawRectArrayModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?4:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType DrawRectArrayModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const {
    if (t == QtNodes::PortType::In) {
        if (i == 0) return ImageData().type();
        if (i == 1) return ContoursData().type();
        if (i == 2) return RectsData().type();
        return VariantData(QColor()).typeIn();
    }
    return ImageData().type();
}
void DrawRectArrayModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){
    if (i == 0) {
        m_inImage = std::dynamic_pointer_cast<ImageData>(n);
    } else if (i == 1) {
        m_inContours = std::dynamic_pointer_cast<ContoursData>(n);
    } else if (i == 2) {
        m_inRects = std::dynamic_pointer_cast<RectsData>(n);
    } else if (i == 3) {
        m_inColor = std::dynamic_pointer_cast<VariantData>(n);
    }
    draw();
}
std::shared_ptr<QtNodes::NodeData> DrawRectArrayModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* DrawRectArrayModel::embeddedWidget(){
    if (m_widget) return m_widget;
    m_widget = new QWidget();
    auto* g = new QGridLayout(m_widget);
    g->setContentsMargins(0, 0, 0, 0);

    g->addWidget(new QLabel(QStringLiteral("线宽"), m_widget), 0, 0);
    m_thickness = new QSpinBox(m_widget);
    m_thickness->setRange(1, 20);
    m_thickness->setValue(m_thicknessValue);
    g->addWidget(m_thickness, 0, 1);

    g->addWidget(new QLabel(QStringLiteral("R"), m_widget), 1, 0);
    m_rSpin = new QSpinBox(m_widget);
    m_rSpin->setRange(0, 255);
    m_rSpin->setValue(m_color.red());
    g->addWidget(m_rSpin, 1, 1);

    g->addWidget(new QLabel(QStringLiteral("G"), m_widget), 2, 0);
    m_gSpin = new QSpinBox(m_widget);
    m_gSpin->setRange(0, 255);
    m_gSpin->setValue(m_color.green());
    g->addWidget(m_gSpin, 2, 1);

    g->addWidget(new QLabel(QStringLiteral("B"), m_widget), 3, 0);
    m_bSpin = new QSpinBox(m_widget);
    m_bSpin->setRange(0, 255);
    m_bSpin->setValue(m_color.blue());
    g->addWidget(m_bSpin, 3, 1);

    connect(m_thickness, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_thicknessValue = v; draw();});
    connect(m_rSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setRed(v); draw();});
    connect(m_gSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setGreen(v); draw();});
    connect(m_bSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setBlue(v); draw();});
    return m_widget;
}
void DrawRectArrayModel::draw(){
    auto imgLock = m_inImage.lock();
    if (!imgLock) {
        m_outImage.reset();
        emit dataUpdated(0);
        return;
    }
    cv::Mat mat = QImageToMat(imgLock->image());
    if (mat.empty()) {
        m_outImage.reset();
        emit dataUpdated(0);
        return;
    }
    if (mat.channels() == 1) {
        cv::cvtColor(mat, mat, cv::COLOR_GRAY2BGR);
    } else if (mat.channels() == 4) {
        cv::cvtColor(mat, mat, cv::COLOR_BGRA2BGR);
    }

    QColor drawColor = m_color;
    if (auto colorNode = m_inColor.lock()) {
        drawColor = variantToColor(colorNode->variant(), m_color);
        if (m_rSpin && m_gSpin && m_bSpin) {
            QSignalBlocker br(m_rSpin);
            QSignalBlocker bg(m_gSpin);
            QSignalBlocker bb(m_bSpin);
            m_rSpin->setValue(drawColor.red());
            m_gSpin->setValue(drawColor.green());
            m_bSpin->setValue(drawColor.blue());
            m_rSpin->setEnabled(false);
            m_gSpin->setEnabled(false);
            m_bSpin->setEnabled(false);
        }
    } else if (m_rSpin && m_gSpin && m_bSpin) {
        m_rSpin->setEnabled(true);
        m_gSpin->setEnabled(true);
        m_bSpin->setEnabled(true);
    }

    const int th = m_thickness ? m_thickness->value() : m_thicknessValue;
    const cv::Scalar cvColor(drawColor.blue(), drawColor.green(), drawColor.red());
    if (auto r = m_inRects.lock()) {
        for (const QRect& qr : r->rects()) {
            cv::rectangle(mat, cv::Rect(qr.x(), qr.y(), qr.width(), qr.height()), cvColor, th, cv::LINE_AA);
        }
    }
    if (auto c = m_inContours.lock()) {
        for (const QPolygon& poly : c->contours()) {
            std::vector<cv::Point> pts;
            pts.reserve(poly.size());
            for (const QPoint& p : poly) {
                pts.emplace_back(p.x(), p.y());
            }
            if (pts.size() >= 2) {
                cv::polylines(mat, pts, true, cvColor, th, cv::LINE_AA);
            }
        }
    }
    m_outImage = std::make_shared<ImageData>(MatToQImage(mat));
    emit dataUpdated(0);
} 
QJsonObject DrawRectArrayModel::save() const {
    QJsonObject j = NodeDelegateModel::save();
    j[QStringLiteral("thickness")] = m_thickness ? m_thickness->value() : m_thicknessValue;
    j[QStringLiteral("r")] = m_rSpin ? m_rSpin->value() : m_color.red();
    j[QStringLiteral("g")] = m_gSpin ? m_gSpin->value() : m_color.green();
    j[QStringLiteral("b")] = m_bSpin ? m_bSpin->value() : m_color.blue();
    return j;
}
void DrawRectArrayModel::load(const QJsonObject& json){
    NodeDelegateModel::load(json);
    m_thicknessValue = std::clamp(json.value(QStringLiteral("thickness")).toInt(m_thicknessValue), 1, 20);
    m_color.setRed(std::clamp(json.value(QStringLiteral("r")).toInt(m_color.red()), 0, 255));
    m_color.setGreen(std::clamp(json.value(QStringLiteral("g")).toInt(m_color.green()), 0, 255));
    m_color.setBlue(std::clamp(json.value(QStringLiteral("b")).toInt(m_color.blue()), 0, 255));
    if (m_thickness) {
        QSignalBlocker bt(m_thickness);
        m_thickness->setValue(m_thicknessValue);
    }
    if (m_rSpin && m_gSpin && m_bSpin) {
        QSignalBlocker br(m_rSpin);
        QSignalBlocker bg(m_gSpin);
        QSignalBlocker bb(m_bSpin);
        m_rSpin->setValue(m_color.red());
        m_gSpin->setValue(m_color.green());
        m_bSpin->setValue(m_color.blue());
    }
    draw();
}

unsigned CircleHoughModel::nPorts(QtNodes::PortType t) const
{
    return t == QtNodes::PortType::In ? 7 : (t == QtNodes::PortType::Out ? 2 : 0);
}

QtNodes::NodeDataType CircleHoughModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const
{
    if (t == QtNodes::PortType::In) {
        if (i == 0) return ImageData().type();
        if (i <= 4) return VariantData(0.0).typeIn();
        return VariantData(0).typeIn();
    }
    return i == 0 ? RectsData().type() : ImageData().type();
}

void CircleHoughModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i)
{
    embeddedWidget();
    if (i == 0) {
        m_inImage = std::dynamic_pointer_cast<ImageData>(n);
    } else {
        const auto v = std::dynamic_pointer_cast<VariantData>(n);
        if (i == 1) {
            if (v && variantToDouble(v->variant(), m_dp)) {
                QSignalBlocker b(m_dpSpin);
                m_dpSpin->setValue(m_dp);
                m_dpSpin->setEnabled(false);
            } else {
                m_dpSpin->setEnabled(true);
            }
        } else if (i == 2) {
            if (v && variantToDouble(v->variant(), m_minDist)) {
                QSignalBlocker b(m_minDistSpin);
                m_minDistSpin->setValue(m_minDist);
                m_minDistSpin->setEnabled(false);
            } else {
                m_minDistSpin->setEnabled(true);
            }
        } else if (i == 3) {
            if (v && variantToDouble(v->variant(), m_param1)) {
                QSignalBlocker b(m_param1Spin);
                m_param1Spin->setValue(m_param1);
                m_param1Spin->setEnabled(false);
            } else {
                m_param1Spin->setEnabled(true);
            }
        } else if (i == 4) {
            if (v && variantToDouble(v->variant(), m_param2)) {
                QSignalBlocker b(m_param2Spin);
                m_param2Spin->setValue(m_param2);
                m_param2Spin->setEnabled(false);
            } else {
                m_param2Spin->setEnabled(true);
            }
        } else if (i == 5) {
            if (v && variantToInt(v->variant(), m_minRadius)) {
                QSignalBlocker b(m_minRadiusSpin);
                m_minRadiusSpin->setValue(m_minRadius);
                m_minRadiusSpin->setEnabled(false);
            } else {
                m_minRadiusSpin->setEnabled(true);
            }
        } else if (i == 6) {
            if (v && variantToInt(v->variant(), m_maxRadius)) {
                QSignalBlocker b(m_maxRadiusSpin);
                m_maxRadiusSpin->setValue(m_maxRadius);
                m_maxRadiusSpin->setEnabled(false);
            } else {
                m_maxRadiusSpin->setEnabled(true);
            }
        }
    }

    process();
}

std::shared_ptr<QtNodes::NodeData> CircleHoughModel::outData(QtNodes::PortIndex p)
{
    if (p == 0) {
        return m_outRects;
    }
    return m_outAnnotated;
}

QWidget* CircleHoughModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* g = new QGridLayout(m_widget);
    g->setContentsMargins(2, 2, 2, 2);

    int row = 0;
    g->addWidget(new QLabel(QStringLiteral("dp"), m_widget), row, 0);
    m_dpSpin = new QDoubleSpinBox(m_widget);
    m_dpSpin->setRange(0.1, 8.0);
    m_dpSpin->setSingleStep(0.1);
    m_dpSpin->setValue(m_dp);
    g->addWidget(m_dpSpin, row++, 1);

    g->addWidget(new QLabel(QStringLiteral("最小圆距"), m_widget), row, 0);
    m_minDistSpin = new QDoubleSpinBox(m_widget);
    m_minDistSpin->setRange(1.0, 5000.0);
    m_minDistSpin->setSingleStep(1.0);
    m_minDistSpin->setValue(m_minDist);
    g->addWidget(m_minDistSpin, row++, 1);

    g->addWidget(new QLabel(QStringLiteral("param1"), m_widget), row, 0);
    m_param1Spin = new QDoubleSpinBox(m_widget);
    m_param1Spin->setRange(1.0, 500.0);
    m_param1Spin->setSingleStep(1.0);
    m_param1Spin->setValue(m_param1);
    g->addWidget(m_param1Spin, row++, 1);

    g->addWidget(new QLabel(QStringLiteral("param2"), m_widget), row, 0);
    m_param2Spin = new QDoubleSpinBox(m_widget);
    m_param2Spin->setRange(1.0, 500.0);
    m_param2Spin->setSingleStep(1.0);
    m_param2Spin->setValue(m_param2);
    g->addWidget(m_param2Spin, row++, 1);

    g->addWidget(new QLabel(QStringLiteral("最小半径"), m_widget), row, 0);
    m_minRadiusSpin = new QSpinBox(m_widget);
    m_minRadiusSpin->setRange(0, 5000);
    m_minRadiusSpin->setValue(m_minRadius);
    g->addWidget(m_minRadiusSpin, row++, 1);

    g->addWidget(new QLabel(QStringLiteral("最大半径"), m_widget), row, 0);
    m_maxRadiusSpin = new QSpinBox(m_widget);
    m_maxRadiusSpin->setRange(0, 5000);
    m_maxRadiusSpin->setValue(m_maxRadius);
    g->addWidget(m_maxRadiusSpin, row++, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待图像输入"), m_widget);
    m_statusLabel->setWordWrap(true);
    g->addWidget(m_statusLabel, row, 0, 1, 2);

    connect(m_dpSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v){ m_dp = v; process(); });
    connect(m_minDistSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v){ m_minDist = v; process(); });
    connect(m_param1Spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v){ m_param1 = v; process(); });
    connect(m_param2Spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v){ m_param2 = v; process(); });
    connect(m_minRadiusSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_minRadius = v; process(); });
    connect(m_maxRadiusSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_maxRadius = v; process(); });

    return m_widget;
}

void CircleHoughModel::process()
{
    const auto imageNode = m_inImage.lock();
    if (!imageNode) {
        m_outRects.reset();
        m_outAnnotated.reset();
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("等待图像输入"));
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }

    cv::Mat src = QImageToMat(imageNode->image());
    if (src.empty()) {
        m_outRects.reset();
        m_outAnnotated.reset();
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("输入图像为空"));
        emit dataUpdated(0);
        emit dataUpdated(1);
        return;
    }

    cv::Mat bgr;
    if (src.channels() == 1) {
        cv::cvtColor(src, bgr, cv::COLOR_GRAY2BGR);
    } else if (src.channels() == 4) {
        cv::cvtColor(src, bgr, cv::COLOR_BGRA2BGR);
    } else {
        bgr = src.clone();
    }

    cv::Mat gray;
    cv::cvtColor(bgr, gray, cv::COLOR_BGR2GRAY);
    cv::medianBlur(gray, gray, 5);

    std::vector<cv::Vec3f> circles;
    try {
        int maxRadius = m_maxRadius;
        int minRadius = std::max(0, m_minRadius);
        if (maxRadius > 0 && maxRadius < minRadius) {
            std::swap(maxRadius, minRadius);
        }
        cv::HoughCircles(gray,
                         circles,
                         cv::HOUGH_GRADIENT,
                         std::max(0.1, m_dp),
                         std::max(1.0, m_minDist),
                         std::max(1.0, m_param1),
                         std::max(1.0, m_param2),
                         minRadius,
                         std::max(0, maxRadius));
    } catch (const cv::Exception&) {
        circles.clear();
    }

    QList<QRect> rects;
    rects.reserve(static_cast<qsizetype>(circles.size()));
    for (const auto& c : circles) {
        const int x = static_cast<int>(std::lround(c[0]));
        const int y = static_cast<int>(std::lround(c[1]));
        const int r = static_cast<int>(std::lround(c[2]));
        if (r <= 0) {
            continue;
        }
        rects.append(QRect(x - r, y - r, r * 2, r * 2));
        cv::circle(bgr, cv::Point(x, y), r, cv::Scalar(0, 220, 120), 2, cv::LINE_AA);
        cv::circle(bgr, cv::Point(x, y), 2, cv::Scalar(0, 120, 255), -1, cv::LINE_AA);
    }

    m_outRects = std::make_shared<RectsData>(rects);
    m_outAnnotated = std::make_shared<ImageData>(MatToQImage(bgr));
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("检测到 %1 个圆").arg(rects.size()));
    }
    emit dataUpdated(0);
    emit dataUpdated(1);
}

QJsonObject CircleHoughModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("dp")] = m_dp;
    json[QStringLiteral("minDist")] = m_minDist;
    json[QStringLiteral("param1")] = m_param1;
    json[QStringLiteral("param2")] = m_param2;
    json[QStringLiteral("minRadius")] = m_minRadius;
    json[QStringLiteral("maxRadius")] = m_maxRadius;
    return json;
}

void CircleHoughModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);
    m_dp = std::clamp(json.value(QStringLiteral("dp")).toDouble(m_dp), 0.1, 8.0);
    m_minDist = std::clamp(json.value(QStringLiteral("minDist")).toDouble(m_minDist), 1.0, 5000.0);
    m_param1 = std::clamp(json.value(QStringLiteral("param1")).toDouble(m_param1), 1.0, 500.0);
    m_param2 = std::clamp(json.value(QStringLiteral("param2")).toDouble(m_param2), 1.0, 500.0);
    m_minRadius = std::clamp(json.value(QStringLiteral("minRadius")).toInt(m_minRadius), 0, 5000);
    m_maxRadius = std::clamp(json.value(QStringLiteral("maxRadius")).toInt(m_maxRadius), 0, 5000);
    if (m_dpSpin) {
        QSignalBlocker b1(m_dpSpin);
        QSignalBlocker b2(m_minDistSpin);
        QSignalBlocker b3(m_param1Spin);
        QSignalBlocker b4(m_param2Spin);
        QSignalBlocker b5(m_minRadiusSpin);
        QSignalBlocker b6(m_maxRadiusSpin);
        m_dpSpin->setValue(m_dp);
        m_minDistSpin->setValue(m_minDist);
        m_param1Spin->setValue(m_param1);
        m_param2Spin->setValue(m_param2);
        m_minRadiusSpin->setValue(m_minRadius);
        m_maxRadiusSpin->setValue(m_maxRadius);
    }
    process();
}

unsigned DrawTextModel::nPorts(QtNodes::PortType t) const
{
    return t == QtNodes::PortType::In ? 6 : (t == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType DrawTextModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const
{
    if (t == QtNodes::PortType::In) {
        if (i == 0) return ImageData().type();
        if (i == 2) return PointData().type();
        if (i == 3) return VariantData(QColor()).typeIn();
        if (i == 4) return VariantData(0.0).typeIn();
        if (i == 5) return VariantData(0).typeIn();
        return VariantData().typeIn();
    }
    return ImageData().type();
}

void DrawTextModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i)
{
    embeddedWidget();
    if (i == 0) {
        m_inImage = std::dynamic_pointer_cast<ImageData>(n);
    } else if (i == 1) {
        m_inText = std::dynamic_pointer_cast<VariantData>(n);
    } else if (i == 2) {
        m_inPoint = std::dynamic_pointer_cast<PointData>(n);
    } else if (i == 3) {
        m_inColor = std::dynamic_pointer_cast<VariantData>(n);
    } else if (i == 4) {
        m_inScale = std::dynamic_pointer_cast<VariantData>(n);
    } else if (i == 5) {
        m_inThickness = std::dynamic_pointer_cast<VariantData>(n);
    }

    if (auto text = m_inText.lock()) {
        m_text = text->toString();
        QSignalBlocker b(m_textEdit);
        m_textEdit->setText(m_text);
        m_textEdit->setEnabled(false);
    } else {
        m_textEdit->setEnabled(true);
    }

    if (auto point = m_inPoint.lock()) {
        m_point = point->point();
        QSignalBlocker bx(m_xSpin);
        QSignalBlocker by(m_ySpin);
        m_xSpin->setValue(m_point.x());
        m_ySpin->setValue(m_point.y());
        m_xSpin->setEnabled(false);
        m_ySpin->setEnabled(false);
    } else {
        m_xSpin->setEnabled(true);
        m_ySpin->setEnabled(true);
    }

    if (auto color = m_inColor.lock()) {
        m_color = variantToColor(color->variant(), m_color);
        QSignalBlocker br(m_rSpin);
        QSignalBlocker bg(m_gSpin);
        QSignalBlocker bb(m_bSpin);
        m_rSpin->setValue(m_color.red());
        m_gSpin->setValue(m_color.green());
        m_bSpin->setValue(m_color.blue());
        m_rSpin->setEnabled(false);
        m_gSpin->setEnabled(false);
        m_bSpin->setEnabled(false);
    } else {
        m_rSpin->setEnabled(true);
        m_gSpin->setEnabled(true);
        m_bSpin->setEnabled(true);
    }

    if (auto scale = m_inScale.lock()) {
        double value = m_scale;
        if (variantToDouble(scale->variant(), value)) {
            m_scale = std::clamp(value, 0.1, 10.0);
            QSignalBlocker b(m_scaleSpin);
            m_scaleSpin->setValue(m_scale);
            m_scaleSpin->setEnabled(false);
        } else {
            m_scaleSpin->setEnabled(true);
        }
    } else {
        m_scaleSpin->setEnabled(true);
    }

    if (auto thickness = m_inThickness.lock()) {
        int value = m_thickness;
        if (variantToInt(thickness->variant(), value)) {
            m_thickness = std::clamp(value, 1, 20);
            QSignalBlocker b(m_thicknessSpin);
            m_thicknessSpin->setValue(m_thickness);
            m_thicknessSpin->setEnabled(false);
        } else {
            m_thicknessSpin->setEnabled(true);
        }
    } else {
        m_thicknessSpin->setEnabled(true);
    }

    process();
}

std::shared_ptr<QtNodes::NodeData> DrawTextModel::outData(QtNodes::PortIndex)
{
    return m_outImage;
}

QWidget* DrawTextModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* g = new QGridLayout(m_widget);
    g->setContentsMargins(2, 2, 2, 2);

    g->addWidget(new QLabel(QStringLiteral("文本"), m_widget), 0, 0);
    m_textEdit = new QLineEdit(m_text, m_widget);
    g->addWidget(m_textEdit, 0, 1, 1, 3);

    g->addWidget(new QLabel(QStringLiteral("X"), m_widget), 1, 0);
    m_xSpin = new QSpinBox(m_widget);
    m_xSpin->setRange(-99999, 99999);
    m_xSpin->setValue(m_point.x());
    g->addWidget(m_xSpin, 1, 1);

    g->addWidget(new QLabel(QStringLiteral("Y"), m_widget), 1, 2);
    m_ySpin = new QSpinBox(m_widget);
    m_ySpin->setRange(-99999, 99999);
    m_ySpin->setValue(m_point.y());
    g->addWidget(m_ySpin, 1, 3);

    g->addWidget(new QLabel(QStringLiteral("R"), m_widget), 2, 0);
    m_rSpin = new QSpinBox(m_widget);
    m_rSpin->setRange(0, 255);
    m_rSpin->setValue(m_color.red());
    g->addWidget(m_rSpin, 2, 1);

    g->addWidget(new QLabel(QStringLiteral("G"), m_widget), 2, 2);
    m_gSpin = new QSpinBox(m_widget);
    m_gSpin->setRange(0, 255);
    m_gSpin->setValue(m_color.green());
    g->addWidget(m_gSpin, 2, 3);

    g->addWidget(new QLabel(QStringLiteral("B"), m_widget), 3, 0);
    m_bSpin = new QSpinBox(m_widget);
    m_bSpin->setRange(0, 255);
    m_bSpin->setValue(m_color.blue());
    g->addWidget(m_bSpin, 3, 1);

    g->addWidget(new QLabel(QStringLiteral("字号"), m_widget), 3, 2);
    m_scaleSpin = new QDoubleSpinBox(m_widget);
    m_scaleSpin->setRange(0.1, 10.0);
    m_scaleSpin->setSingleStep(0.1);
    m_scaleSpin->setValue(m_scale);
    g->addWidget(m_scaleSpin, 3, 3);

    g->addWidget(new QLabel(QStringLiteral("线宽"), m_widget), 4, 0);
    m_thicknessSpin = new QSpinBox(m_widget);
    m_thicknessSpin->setRange(1, 20);
    m_thicknessSpin->setValue(m_thickness);
    g->addWidget(m_thicknessSpin, 4, 1);

    connect(m_textEdit, &QLineEdit::textChanged, [this](const QString& text){ m_text = text; process(); });
    connect(m_xSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_point.setX(v); process(); });
    connect(m_ySpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_point.setY(v); process(); });
    connect(m_rSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setRed(v); process(); });
    connect(m_gSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setGreen(v); process(); });
    connect(m_bSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setBlue(v); process(); });
    connect(m_scaleSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), [this](double v){ m_scale = v; process(); });
    connect(m_thicknessSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_thickness = v; process(); });

    return m_widget;
}

void DrawTextModel::process()
{
    const auto imageNode = m_inImage.lock();
    if (!imageNode) {
        m_outImage.reset();
        emit dataUpdated(0);
        return;
    }

    QImage out = imageNode->image();
    if (out.isNull()) {
        m_outImage.reset();
        emit dataUpdated(0);
        return;
    }

    QPainter painter(&out);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    QPen pen(m_color);
    pen.setWidth(std::max(1, m_thickness));
    painter.setPen(pen);
    QFont font = painter.font();
    font.setPointSizeF(std::max(1.0, 12.0 * m_scale));
    painter.setFont(font);
    painter.drawText(m_point, m_text);
    painter.end();

    m_outImage = std::make_shared<ImageData>(out);
    emit dataUpdated(0);
}

QJsonObject DrawTextModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("text")] = m_textEdit ? m_textEdit->text() : m_text;
    json[QStringLiteral("x")] = m_xSpin ? m_xSpin->value() : m_point.x();
    json[QStringLiteral("y")] = m_ySpin ? m_ySpin->value() : m_point.y();
    json[QStringLiteral("r")] = m_rSpin ? m_rSpin->value() : m_color.red();
    json[QStringLiteral("g")] = m_gSpin ? m_gSpin->value() : m_color.green();
    json[QStringLiteral("b")] = m_bSpin ? m_bSpin->value() : m_color.blue();
    json[QStringLiteral("scale")] = m_scaleSpin ? m_scaleSpin->value() : m_scale;
    json[QStringLiteral("thickness")] = m_thicknessSpin ? m_thicknessSpin->value() : m_thickness;
    return json;
}

void DrawTextModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);
    m_text = json.value(QStringLiteral("text")).toString(m_text);
    m_point.setX(json.value(QStringLiteral("x")).toInt(m_point.x()));
    m_point.setY(json.value(QStringLiteral("y")).toInt(m_point.y()));
    m_color.setRed(std::clamp(json.value(QStringLiteral("r")).toInt(m_color.red()), 0, 255));
    m_color.setGreen(std::clamp(json.value(QStringLiteral("g")).toInt(m_color.green()), 0, 255));
    m_color.setBlue(std::clamp(json.value(QStringLiteral("b")).toInt(m_color.blue()), 0, 255));
    m_scale = std::clamp(json.value(QStringLiteral("scale")).toDouble(m_scale), 0.1, 10.0);
    m_thickness = std::clamp(json.value(QStringLiteral("thickness")).toInt(m_thickness), 1, 20);

    if (m_textEdit) {
        QSignalBlocker bt(m_textEdit);
        QSignalBlocker bx(m_xSpin);
        QSignalBlocker by(m_ySpin);
        QSignalBlocker br(m_rSpin);
        QSignalBlocker bg(m_gSpin);
        QSignalBlocker bb(m_bSpin);
        QSignalBlocker bs(m_scaleSpin);
        QSignalBlocker bk(m_thicknessSpin);
        m_textEdit->setText(m_text);
        m_xSpin->setValue(m_point.x());
        m_ySpin->setValue(m_point.y());
        m_rSpin->setValue(m_color.red());
        m_gSpin->setValue(m_color.green());
        m_bSpin->setValue(m_color.blue());
        m_scaleSpin->setValue(m_scale);
        m_thicknessSpin->setValue(m_thickness);
    }
    process();
}

unsigned DrawPointsModel::nPorts(QtNodes::PortType t) const
{
    return t == QtNodes::PortType::In ? 5 : (t == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType DrawPointsModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const
{
    if (t == QtNodes::PortType::In) {
        if (i == 0) return ImageData().type();
        if (i == 1) return PointsData().type();
        if (i == 2) return VariantData(QColor()).typeIn();
        return VariantData(0).typeIn();
    }
    return ImageData().type();
}

void DrawPointsModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i)
{
    embeddedWidget();
    if (i == 0) {
        m_inImage = std::dynamic_pointer_cast<ImageData>(n);
    } else if (i == 1) {
        m_inPoints = std::dynamic_pointer_cast<PointsData>(n);
    } else if (i == 2) {
        m_inColor = std::dynamic_pointer_cast<VariantData>(n);
    } else if (i == 3) {
        m_inRadius = std::dynamic_pointer_cast<VariantData>(n);
    } else if (i == 4) {
        m_inThickness = std::dynamic_pointer_cast<VariantData>(n);
    }

    if (auto color = m_inColor.lock()) {
        m_color = variantToColor(color->variant(), m_color);
        QSignalBlocker br(m_rSpin);
        QSignalBlocker bg(m_gSpin);
        QSignalBlocker bb(m_bSpin);
        m_rSpin->setValue(m_color.red());
        m_gSpin->setValue(m_color.green());
        m_bSpin->setValue(m_color.blue());
        m_rSpin->setEnabled(false);
        m_gSpin->setEnabled(false);
        m_bSpin->setEnabled(false);
    } else {
        m_rSpin->setEnabled(true);
        m_gSpin->setEnabled(true);
        m_bSpin->setEnabled(true);
    }

    if (auto radius = m_inRadius.lock()) {
        int value = m_radius;
        if (variantToInt(radius->variant(), value)) {
            m_radius = std::clamp(value, 1, 100);
            QSignalBlocker b(m_radiusSpin);
            m_radiusSpin->setValue(m_radius);
            m_radiusSpin->setEnabled(false);
        } else {
            m_radiusSpin->setEnabled(true);
        }
    } else {
        m_radiusSpin->setEnabled(true);
    }

    if (auto thickness = m_inThickness.lock()) {
        int value = m_thickness;
        if (variantToInt(thickness->variant(), value)) {
            m_thickness = std::clamp(value, -1, 20);
            QSignalBlocker b(m_thicknessSpin);
            m_thicknessSpin->setValue(m_thickness);
            m_thicknessSpin->setEnabled(false);
        } else {
            m_thicknessSpin->setEnabled(true);
        }
    } else {
        m_thicknessSpin->setEnabled(true);
    }

    process();
}

std::shared_ptr<QtNodes::NodeData> DrawPointsModel::outData(QtNodes::PortIndex)
{
    return m_outImage;
}

QWidget* DrawPointsModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* g = new QGridLayout(m_widget);
    g->setContentsMargins(2, 2, 2, 2);

    g->addWidget(new QLabel(QStringLiteral("R"), m_widget), 0, 0);
    m_rSpin = new QSpinBox(m_widget);
    m_rSpin->setRange(0, 255);
    m_rSpin->setValue(m_color.red());
    g->addWidget(m_rSpin, 0, 1);

    g->addWidget(new QLabel(QStringLiteral("G"), m_widget), 0, 2);
    m_gSpin = new QSpinBox(m_widget);
    m_gSpin->setRange(0, 255);
    m_gSpin->setValue(m_color.green());
    g->addWidget(m_gSpin, 0, 3);

    g->addWidget(new QLabel(QStringLiteral("B"), m_widget), 1, 0);
    m_bSpin = new QSpinBox(m_widget);
    m_bSpin->setRange(0, 255);
    m_bSpin->setValue(m_color.blue());
    g->addWidget(m_bSpin, 1, 1);

    g->addWidget(new QLabel(QStringLiteral("半径"), m_widget), 1, 2);
    m_radiusSpin = new QSpinBox(m_widget);
    m_radiusSpin->setRange(1, 100);
    m_radiusSpin->setValue(m_radius);
    g->addWidget(m_radiusSpin, 1, 3);

    g->addWidget(new QLabel(QStringLiteral("线宽"), m_widget), 2, 0);
    m_thicknessSpin = new QSpinBox(m_widget);
    m_thicknessSpin->setRange(-1, 20);
    m_thicknessSpin->setValue(m_thickness);
    m_thicknessSpin->setToolTip(QStringLiteral("-1 表示填充圆点"));
    g->addWidget(m_thicknessSpin, 2, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待图像和点集"), m_widget);
    g->addWidget(m_statusLabel, 3, 0, 1, 4);

    connect(m_rSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setRed(v); process(); });
    connect(m_gSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setGreen(v); process(); });
    connect(m_bSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_color.setBlue(v); process(); });
    connect(m_radiusSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_radius = v; process(); });
    connect(m_thicknessSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_thickness = v; process(); });

    return m_widget;
}

void DrawPointsModel::process()
{
    const auto imageNode = m_inImage.lock();
    if (!imageNode) {
        m_outImage.reset();
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("等待图像输入"));
        emit dataUpdated(0);
        return;
    }

    QImage out = imageNode->image();
    if (out.isNull()) {
        m_outImage.reset();
        if (m_statusLabel) m_statusLabel->setText(QStringLiteral("输入图像为空"));
        emit dataUpdated(0);
        return;
    }

    QList<QPoint> points;
    if (auto p = m_inPoints.lock()) {
        points = p->points();
    }

    QPainter painter(&out);
    painter.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(m_color);
    pen.setWidth(std::max(1, std::abs(m_thickness)));
    painter.setPen(pen);
    if (m_thickness < 0) {
        painter.setBrush(QBrush(m_color));
    } else {
        painter.setBrush(Qt::NoBrush);
    }
    for (const QPoint& point : points) {
        painter.drawEllipse(point, m_radius, m_radius);
    }
    painter.end();

    m_outImage = std::make_shared<ImageData>(out);
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("已绘制 %1 个点").arg(points.size()));
    }
    emit dataUpdated(0);
}

QJsonObject DrawPointsModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("r")] = m_rSpin ? m_rSpin->value() : m_color.red();
    json[QStringLiteral("g")] = m_gSpin ? m_gSpin->value() : m_color.green();
    json[QStringLiteral("b")] = m_bSpin ? m_bSpin->value() : m_color.blue();
    json[QStringLiteral("radius")] = m_radiusSpin ? m_radiusSpin->value() : m_radius;
    json[QStringLiteral("thickness")] = m_thicknessSpin ? m_thicknessSpin->value() : m_thickness;
    return json;
}

void DrawPointsModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);
    m_color.setRed(std::clamp(json.value(QStringLiteral("r")).toInt(m_color.red()), 0, 255));
    m_color.setGreen(std::clamp(json.value(QStringLiteral("g")).toInt(m_color.green()), 0, 255));
    m_color.setBlue(std::clamp(json.value(QStringLiteral("b")).toInt(m_color.blue()), 0, 255));
    m_radius = std::clamp(json.value(QStringLiteral("radius")).toInt(m_radius), 1, 100);
    m_thickness = std::clamp(json.value(QStringLiteral("thickness")).toInt(m_thickness), -1, 20);
    if (m_rSpin) {
        QSignalBlocker br(m_rSpin);
        QSignalBlocker bg(m_gSpin);
        QSignalBlocker bb(m_bSpin);
        QSignalBlocker brad(m_radiusSpin);
        QSignalBlocker bt(m_thicknessSpin);
        m_rSpin->setValue(m_color.red());
        m_gSpin->setValue(m_color.green());
        m_bSpin->setValue(m_color.blue());
        m_radiusSpin->setValue(m_radius);
        m_thicknessSpin->setValue(m_thickness);
    }
    process();
}

unsigned RectsToPointsBridgeModel::nPorts(QtNodes::PortType t) const
{
    return t == QtNodes::PortType::In ? 1 : (t == QtNodes::PortType::Out ? 2 : 0);
}

QtNodes::NodeDataType RectsToPointsBridgeModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const
{
    if (t == QtNodes::PortType::In) {
        return RectsData().type();
    }
    return i == 0 ? PointsData().type() : VariantData(0).typeIn();
}

void RectsToPointsBridgeModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex)
{
    m_inRects = std::dynamic_pointer_cast<RectsData>(n);
    process();
}

std::shared_ptr<QtNodes::NodeData> RectsToPointsBridgeModel::outData(QtNodes::PortIndex p)
{
    if (p == 0) {
        return m_outPoints;
    }
    return m_outCount;
}

QWidget* RectsToPointsBridgeModel::embeddedWidget()
{
    if (m_modeCombo) {
        return m_modeCombo->parentWidget();
    }
    auto* w = new QWidget();
    auto* v = new QVBoxLayout(w);
    v->setContentsMargins(2, 2, 2, 2);
    m_modeCombo = new QComboBox(w);
    m_modeCombo->addItems({QStringLiteral("中心点"), QStringLiteral("四角点")});
    m_modeCombo->setCurrentIndex(std::clamp(m_mode, 0, 1));
    v->addWidget(m_modeCombo);
    m_statusLabel = new QLabel(QStringLiteral("等待矩形输入"), w);
    m_statusLabel->setWordWrap(true);
    v->addWidget(m_statusLabel);
    connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), [this](int idx){
        m_mode = idx;
        process();
    });
    return w;
}

void RectsToPointsBridgeModel::process()
{
    QList<QPoint> points;
    if (auto rectsData = m_inRects.lock()) {
        for (const QRect& rect : rectsData->rects()) {
            if (m_mode == 1) {
                points.append(rect.topLeft());
                points.append(rect.topRight());
                points.append(rect.bottomLeft());
                points.append(rect.bottomRight());
            } else {
                points.append(rect.center());
            }
        }
    }
    m_outPoints = std::make_shared<PointsData>(points);
    m_outCount = std::make_shared<VariantData>(points.size());
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("输出 %1 个点").arg(points.size()));
    }
    emit dataUpdated(0);
    emit dataUpdated(1);
}

QJsonObject RectsToPointsBridgeModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("mode")] = m_modeCombo ? m_modeCombo->currentIndex() : m_mode;
    return json;
}

void RectsToPointsBridgeModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);
    m_mode = std::clamp(json.value(QStringLiteral("mode")).toInt(m_mode), 0, 1);
    if (m_modeCombo) {
        QSignalBlocker b(m_modeCombo);
        m_modeCombo->setCurrentIndex(m_mode);
    }
    process();
}

unsigned PointsToRectsBridgeModel::nPorts(QtNodes::PortType t) const
{
    return t == QtNodes::PortType::In ? 3 : (t == QtNodes::PortType::Out ? 1 : 0);
}

QtNodes::NodeDataType PointsToRectsBridgeModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const
{
    if (t == QtNodes::PortType::In) {
        if (i == 0) return PointsData().type();
        return VariantData(0).typeIn();
    }
    return RectsData().type();
}

void PointsToRectsBridgeModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i)
{
    embeddedWidget();
    if (i == 0) {
        m_inPoints = std::dynamic_pointer_cast<PointsData>(n);
    } else if (i == 1) {
        m_inWidth = std::dynamic_pointer_cast<VariantData>(n);
        if (auto w = m_inWidth.lock()) {
            int value = m_width;
            if (variantToInt(w->variant(), value)) {
                m_width = std::clamp(value, 1, 9999);
                QSignalBlocker b(m_widthSpin);
                m_widthSpin->setValue(m_width);
                m_widthSpin->setEnabled(false);
            } else {
                m_widthSpin->setEnabled(true);
            }
        } else {
            m_widthSpin->setEnabled(true);
        }
    } else if (i == 2) {
        m_inHeight = std::dynamic_pointer_cast<VariantData>(n);
        if (auto h = m_inHeight.lock()) {
            int value = m_height;
            if (variantToInt(h->variant(), value)) {
                m_height = std::clamp(value, 1, 9999);
                QSignalBlocker b(m_heightSpin);
                m_heightSpin->setValue(m_height);
                m_heightSpin->setEnabled(false);
            } else {
                m_heightSpin->setEnabled(true);
            }
        } else {
            m_heightSpin->setEnabled(true);
        }
    }
    process();
}

std::shared_ptr<QtNodes::NodeData> PointsToRectsBridgeModel::outData(QtNodes::PortIndex)
{
    return m_outRects;
}

QWidget* PointsToRectsBridgeModel::embeddedWidget()
{
    if (m_widthSpin) {
        return m_widthSpin->parentWidget();
    }
    auto* w = new QWidget();
    auto* g = new QGridLayout(w);
    g->setContentsMargins(2, 2, 2, 2);
    g->addWidget(new QLabel(QStringLiteral("宽"), w), 0, 0);
    m_widthSpin = new QSpinBox(w);
    m_widthSpin->setRange(1, 9999);
    m_widthSpin->setValue(m_width);
    g->addWidget(m_widthSpin, 0, 1);

    g->addWidget(new QLabel(QStringLiteral("高"), w), 1, 0);
    m_heightSpin = new QSpinBox(w);
    m_heightSpin->setRange(1, 9999);
    m_heightSpin->setValue(m_height);
    g->addWidget(m_heightSpin, 1, 1);

    m_statusLabel = new QLabel(QStringLiteral("等待点集输入"), w);
    m_statusLabel->setWordWrap(true);
    g->addWidget(m_statusLabel, 2, 0, 1, 2);

    connect(m_widthSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_width = v; process(); });
    connect(m_heightSpin, QOverload<int>::of(&QSpinBox::valueChanged), [this](int v){ m_height = v; process(); });
    return w;
}

void PointsToRectsBridgeModel::process()
{
    QList<QRect> rects;
    if (auto points = m_inPoints.lock()) {
        for (const QPoint& point : points->points()) {
            rects.append(QRect(point.x() - m_width / 2, point.y() - m_height / 2, m_width, m_height));
        }
    }
    m_outRects = std::make_shared<RectsData>(rects);
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("输出 %1 个矩形").arg(rects.size()));
    }
    emit dataUpdated(0);
}

QJsonObject PointsToRectsBridgeModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json[QStringLiteral("width")] = m_widthSpin ? m_widthSpin->value() : m_width;
    json[QStringLiteral("height")] = m_heightSpin ? m_heightSpin->value() : m_height;
    return json;
}

void PointsToRectsBridgeModel::load(const QJsonObject& json)
{
    NodeDelegateModel::load(json);
    m_width = std::clamp(json.value(QStringLiteral("width")).toInt(m_width), 1, 9999);
    m_height = std::clamp(json.value(QStringLiteral("height")).toInt(m_height), 1, 9999);
    if (m_widthSpin) {
        QSignalBlocker bw(m_widthSpin);
        QSignalBlocker bh(m_heightSpin);
        m_widthSpin->setValue(m_width);
        m_heightSpin->setValue(m_height);
    }
    process();
}

VideoDecodeModel::VideoDecodeModel() : m_cap(new cv::VideoCapture()) {}
VideoDecodeModel::~VideoDecodeModel(){ if(m_cap){ if(m_cap->isOpened()) m_cap->release(); delete m_cap; m_cap=nullptr; } }
unsigned VideoDecodeModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::Out?1:0; }
QtNodes::NodeDataType VideoDecodeModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return ImageData().type(); }
std::shared_ptr<QtNodes::NodeData> VideoDecodeModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* VideoDecodeModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* v=new QVBoxLayout(m_widget); auto* row=new QHBoxLayout(); m_pathEdit=new QLineEdit(m_widget); m_pathEdit->setReadOnly(true); m_openButton=new QPushButton(QStringLiteral("打开视频"),m_widget); row->addWidget(m_pathEdit,1); row->addWidget(m_openButton); v->addLayout(row); m_nextButton=new QPushButton(QStringLiteral("下一帧"),m_widget); v->addWidget(m_nextButton); m_infoLabel=new QLabel(QStringLiteral("未加载"),m_widget); v->addWidget(m_infoLabel); connect(m_openButton,&QPushButton::clicked,this,&VideoDecodeModel::openVideo); connect(m_nextButton,&QPushButton::clicked,this,&VideoDecodeModel::nextFrame); return m_widget; }
void VideoDecodeModel::openVideo(){ const QString path=QFileDialog::getOpenFileName(nullptr,QStringLiteral("Open Video"),QDir::homePath(),QStringLiteral("Video Files (*.mp4 *.avi *.mov *.mkv *.wmv);;All Files (*.*)")); if(path.isEmpty()||!m_cap) return; if(m_cap->isOpened()) m_cap->release(); if(!m_cap->open(path.toStdString())){ if(m_infoLabel) m_infoLabel->setText(QStringLiteral("打开失败")); return; } if(m_pathEdit) m_pathEdit->setText(path); m_totalFrames=static_cast<int>(m_cap->get(cv::CAP_PROP_FRAME_COUNT)); m_currentFrame=0; readFrame(0);} 
void VideoDecodeModel::nextFrame(){ if(!m_cap||!m_cap->isOpened()) return; int next=m_currentFrame+1; if(next>=std::max(1,m_totalFrames)) next=0; readFrame(next);} 
bool VideoDecodeModel::readFrame(int idx){ if(!m_cap||!m_cap->isOpened()) return false; m_cap->set(cv::CAP_PROP_POS_FRAMES,idx); cv::Mat frame; if(!m_cap->read(frame)||frame.empty()) return false; m_currentFrame=idx; m_outImage=std::make_shared<ImageData>(MatToQImage(frame)); if(m_infoLabel) m_infoLabel->setText(QStringLiteral("帧 %1/%2").arg(idx).arg(std::max(0,m_totalFrames-1))); emit dataUpdated(0); return true; }

VideoEncodeOutputModel::VideoEncodeOutputModel() : m_writer(new cv::VideoWriter()) {}
VideoEncodeOutputModel::~VideoEncodeOutputModel(){ if(m_writer){ if(m_writer->isOpened()) m_writer->release(); delete m_writer; m_writer=nullptr; } }
unsigned VideoEncodeOutputModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType VideoEncodeOutputModel::dataType(QtNodes::PortType t, QtNodes::PortIndex) const { return t==QtNodes::PortType::In?ImageData().type():FileData().type(); }
void VideoEncodeOutputModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ auto img=std::dynamic_pointer_cast<ImageData>(n); if(!img) return; tryWriteFrame(img->image()); }
std::shared_ptr<QtNodes::NodeData> VideoEncodeOutputModel::outData(QtNodes::PortIndex){ return m_outFile; }
QWidget* VideoEncodeOutputModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* v=new QVBoxLayout(m_widget); auto* row=new QHBoxLayout(); m_pathEdit=new QLineEdit(m_widget); m_chooseButton=new QPushButton(QStringLiteral("路径"),m_widget); row->addWidget(m_pathEdit,1); row->addWidget(m_chooseButton); v->addLayout(row); auto* row2=new QHBoxLayout(); m_startButton=new QPushButton(QStringLiteral("开始编码"),m_widget); m_stopButton=new QPushButton(QStringLiteral("停止编码"),m_widget); row2->addWidget(m_startButton); row2->addWidget(m_stopButton); v->addLayout(row2); auto* row3=new QHBoxLayout(); row3->addWidget(new QLabel(QStringLiteral("FPS"),m_widget)); m_fpsSpin=new QSpinBox(m_widget); m_fpsSpin->setRange(1,120); m_fpsSpin->setValue(30); row3->addWidget(m_fpsSpin); v->addLayout(row3); m_infoLabel=new QLabel(QStringLiteral("等待开始"),m_widget); v->addWidget(m_infoLabel); connect(m_chooseButton,&QPushButton::clicked,this,&VideoEncodeOutputModel::choosePath); connect(m_startButton,&QPushButton::clicked,this,&VideoEncodeOutputModel::startWriter); connect(m_stopButton,&QPushButton::clicked,this,&VideoEncodeOutputModel::stopWriter); return m_widget; }
void VideoEncodeOutputModel::choosePath(){ const QString p=QFileDialog::getSaveFileName(nullptr,QStringLiteral("Save Video"),QDir::homePath(),QStringLiteral("MP4 (*.mp4);;AVI (*.avi)")); if(!p.isEmpty()&&m_pathEdit) m_pathEdit->setText(p); }
void VideoEncodeOutputModel::startWriter(){ if(!m_writer) return; if(m_writer->isOpened()) m_writer->release(); if(m_infoLabel) m_infoLabel->setText(QStringLiteral("编码已启用，等待帧")); }
void VideoEncodeOutputModel::stopWriter(){ if(!m_writer) return; if(m_writer->isOpened()) m_writer->release(); const QString p=m_pathEdit?m_pathEdit->text():QString(); if(!p.isEmpty()){ m_outFile=std::make_shared<FileData>(p); emit dataUpdated(0);} if(m_infoLabel) m_infoLabel->setText(QStringLiteral("编码停止")); }
void VideoEncodeOutputModel::tryWriteFrame(const QImage& image){ if(!m_writer||!m_pathEdit) return; const QString path=m_pathEdit->text().trimmed(); if(path.isEmpty()) return; cv::Mat frame=QImageToMat(image); if(frame.empty()) return; if(frame.channels()==1) cv::cvtColor(frame,frame,cv::COLOR_GRAY2BGR); if(!m_writer->isOpened()){ const int fourcc=cv::VideoWriter::fourcc('m','p','4','v'); if(!m_writer->open(path.toStdString(),fourcc,m_fpsSpin?m_fpsSpin->value():30,cv::Size(frame.cols,frame.rows),true)){ if(m_infoLabel) m_infoLabel->setText(QStringLiteral("打开编码器失败")); return; } }
    (*m_writer) << frame; if(m_infoLabel) m_infoLabel->setText(QStringLiteral("写入一帧: %1x%2").arg(frame.cols).arg(frame.rows)); }

unsigned LogicCompareModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType LogicCompareModel::dataType(QtNodes::PortType t, QtNodes::PortIndex) const { return t==QtNodes::PortType::Out?VariantData(false).type():VariantData().typeIn(); }
void LogicCompareModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_a=toVariant(n); else m_b=toVariant(n); evaluate(); }
std::shared_ptr<QtNodes::NodeData> LogicCompareModel::outData(QtNodes::PortIndex){ return m_out; }
QWidget* LogicCompareModel::embeddedWidget(){ if(!m_op){ m_op=new QComboBox(); m_op->addItems({QStringLiteral("=="),QStringLiteral("!="),QStringLiteral(">"),QStringLiteral("<"),QStringLiteral(">="),QStringLiteral("<=")}); m_op->setCurrentIndex(std::clamp(m_operatorIndex, 0, 5)); QObject::connect(m_op,QOverload<int>::of(&QComboBox::currentIndexChanged),[this](int idx){ m_operatorIndex = idx; evaluate();}); } return m_op; }
void LogicCompareModel::evaluate(){ const QStringList ops{QStringLiteral("=="),QStringLiteral("!="),QStringLiteral(">"),QStringLiteral("<"),QStringLiteral(">="),QStringLiteral("<=")}; const QString op=m_op?m_op->currentText():ops.value(std::clamp(m_operatorIndex, 0, 5), QStringLiteral("==")); bool r=false; if(op=="==") r=(m_a==m_b); else if(op=="!=") r=(m_a!=m_b); else { const double da=m_a.toDouble(); const double db=m_b.toDouble(); if(op==">") r=da>db; else if(op=="<") r=da<db; else if(op==">=") r=da>=db; else if(op=="<=") r=da<=db; } m_out=std::make_shared<VariantData>(r); emit dataUpdated(0);} 
QJsonObject LogicCompareModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("operatorIndex")] = m_op ? m_op->currentIndex() : m_operatorIndex; return j; }
void LogicCompareModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_operatorIndex = std::clamp(json.value(QStringLiteral("operatorIndex")).toInt(m_operatorIndex), 0, 5); if(m_op){ QSignalBlocker b(m_op); m_op->setCurrentIndex(m_operatorIndex);} evaluate(); }

unsigned BooleanVariableModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType BooleanVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData(false).typeIn(); }
void BooleanVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ if(auto v=std::dynamic_pointer_cast<VariantData>(n); v && v->metaType()==QMetaType::Bool){ if(m_check) { QSignalBlocker b(m_check); m_check->setChecked(v->variant().toBool()); m_check->setEnabled(false);} updateOut(v->variant().toBool()); } else if(m_check) m_check->setEnabled(true); }
std::shared_ptr<QtNodes::NodeData> BooleanVariableModel::outData(QtNodes::PortIndex){ return m_out; }
QWidget* BooleanVariableModel::embeddedWidget(){ if(!m_check){ m_check=new QCheckBox(QStringLiteral("值")); m_check->setChecked(m_value); QObject::connect(m_check,&QCheckBox::toggled,[this](bool c){ updateOut(c);}); updateOut(m_value);} return m_check; }
void BooleanVariableModel::updateOut(bool v){ m_value = v; m_out=std::make_shared<VariantData>(v); emit dataUpdated(0);} 
QJsonObject BooleanVariableModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("value")] = m_check ? m_check->isChecked() : m_value; return j; }
void BooleanVariableModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_value = json.value(QStringLiteral("value")).toBool(m_value); if(m_check){ QSignalBlocker b(m_check); m_check->setChecked(m_value);} updateOut(m_value); }

unsigned PointVariableModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?2:0);} 
QtNodes::NodeDataType PointVariableModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return VariantData(QPoint()).typeIn(); return i==0?PointData().type():VariantData(QPoint()).typeIn(); }
void PointVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ if(auto v=std::dynamic_pointer_cast<VariantData>(n); v && v->metaType()==QMetaType::QPoint){ const QPoint p=v->variant().toPoint(); if(m_x&&m_y){ QSignalBlocker bx(m_x), by(m_y); m_x->setValue(p.x()); m_y->setValue(p.y()); m_x->setEnabled(false); m_y->setEnabled(false);} updateOut(p);} else if(m_x&&m_y){ m_x->setEnabled(true); m_y->setEnabled(true);} }
std::shared_ptr<QtNodes::NodeData> PointVariableModel::outData(QtNodes::PortIndex p){ if(p==0) return m_outPoint; return m_outVariant; }
QWidget* PointVariableModel::embeddedWidget(){ if(!m_x){ auto* w=new QWidget(); auto* l=new QHBoxLayout(w); l->setContentsMargins(0,0,0,0); l->addWidget(new QLabel(QStringLiteral("X"),w)); m_x=new QSpinBox(w); m_x->setRange(-99999,99999); l->addWidget(m_x); l->addWidget(new QLabel(QStringLiteral("Y"),w)); m_y=new QSpinBox(w); m_y->setRange(-99999,99999); l->addWidget(m_y); { QSignalBlocker bx(m_x), by(m_y); m_x->setValue(m_point.x()); m_y->setValue(m_point.y()); } QObject::connect(m_x,QOverload<int>::of(&QSpinBox::valueChanged),[this](int){ updateOut(QPoint(m_x->value(),m_y->value()));}); QObject::connect(m_y,QOverload<int>::of(&QSpinBox::valueChanged),[this](int){ updateOut(QPoint(m_x->value(),m_y->value()));}); updateOut(m_point); return w;} return m_x->parentWidget(); }
void PointVariableModel::updateOut(const QPoint& p){ m_point = p; m_outPoint=std::make_shared<PointData>(p); m_outVariant=std::make_shared<VariantData>(p); emit dataUpdated(0); emit dataUpdated(1);} 
QJsonObject PointVariableModel::save() const { QJsonObject j = NodeDelegateModel::save(); const QPoint p = (m_x && m_y) ? QPoint(m_x->value(), m_y->value()) : m_point; j[QStringLiteral("x")] = p.x(); j[QStringLiteral("y")] = p.y(); return j; }
void PointVariableModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_point.setX(json.value(QStringLiteral("x")).toInt(m_point.x())); m_point.setY(json.value(QStringLiteral("y")).toInt(m_point.y())); if(m_x && m_y){ QSignalBlocker bx(m_x), by(m_y); m_x->setValue(m_point.x()); m_y->setValue(m_point.y()); } updateOut(m_point); }

unsigned ArrayVariableModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType ArrayVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void ArrayVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ if(auto v=std::dynamic_pointer_cast<VariantData>(n)){ m_text = v->toString(); if(m_edit){ QSignalBlocker b(m_edit); m_edit->setText(m_text); m_edit->setEnabled(false);} m_out=std::make_shared<VariantData>(v->variant()); emit dataUpdated(0); } else if(m_edit){ m_edit->setEnabled(true); updateOut(m_edit->text()); } }
std::shared_ptr<QtNodes::NodeData> ArrayVariableModel::outData(QtNodes::PortIndex){ return m_out; }
QWidget* ArrayVariableModel::embeddedWidget(){ if(!m_edit){ m_edit=new QLineEdit(); m_edit->setPlaceholderText(QStringLiteral("1,2,3")); m_edit->setText(m_text); QObject::connect(m_edit,&QLineEdit::textChanged,[this](const QString& t){ updateOut(t);}); updateOut(m_text); } return m_edit; }
void ArrayVariableModel::updateOut(const QString& text){ m_text = text; QVariantList list; for(const QString& s : text.split(',',Qt::SkipEmptyParts)){ bool ok=false; const double v=s.trimmed().toDouble(&ok); if(ok) list.append(v); else list.append(s.trimmed()); } m_out=std::make_shared<VariantData>(list); emit dataUpdated(0);} 
QJsonObject ArrayVariableModel::save() const { QJsonObject j = NodeDelegateModel::save(); j[QStringLiteral("text")] = m_edit ? m_edit->text() : m_text; return j; }
void ArrayVariableModel::load(const QJsonObject& json){ NodeDelegateModel::load(json); m_text = json.value(QStringLiteral("text")).toString(m_text); if(m_edit){ QSignalBlocker b(m_edit); m_edit->setText(m_text);} updateOut(m_text); }
