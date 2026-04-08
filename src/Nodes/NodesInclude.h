#ifndef NODESINCLUDE_H
#define NODESINCLUDE_H

#include <opencv2/opencv.hpp>

#include "Nodes/Constants/PiModel.h"

#include "Nodes/Basic/AdditionModel.h"
#include "Nodes/Basic/DivisionModel.h"
#include "Nodes/Basic/MathOperationDataModel.hpp"
#include "Nodes/Basic/MultiplicationModel.hpp"
#include "Nodes/Basic/NumberDisplayDataModel.hpp"
#include "Nodes/Basic/NumberSourceDataModel.hpp"
#include "Nodes/Basic/SubtractionModel.h"

#include "Nodes/Images/ImageLoaderModel.hpp"
#include "Nodes/Images/ImageShowModel.hpp"
#include "Nodes/Images/ImageInfoModel.h"
#include "Nodes/Images/ResultExportModel.h"
#include "Nodes/Images/DrawLinesModel.h"
#include "Nodes/Images/DrawRectsModel.h"
#include "Nodes/Images/ConvertImageToModel.h"
#include "Nodes/Images/ScaleImageModel.h"
#include "Nodes/Images/CutImageModel.h"
// Variables
#include "Nodes/Variables/SizeVarModel.h"
#include "Nodes/Variables/FileVarModel.h"
#include "Nodes/Variables/FileFromUrlModel.h"
#include "Nodes/Variables/RectVarModel.h"
#include "Nodes/Variables/RectModel.h"
#include "Nodes/Variables/ScalarVariableModel.h"
#include "Nodes/Variables/StringVariableModel.h"
#include "Nodes/Variables/ColorVariableModel.h"

// DataOperations
#include "Nodes/DataOperations/ScaleRects.h"

// opencv
#include "Nodes/OpenCV/ColorCVModel.h"
#include "Nodes/OpenCV/BinaryThresholdModel.h"
#include "Nodes/OpenCV/BinaryColorInvertModel.h"
#include "Nodes/OpenCV/ColorThresholdSegmentationModel.h"
#include "Nodes/OpenCV/GammaCorrectionModel.h"
#include "Nodes/OpenCV/BlurModel.h"
#include "Nodes/OpenCV/CannyModel.h"
#include "Nodes/OpenCV/GaussianBlurModel.h"
#include "Nodes/OpenCV/HoughLinesPModel.h"
#include "Nodes/OpenCV/CascadeClassifierModel.h"
#include "Nodes/OpenCV/EqualizeHistModel.h"
#include "Nodes/OpenCV/DetectMultiScaleModel.h"
#include "Nodes/OpenCV/MorphologyModels.h"
#include "Nodes/OpenCV/CornerDetectionModel.h"
#include "Nodes/OpenCV/ContourExtractionModel.h"
#include "Nodes/OpenCV/KeypointDescriptorModel.h"
#include "Nodes/OpenCV/PyrDown.h"
#include "Nodes/OpenCV/PyrUp.h"

// video
#include "Nodes/Video/CameraModel.h"
#include "Nodes/Video/CaptureModel.h"
#include "Nodes/Video/VideoSourceInputModel.h"
#include "Nodes/Video/ScreenSourceCaptureModel.h"

// data
#include "Nodes/Data/DataInclude.h"

// Conversor
#include "Nodes/Conversor/MatQt.h"

// Detection
#include "Nodes/Detection/FaceDetectionModel.h"

// OCR
#include "Nodes/OCR/OcrTextModel.h"

// Matching
#include "Nodes/Matching/TemplateMatchModel.h"

// Measure
#include "Nodes/Measure/SobelModel.h"
#include "Nodes/Measure/LaplacianModel.h"
#include "Nodes/Measure/MeanStdDevModel.h"
#include "Nodes/Measure/MinMaxLocModel.h"
#include "Nodes/Measure/HistogramModel.h"

// Compose
#include "Nodes/Compose/AddWeightedModel.h"
#include "Nodes/Compose/BitwiseModel.h"

// Planned placeholders
#include "Nodes/Planned/PlannedPlaceholderModels.h"
#include "Nodes/Planned/ImplementedPlannedModels.h"


#endif //NODESINCLUDE_H
