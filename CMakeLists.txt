cmake_minimum_required(VERSION 3.16)
project(LoomVisionBlueprintEngine)

# 统一使用 C++17，避免各个目标各自声明造成配置分散。
set(CMAKE_CXX_STANDARD 17)

# 单配置生成器下默认走 Release，减少首次配置时的手工选择成本。
if (NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif ()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Release")

# 允许从环境变量继承 Qt/OpenCV 的 CMake 包路径，便于本地快速切换 SDK。
if (NOT DEFINED Qt6_DIR AND DEFINED ENV{Qt6_DIR} AND NOT "$ENV{Qt6_DIR}" STREQUAL "")
    set(Qt6_DIR "$ENV{Qt6_DIR}" CACHE PATH "Path to Qt6Config.cmake directory")
endif ()
if (NOT DEFINED OpenCV_DIR AND DEFINED ENV{OpenCV_DIR} AND NOT "$ENV{OpenCV_DIR}" STREQUAL "")
    set(OpenCV_DIR "$ENV{OpenCV_DIR}" CACHE PATH "Path to OpenCVConfig.cmake directory")
endif ()

# 查找本项目直接使用到的 Qt 模块。
find_package(Qt6 COMPONENTS Widgets Gui Concurrent Multimedia Network REQUIRED)

# 仅开启 MOC/RCC，界面全部改为代码构建后不再启用 AUTOUIC。
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 查找 OpenCV 包配置。
find_package(OpenCV CONFIG REQUIRED)

# 将裁剪后的 vendored QtNodes 子库纳入当前构建图。
add_subdirectory(3rdparty/nodeeditor)

# 收集主程序源文件；节点表单已经统一改为手写 QWidget 代码。
add_executable(LoomVisionBlueprintEngine
        resources/images/images.qrc
        src/main.cpp
        src/StyleSettings.cpp
        src/StyleSettings.h
        src/VersionInfo.cpp
        src/VersionInfo.h
        src/Dialogs/CanvasSettingsDialog.cpp
        src/Dialogs/CanvasSettingsDialog.h
        src/Dialogs/FontSettingsDialog.cpp
        src/Dialogs/FontSettingsDialog.h
        src/Dialogs/ThemeSettingsDialog.cpp
        src/Dialogs/ThemeSettingsDialog.h
        src/Nodes/ManualNodeForms.h
        #src/Nodes/OpenCV/FacialDetectorModel.cpp
        #src/Nodes/OpenCV/FacialDetectorModel.h
        #src/Nodes/OpenCV/RectangleModel.cpp
        #src/Nodes/OpenCV/RectangleModel.h
        src/CustomWidgets/CheckBoxReadOnly.cpp
        src/CustomWidgets/CheckBoxReadOnly.h
        src/CustomWidgets/StartupWindow.cpp
        src/CustomWidgets/StartupWindow.h
        src/CustomWidgets/WindowTitleBar.cpp
        src/CustomWidgets/WindowTitleBar.h
        src/Nodes/Basic/AdditionModel.h
        src/Nodes/Basic/DivisionModel.h
        src/Nodes/Basic/MathOperationDataModel.cpp
        src/Nodes/Basic/MathOperationDataModel.hpp
        src/Nodes/Basic/MultiplicationModel.hpp
        src/Nodes/Basic/NumberDisplayDataModel.cpp
        src/Nodes/Basic/NumberDisplayDataModel.hpp
        src/Nodes/Basic/NumberSourceDataModel.cpp
        src/Nodes/Basic/NumberSourceDataModel.hpp
        src/Nodes/Basic/SubtractionModel.h
        src/Nodes/Constants/PiModel.cpp
        src/Nodes/Constants/PiModel.h
        src/Nodes/Conversor/MatQt.cpp
        src/Nodes/Conversor/MatQt.h
        src/Nodes/Data/CascadeClassifierData.h
        src/Nodes/Data/DataInclude.h
        src/Nodes/Data/FileData.h
        src/Nodes/Data/ImageData.h
        src/Nodes/Data/ImageFormatData.h
        src/Nodes/Data/LinesSegmentData.h
        src/Nodes/Data/RectsData.h
        src/Nodes/Data/PointsData.h
        src/Nodes/Data/ContoursData.h
        src/Nodes/Data/FeatureVectorData.h
        src/Nodes/Data/VariantData.h
        src/Nodes/Images/DrawLinesModel.cpp
        src/Nodes/Images/DrawLinesModel.h
        src/Nodes/Images/DrawRectsModel.cpp
        src/Nodes/Images/DrawRectsModel.h
        src/Nodes/Images/ImageInfoModel.cpp
        src/Nodes/Images/ImageInfoModel.h
        src/Nodes/Images/ResultExportModel.cpp
        src/Nodes/Images/ResultExportModel.h
        src/Nodes/Images/ImageLoaderModel.cpp
        src/Nodes/Images/ImageLoaderModel.hpp
        src/Nodes/Images/ImageShowModel.cpp
        src/Nodes/Images/ImageShowModel.hpp
        src/Nodes/NodesInclude.cpp
        src/Nodes/NodesInclude.h
        src/Nodes/OpenCV/BlurModel.cpp
        src/Nodes/OpenCV/BlurModel.h
        src/Nodes/OpenCV/CannyModel.cpp
        src/Nodes/OpenCV/CannyModel.h
        src/Nodes/OpenCV/CascadeClassifierModel.cpp
        src/Nodes/OpenCV/CascadeClassifierModel.h
        src/Nodes/OpenCV/ColorCVModel.cpp
        src/Nodes/OpenCV/ColorCVModel.h
        src/Nodes/OpenCV/BinaryThresholdModel.cpp
        src/Nodes/OpenCV/BinaryThresholdModel.h
        src/Nodes/OpenCV/BinaryColorInvertModel.cpp
        src/Nodes/OpenCV/BinaryColorInvertModel.h
        src/Nodes/OpenCV/ColorThresholdSegmentationModel.cpp
        src/Nodes/OpenCV/ColorThresholdSegmentationModel.h
        src/Nodes/OpenCV/GammaCorrectionModel.cpp
        src/Nodes/OpenCV/GammaCorrectionModel.h
        src/Nodes/OpenCV/DetectMultiScaleModel.cpp
        src/Nodes/OpenCV/DetectMultiScaleModel.h
        src/Nodes/OpenCV/MorphologyModels.cpp
        src/Nodes/OpenCV/MorphologyModels.h
        src/Nodes/OpenCV/CornerDetectionModel.cpp
        src/Nodes/OpenCV/CornerDetectionModel.h
        src/Nodes/OpenCV/ContourExtractionModel.cpp
        src/Nodes/OpenCV/ContourExtractionModel.h
        src/Nodes/OpenCV/KeypointDescriptorModel.cpp
        src/Nodes/OpenCV/KeypointDescriptorModel.h
        src/Nodes/OpenCV/EqualizeHistModel.cpp
        src/Nodes/OpenCV/EqualizeHistModel.h
        src/Nodes/OpenCV/GaussianBlurModel.cpp
        src/Nodes/OpenCV/GaussianBlurModel.h
        src/Nodes/OpenCV/HoughLinesPModel.cpp
        src/Nodes/OpenCV/HoughLinesPModel.h
        src/Nodes/Variables/FileVarModel.cpp
        src/Nodes/Variables/FileVarModel.h
        src/Nodes/Variables/SizeVarModel.cpp
        src/Nodes/Variables/SizeVarModel.h
        src/MainWindow.cpp
        src/MainWindow.h
        src/Nodes/Variables/RectVarModel.cpp
        src/Nodes/Variables/RectVarModel.h
        src/Nodes/Variables/ScalarVariableModel.cpp
        src/Nodes/Variables/ScalarVariableModel.h
        src/Nodes/Variables/StringVariableModel.cpp
        src/Nodes/Variables/StringVariableModel.h
        src/Nodes/Variables/ColorVariableModel.cpp
        src/Nodes/Variables/ColorVariableModel.h
        src/Nodes/Data/PointData.h
        src/Nodes/Data/RectData.h
        src/Nodes/Images/ConvertImageToModel.cpp
        src/Nodes/Images/ConvertImageToModel.h
        src/Nodes/Images/ScaleImageModel.cpp
        src/Nodes/Images/ScaleImageModel.h
        src/Nodes/DataOperations/ScaleRects.cpp
        src/Nodes/DataOperations/ScaleRects.h
        src/Nodes/Variables/RectModel.cpp
        src/Nodes/Variables/RectModel.h
        src/Nodes/Images/CutImageModel.cpp
        src/Nodes/Images/CutImageModel.h
        src/Nodes/Video/CameraModel.cpp
        src/Nodes/Video/CameraModel.h
        src/Nodes/Video/CaptureModel.cpp
        src/Nodes/Video/CaptureModel.h
        src/Nodes/Video/VideoSourceInputModel.cpp
        src/Nodes/Video/VideoSourceInputModel.h
        src/Nodes/Video/ScreenSourceCaptureModel.cpp
        src/Nodes/Video/ScreenSourceCaptureModel.h
        src/Nodes/Planned/PlannedPlaceholderModels.h
        src/Nodes/Planned/ImplementedPlannedModels.h
        src/Nodes/Planned/ImplementedPlannedModels.cpp
        src/CustomWidgets/DragableTreeOfNodes.cpp
        src/CustomWidgets/DragableTreeOfNodes.h
        src/CustomWidgets/DropGraphicsView.cpp
        src/CustomWidgets/DropGraphicsView.h
        src/Nodes/OpenCV/PyrDown.cpp
        src/Nodes/OpenCV/PyrDown.h
        src/Nodes/OpenCV/PyrUp.cpp
        src/Nodes/OpenCV/PyrUp.h
        src/Nodes/Variables/FileFromUrlModel.cpp
        src/Nodes/Variables/FileFromUrlModel.h
        src/Nodes/Detection/FaceDetectionModel.cpp
        src/Nodes/Detection/FaceDetectionModel.h
        src/Nodes/OCR/OcrTextModel.cpp
        src/Nodes/OCR/OcrTextModel.h
        src/Nodes/Matching/TemplateMatchModel.cpp
        src/Nodes/Matching/TemplateMatchModel.h
        src/Nodes/Measure/SobelModel.cpp
        src/Nodes/Measure/SobelModel.h
        src/Nodes/Measure/LaplacianModel.cpp
        src/Nodes/Measure/LaplacianModel.h
        src/Nodes/Measure/MeanStdDevModel.cpp
        src/Nodes/Measure/MeanStdDevModel.h
        src/Nodes/Measure/MinMaxLocModel.cpp
        src/Nodes/Measure/MinMaxLocModel.h
        src/Nodes/Measure/HistogramModel.cpp
        src/Nodes/Measure/HistogramModel.h
        src/Nodes/Compose/AddWeightedModel.cpp
        src/Nodes/Compose/AddWeightedModel.h
        src/Nodes/Compose/BitwiseModel.cpp
        src/Nodes/Compose/BitwiseModel.h
)

# 人脸级联资源：随工程维护，并在构建后复制到程序目录（含 haarcascades 子目录）。
set(FACE_CASCADE_RESOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/resources/haarcascades")
set(FACE_CASCADE_RESOURCE_FILES
        "${FACE_CASCADE_RESOURCE_DIR}/haarcascade_frontalface_c.xml"
        "${FACE_CASCADE_RESOURCE_DIR}/haarcascade_frontalface_default.xml"
)
foreach (_cascade_file IN LISTS FACE_CASCADE_RESOURCE_FILES)
    if (EXISTS "${_cascade_file}")
        get_filename_component(_cascade_name "${_cascade_file}" NAME)
        add_custom_command(TARGET LoomVisionBlueprintEngine POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:LoomVisionBlueprintEngine>/haarcascades"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_cascade_file}" "$<TARGET_FILE_DIR:LoomVisionBlueprintEngine>/${_cascade_name}"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${_cascade_file}" "$<TARGET_FILE_DIR:LoomVisionBlueprintEngine>/haarcascades/${_cascade_name}"
                COMMENT "Copying face cascade resource: ${_cascade_name}"
        )
    endif ()
endforeach ()

# 链接节点编辑器、OpenCV 与项目用到的 Qt 模块。
target_link_libraries(LoomVisionBlueprintEngine PRIVATE
        QtNodes::QtNodes
        ${OpenCV_LIBS}
        Qt6::Concurrent
        Qt6::Multimedia
        Qt6::Network
)

if (WIN32)
    target_link_libraries(LoomVisionBlueprintEngine PRIVATE dwmapi d3d11 dxgi)
endif ()

# Windows 下补齐运行目录和部署步骤，方便直接从构建产物启动。
if (WIN32)
    # 统一把可执行文件放到 build/bin，便于后续复制依赖库。
    set_target_properties(LoomVisionBlueprintEngine PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )

    # 根据 OpenCV_DIR 反推 DLL 目录，并在构建后复制运行时依赖。
    if (DEFINED OpenCV_DIR)
        set(OPENCV_BIN_DIR "")
        set(_opencv_bin_candidates
                "${OpenCV_DIR}/../bin"
                "${OpenCV_DIR}/../../bin"
                "${OpenCV_DIR}/../../../bin"
        )
        foreach (_candidate IN LISTS _opencv_bin_candidates)
            get_filename_component(_candidate_abs "${_candidate}" ABSOLUTE)
            if (EXISTS "${_candidate_abs}")
                set(OPENCV_BIN_DIR "${_candidate_abs}")
                break()
            endif ()
        endforeach ()
        if (OPENCV_BIN_DIR)
            add_custom_command(TARGET LoomVisionBlueprintEngine POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_directory "${OPENCV_BIN_DIR}" "$<TARGET_FILE_DIR:LoomVisionBlueprintEngine>"
                    COMMENT "Copying OpenCV runtime files"
            )
        endif ()
    endif ()

    # 查找并执行 windeployqt，自动收集 Qt 运行时插件和 DLL。
    set(_qt_hints "")
    if (DEFINED Qt6_DIR)
        get_filename_component(_qt_cmake_dir "${Qt6_DIR}" ABSOLUTE)
        get_filename_component(_qt_lib_dir "${_qt_cmake_dir}/../.." ABSOLUTE)
        get_filename_component(_qt_root_dir "${_qt_lib_dir}/.." ABSOLUTE)
        list(APPEND _qt_hints "${_qt_root_dir}/bin")
    endif ()
    if (DEFINED CMAKE_PREFIX_PATH)
        list(APPEND _qt_hints "${CMAKE_PREFIX_PATH}/bin")
    endif ()
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS ${_qt_hints})
    if (WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET LoomVisionBlueprintEngine POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}" --verbose 0 --no-translations --no-system-dxc-compiler "$<TARGET_FILE:LoomVisionBlueprintEngine>"
                COMMENT "Running windeployqt"
        )
    endif ()
endif ()

# 暴露 src 作为私有头文件根目录，便于使用相对清晰的 include 路径。
target_include_directories(LoomVisionBlueprintEngine PRIVATE src)
