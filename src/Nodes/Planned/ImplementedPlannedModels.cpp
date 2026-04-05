#include "ImplementedPlannedModels.h"

#include <algorithm>

#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QSignalBlocker>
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

unsigned RotateTransformModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?3:(t==QtNodes::PortType::Out?1:0); }
QtNodes::NodeDataType RotateTransformModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In){ if(i==0) return ImageData().type(); return VariantData().typeIn(); } return ImageData().type(); }
void RotateTransformModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else if(auto v=std::dynamic_pointer_cast<VariantData>(n)){ if(v->variant().canConvert<double>()){ if(i==1) m_angle=v->variant().toDouble(); else m_scale=v->variant().toDouble(); } } process(); }
std::shared_ptr<QtNodes::NodeData> RotateTransformModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* RotateTransformModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* g=new QGridLayout(m_widget); g->addWidget(new QLabel(QStringLiteral("角度"),m_widget),0,0); m_angleSpin=new QDoubleSpinBox(m_widget); m_angleSpin->setRange(-360.0,360.0); m_angleSpin->setValue(m_angle); g->addWidget(m_angleSpin,0,1); g->addWidget(new QLabel(QStringLiteral("缩放"),m_widget),1,0); m_scaleSpin=new QDoubleSpinBox(m_widget); m_scaleSpin->setRange(0.01,10.0); m_scaleSpin->setValue(m_scale); g->addWidget(m_scaleSpin,1,1); connect(m_angleSpin,QOverload<double>::of(&QDoubleSpinBox::valueChanged),[this](double v){m_angle=v; process();}); connect(m_scaleSpin,QOverload<double>::of(&QDoubleSpinBox::valueChanged),[this](double v){m_scale=v; process();}); return m_widget; }
void RotateTransformModel::process(){ auto lock=m_inImage.lock(); if(!lock){ m_outImage.reset(); emit dataUpdated(0); return; } cv::Mat src=QImageToMat(lock->image()); if(src.empty()){ m_outImage.reset(); emit dataUpdated(0); return; } const cv::Point2f center(src.cols/2.0f, src.rows/2.0f); cv::Mat M=cv::getRotationMatrix2D(center,m_angle,m_scale); cv::Mat dst; cv::warpAffine(src,dst,M,src.size()); m_outImage=std::make_shared<ImageData>(MatToQImage(dst)); emit dataUpdated(0);} 

unsigned PerspectiveTransformModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType PerspectiveTransformModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return i==0?ImageData().type():PointsData().type(); return ImageData().type(); }
void PerspectiveTransformModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else m_inPoints=std::dynamic_pointer_cast<PointsData>(n); process(); }
std::shared_ptr<QtNodes::NodeData> PerspectiveTransformModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* PerspectiveTransformModel::embeddedWidget(){ if(!m_label) m_label=new QLabel(QStringLiteral("输入4个点执行透视变换")); return m_label; }
void PerspectiveTransformModel::process(){ auto imageLock=m_inImage.lock(); if(!imageLock){ m_outImage.reset(); emit dataUpdated(0); return;} cv::Mat src=QImageToMat(imageLock->image()); if(src.empty()){ m_outImage.reset(); emit dataUpdated(0); return;} auto ptsLock=m_inPoints.lock(); if(!ptsLock || ptsLock->points().size()<4){ m_outImage=std::make_shared<ImageData>(imageLock->image()); emit dataUpdated(0); return;} auto pts=ptsLock->points(); std::vector<cv::Point2f> srcPts{{(float)pts[0].x(),(float)pts[0].y()},{(float)pts[1].x(),(float)pts[1].y()},{(float)pts[2].x(),(float)pts[2].y()},{(float)pts[3].x(),(float)pts[3].y()}}; std::vector<cv::Point2f> dstPts{{0,0},{(float)src.cols-1,0},{(float)src.cols-1,(float)src.rows-1},{0,(float)src.rows-1}}; cv::Mat M=cv::getPerspectiveTransform(srcPts,dstPts); cv::Mat dst; cv::warpPerspective(src,dst,M,src.size()); m_outImage=std::make_shared<ImageData>(MatToQImage(dst)); emit dataUpdated(0);} 

unsigned ModelLoadModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::Out?1:0; }
QtNodes::NodeDataType ModelLoadModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
std::shared_ptr<QtNodes::NodeData> ModelLoadModel::outData(QtNodes::PortIndex){ return m_outModel; }
QWidget* ModelLoadModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* l=new QHBoxLayout(m_widget); l->setContentsMargins(0,0,0,0); m_pathEdit=new QLineEdit(m_widget); m_pathEdit->setReadOnly(true); m_browseButton=new QPushButton(QStringLiteral("选择模型"),m_widget); l->addWidget(m_pathEdit,1); l->addWidget(m_browseButton); connect(m_browseButton,&QPushButton::clicked,this,&ModelLoadModel::browseModel); return m_widget; }
void ModelLoadModel::browseModel(){ const QString path=QFileDialog::getOpenFileName(nullptr,QStringLiteral("Open Model"),QDir::homePath(),QStringLiteral("Model Files (*.onnx *.xml *.bin *.pt);;All Files (*.*)")); if(path.isEmpty()) return; if(m_pathEdit) m_pathEdit->setText(path); QVariantMap model; model.insert(QStringLiteral("path"),path); model.insert(QStringLiteral("loaded"),true); m_outModel=std::make_shared<VariantData>(model); emit dataUpdated(0);} 

unsigned ImagePreprocessModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?2:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType ImagePreprocessModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return i==0?ImageData().type():VariantData().typeIn(); return VariantData().typeIn(); }
void ImagePreprocessModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else if(auto v=std::dynamic_pointer_cast<VariantData>(n)) if(v->metaType()==QMetaType::QSize) m_size=v->variant().toSize(); process(); }
std::shared_ptr<QtNodes::NodeData> ImagePreprocessModel::outData(QtNodes::PortIndex){ return m_outTensor; }
QWidget* ImagePreprocessModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* g=new QGridLayout(m_widget); g->addWidget(new QLabel(QStringLiteral("宽"),m_widget),0,0); m_wSpin=new QSpinBox(m_widget); m_wSpin->setRange(1,4096); m_wSpin->setValue(m_size.width()); g->addWidget(m_wSpin,0,1); g->addWidget(new QLabel(QStringLiteral("高"),m_widget),1,0); m_hSpin=new QSpinBox(m_widget); m_hSpin->setRange(1,4096); m_hSpin->setValue(m_size.height()); g->addWidget(m_hSpin,1,1); m_normalizeCheck=new QCheckBox(QStringLiteral("归一化(0-1)"),m_widget); m_normalizeCheck->setChecked(true); g->addWidget(m_normalizeCheck,2,0,1,2); connect(m_wSpin,QOverload<int>::of(&QSpinBox::valueChanged),[this](int v){m_size.setWidth(v); process();}); connect(m_hSpin,QOverload<int>::of(&QSpinBox::valueChanged),[this](int v){m_size.setHeight(v); process();}); connect(m_normalizeCheck,&QCheckBox::toggled,[this](bool){ process();}); return m_widget; }
void ImagePreprocessModel::process(){ auto lock=m_inImage.lock(); if(!lock){ m_outTensor.reset(); emit dataUpdated(0); return;} cv::Mat src=QImageToMat(lock->image()); if(src.empty()){m_outTensor.reset(); emit dataUpdated(0); return;} cv::Mat resized; cv::resize(src,resized,cv::Size(m_size.width(),m_size.height())); resized.convertTo(resized,CV_32F); if(!m_normalizeCheck || m_normalizeCheck->isChecked()) resized/=255.0f; QVariantMap tensor; tensor.insert(QStringLiteral("w"),m_size.width()); tensor.insert(QStringLiteral("h"),m_size.height()); tensor.insert(QStringLiteral("c"),resized.channels()); tensor.insert(QStringLiteral("size"),resized.total()*resized.channels()); m_outTensor=std::make_shared<VariantData>(tensor); emit dataUpdated(0);} 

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

unsigned DrawRectArrayModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?3:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType DrawRectArrayModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In){ if(i==0) return ImageData().type(); if(i==1) return ContoursData().type(); return RectsData().type(); } return ImageData().type(); }
void DrawRectArrayModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex i){ if(i==0) m_inImage=std::dynamic_pointer_cast<ImageData>(n); else if(i==1) m_inContours=std::dynamic_pointer_cast<ContoursData>(n); else m_inRects=std::dynamic_pointer_cast<RectsData>(n); draw(); }
std::shared_ptr<QtNodes::NodeData> DrawRectArrayModel::outData(QtNodes::PortIndex){ return m_outImage; }
QWidget* DrawRectArrayModel::embeddedWidget(){ if(m_widget) return m_widget; m_widget=new QWidget(); auto* l=new QHBoxLayout(m_widget); l->setContentsMargins(0,0,0,0); l->addWidget(new QLabel(QStringLiteral("线宽"),m_widget)); m_thickness=new QSpinBox(m_widget); m_thickness->setRange(1,20); m_thickness->setValue(2); l->addWidget(m_thickness); connect(m_thickness,QOverload<int>::of(&QSpinBox::valueChanged),[this](int){ draw();}); return m_widget; }
void DrawRectArrayModel::draw(){ auto imgLock=m_inImage.lock(); if(!imgLock){ m_outImage.reset(); emit dataUpdated(0); return;} cv::Mat mat=QImageToMat(imgLock->image()); if(mat.empty()){m_outImage.reset(); emit dataUpdated(0); return;} if(mat.channels()==1) cv::cvtColor(mat,mat,cv::COLOR_GRAY2BGR); const int th=m_thickness?m_thickness->value():2; if(auto r=m_inRects.lock()){ for(const QRect& qr: r->rects()) cv::rectangle(mat,cv::Rect(qr.x(),qr.y(),qr.width(),qr.height()),cv::Scalar(0,255,0),th);} if(auto c=m_inContours.lock()){ for(const QPolygon& poly: c->contours()){ std::vector<cv::Point> pts; pts.reserve(poly.size()); for(const QPoint& p: poly) pts.emplace_back(p.x(),p.y()); if(pts.size()>=2) cv::polylines(mat,pts,true,cv::Scalar(0,0,255),th); } } m_outImage=std::make_shared<ImageData>(MatToQImage(mat)); emit dataUpdated(0);} 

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
QWidget* LogicCompareModel::embeddedWidget(){ if(!m_op){ m_op=new QComboBox(); m_op->addItems({QStringLiteral("=="),QStringLiteral("!="),QStringLiteral(">"),QStringLiteral("<"),QStringLiteral(">="),QStringLiteral("<=")}); QObject::connect(m_op,QOverload<int>::of(&QComboBox::currentIndexChanged),[this](int){ evaluate();}); } return m_op; }
void LogicCompareModel::evaluate(){ const QString op=m_op?m_op->currentText():QStringLiteral("=="); bool r=false; if(op=="==") r=(m_a==m_b); else if(op=="!=") r=(m_a!=m_b); else { const double da=m_a.toDouble(); const double db=m_b.toDouble(); if(op==">") r=da>db; else if(op=="<") r=da<db; else if(op==">=") r=da>=db; else if(op=="<=") r=da<=db; } m_out=std::make_shared<VariantData>(r); emit dataUpdated(0);} 

unsigned BooleanVariableModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType BooleanVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData(false).typeIn(); }
void BooleanVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ if(auto v=std::dynamic_pointer_cast<VariantData>(n); v && v->metaType()==QMetaType::Bool){ if(m_check) { QSignalBlocker b(m_check); m_check->setChecked(v->variant().toBool()); m_check->setEnabled(false);} updateOut(v->variant().toBool()); } else if(m_check) m_check->setEnabled(true); }
std::shared_ptr<QtNodes::NodeData> BooleanVariableModel::outData(QtNodes::PortIndex){ return m_out; }
QWidget* BooleanVariableModel::embeddedWidget(){ if(!m_check){ m_check=new QCheckBox(QStringLiteral("值")); QObject::connect(m_check,&QCheckBox::toggled,[this](bool c){ updateOut(c);}); updateOut(false);} return m_check; }
void BooleanVariableModel::updateOut(bool v){ m_out=std::make_shared<VariantData>(v); emit dataUpdated(0);} 

unsigned PointVariableModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?2:0);} 
QtNodes::NodeDataType PointVariableModel::dataType(QtNodes::PortType t, QtNodes::PortIndex i) const { if(t==QtNodes::PortType::In) return VariantData(QPoint()).typeIn(); return i==0?PointData().type():VariantData(QPoint()).typeIn(); }
void PointVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ if(auto v=std::dynamic_pointer_cast<VariantData>(n); v && v->metaType()==QMetaType::QPoint){ const QPoint p=v->variant().toPoint(); if(m_x&&m_y){ QSignalBlocker bx(m_x), by(m_y); m_x->setValue(p.x()); m_y->setValue(p.y()); m_x->setEnabled(false); m_y->setEnabled(false);} updateOut(p);} else if(m_x&&m_y){ m_x->setEnabled(true); m_y->setEnabled(true);} }
std::shared_ptr<QtNodes::NodeData> PointVariableModel::outData(QtNodes::PortIndex p){ if(p==0) return m_outPoint; return m_outVariant; }
QWidget* PointVariableModel::embeddedWidget(){ if(!m_x){ auto* w=new QWidget(); auto* l=new QHBoxLayout(w); l->setContentsMargins(0,0,0,0); l->addWidget(new QLabel(QStringLiteral("X"),w)); m_x=new QSpinBox(w); m_x->setRange(-99999,99999); l->addWidget(m_x); l->addWidget(new QLabel(QStringLiteral("Y"),w)); m_y=new QSpinBox(w); m_y->setRange(-99999,99999); l->addWidget(m_y); QObject::connect(m_x,QOverload<int>::of(&QSpinBox::valueChanged),[this](int){ updateOut(QPoint(m_x->value(),m_y->value()));}); QObject::connect(m_y,QOverload<int>::of(&QSpinBox::valueChanged),[this](int){ updateOut(QPoint(m_x->value(),m_y->value()));}); updateOut(QPoint(0,0)); return w;} return m_x->parentWidget(); }
void PointVariableModel::updateOut(const QPoint& p){ m_outPoint=std::make_shared<PointData>(p); m_outVariant=std::make_shared<VariantData>(p); emit dataUpdated(0); emit dataUpdated(1);} 

unsigned ArrayVariableModel::nPorts(QtNodes::PortType t) const { return t==QtNodes::PortType::In?1:(t==QtNodes::PortType::Out?1:0);} 
QtNodes::NodeDataType ArrayVariableModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const { return VariantData().typeIn(); }
void ArrayVariableModel::setInData(std::shared_ptr<QtNodes::NodeData> n, QtNodes::PortIndex){ if(auto v=std::dynamic_pointer_cast<VariantData>(n)){ if(m_edit){ QSignalBlocker b(m_edit); m_edit->setText(v->toString()); m_edit->setEnabled(false);} m_out=std::make_shared<VariantData>(v->variant()); emit dataUpdated(0); } else if(m_edit){ m_edit->setEnabled(true); updateOut(m_edit->text()); } }
std::shared_ptr<QtNodes::NodeData> ArrayVariableModel::outData(QtNodes::PortIndex){ return m_out; }
QWidget* ArrayVariableModel::embeddedWidget(){ if(!m_edit){ m_edit=new QLineEdit(); m_edit->setPlaceholderText(QStringLiteral("1,2,3")); QObject::connect(m_edit,&QLineEdit::textChanged,[this](const QString& t){ updateOut(t);}); updateOut(QString()); } return m_edit; }
void ArrayVariableModel::updateOut(const QString& text){ QVariantList list; for(const QString& s : text.split(',',Qt::SkipEmptyParts)){ bool ok=false; const double v=s.trimmed().toDouble(&ok); if(ok) list.append(v); else list.append(s.trimmed()); } m_out=std::make_shared<VariantData>(list); emit dataUpdated(0);} 
