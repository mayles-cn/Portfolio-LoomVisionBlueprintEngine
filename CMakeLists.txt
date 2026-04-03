cmake_minimum_required(VERSION 3.16)
project(OpenCVNodeEditor)

set(CMAKE_CXX_STANDARD 17)

# Single-config generators (Ninja/Makefiles) default to Release.
if (NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif ()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Release")

# Allow configuring through environment variables without presets.
if (NOT DEFINED Qt6_DIR AND DEFINED ENV{Qt6_DIR} AND NOT "$ENV{Qt6_DIR}" STREQUAL "")
    set(Qt6_DIR "$ENV{Qt6_DIR}" CACHE PATH "Path to Qt6Config.cmake directory")
endif ()
if (NOT DEFINED OpenCV_DIR AND DEFINED ENV{OpenCV_DIR} AND NOT "$ENV{OpenCV_DIR}" STREQUAL "")
    set(OpenCV_DIR "$ENV{OpenCV_DIR}" CACHE PATH "Path to OpenCVConfig.cmake directory")
endif ()

find_package(Qt6 COMPONENTS Widgets Gui Concurrent Multimedia Network REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

#find opencv
find_package(OpenCV CONFIG REQUIRED)

add_subdirectory(3rdparty/nodeeditor)

add_executable(ComputerVisionBlueprint
        resources/images/images.qrc
        src/main.cpp
        #src/Nodes/OpenCV/FacialDetectorModel.cpp
        #src/Nodes/OpenCV/FacialDetectorModel.h
        #src/Nodes/OpenCV/RectangleForm.ui
        #src/Nodes/OpenCV/RectangleModel.cpp
        #src/Nodes/OpenCV/RectangleModel.h
        src/CustomWidget/CheckBoxReadOnly.cpp
        src/CustomWidget/CheckBoxReadOnly.h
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
        src/Nodes/Data/VariantData.h
        src/Nodes/Images/DrawLinesForm.ui
        src/Nodes/Images/DrawLinesModel.cpp
        src/Nodes/Images/DrawLinesModel.h
        src/Nodes/Images/DrawRectsForm.ui
        src/Nodes/Images/DrawRectsModel.cpp
        src/Nodes/Images/DrawRectsModel.h
        src/Nodes/Images/ImageInfoForm.ui
        src/Nodes/Images/ImageInfoModel.cpp
        src/Nodes/Images/ImageInfoModel.h
        src/Nodes/Images/ImageLoaderModel.cpp
        src/Nodes/Images/ImageLoaderModel.hpp
        src/Nodes/Images/ImageShowModel.cpp
        src/Nodes/Images/ImageShowModel.hpp
        src/Nodes/NodesInclude.cpp
        src/Nodes/NodesInclude.h
        src/Nodes/OpenCV/BlurForm.ui
        src/Nodes/OpenCV/BlurModel.cpp
        src/Nodes/OpenCV/BlurModel.h
        src/Nodes/OpenCV/CannyForm.ui
        src/Nodes/OpenCV/CannyModel.cpp
        src/Nodes/OpenCV/CannyModel.h
        src/Nodes/OpenCV/CascadeClassifierForm.ui
        src/Nodes/OpenCV/CascadeClassifierModel.cpp
        src/Nodes/OpenCV/CascadeClassifierModel.h
        src/Nodes/OpenCV/ColorCVModel.cpp
        src/Nodes/OpenCV/ColorCVModel.h
        src/Nodes/OpenCV/DetectMultiScaleModel.cpp
        src/Nodes/OpenCV/DetectMultiScaleModel.h
        src/Nodes/OpenCV/EqualizeHistModel.cpp
        src/Nodes/OpenCV/EqualizeHistModel.h
        src/Nodes/OpenCV/GaussianBlurForm.ui
        src/Nodes/OpenCV/GaussianBlurModel.cpp
        src/Nodes/OpenCV/GaussianBlurModel.h
        src/Nodes/OpenCV/HoughLinesPModel.cpp
        src/Nodes/OpenCV/HoughLinesPModel.h
        src/Nodes/OpenCV/HoughLinesPForm.ui
        src/Nodes/Variables/FileVarForm.ui
        src/Nodes/Variables/FileVarModel.cpp
        src/Nodes/Variables/FileVarModel.h
        src/Nodes/Variables/SizeVarForm.ui
        src/Nodes/Variables/SizeVarModel.cpp
        src/Nodes/Variables/SizeVarModel.h
        src/Widgets/MainWindow.cpp
        src/Widgets/MainWindow.h
        src/Widgets/MainWindow.ui
        src/Nodes/Variables/RectVarModel.cpp
        src/Nodes/Variables/RectVarModel.h
        src/Nodes/Data/PointData.h
        src/Nodes/Data/RectData.h
        src/Nodes/Images/ConvertImageToModel.cpp
        src/Nodes/Images/ConvertImageToModel.h
        src/Nodes/Images/ConvertImageToForm.ui
        src/Nodes/Images/ScaleImageModel.cpp
        src/Nodes/Images/ScaleImageModel.h
        src/Nodes/Images/ScaleImageForm.ui
        src/Nodes/DataOperations/ScaleRects.cpp
        src/Nodes/DataOperations/ScaleRects.h
        src/Nodes/Variables/RectModel.cpp
        src/Nodes/Variables/RectModel.h
        src/Nodes/Variables/RectForm.ui
        src/Nodes/Images/CutImageModel.cpp
        src/Nodes/Images/CutImageModel.h
        src/Nodes/Video/CameraModel.cpp
        src/Nodes/Video/CameraModel.h
        src/Nodes/Video/CameraForm.ui
        src/Nodes/Video/CaptureModel.cpp
        src/Nodes/Video/CaptureModel.h
        src/CustomWidget/DragableTreeOfNodes.cpp
        src/CustomWidget/DragableTreeOfNodes.h
        src/CustomWidget/DropGraphicsView.cpp
        src/CustomWidget/DropGraphicsView.h
        src/Nodes/OpenCV/PyrDown.cpp
        src/Nodes/OpenCV/PyrDown.h
        src/Nodes/OpenCV/PyrUp.cpp
        src/Nodes/OpenCV/PyrUp.h
        src/Nodes/Variables/FileFromUrlModel.cpp
        src/Nodes/Variables/FileFromUrlModel.h
        src/Nodes/Variables/FileFromUrlForm.ui
)

target_link_libraries(ComputerVisionBlueprint PRIVATE
        QtNodes::QtNodes
        ${OpenCV_LIBS}
        Qt6::Concurrent
        Qt6::Multimedia
        Qt6::Network
)

if (WIN32)
    # Keep the app in the same runtime directory as libQtNodes.dll.
    set_target_properties(ComputerVisionBlueprint PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )

    # Copy OpenCV runtime files next to the executable.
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
            add_custom_command(TARGET ComputerVisionBlueprint POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_directory "${OPENCV_BIN_DIR}" "$<TARGET_FILE_DIR:ComputerVisionBlueprint>"
                    COMMENT "Copying OpenCV runtime files"
            )
        endif ()
    endif ()

    # Deploy Qt runtime dependencies for running from Explorer/IDE directly.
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
        add_custom_command(TARGET ComputerVisionBlueprint POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}" --verbose 0 --no-translations "$<TARGET_FILE:ComputerVisionBlueprint>"
                COMMENT "Running windeployqt"
        )
    endif ()
endif ()

target_include_directories(ComputerVisionBlueprint PRIVATE src)
target_include_directories(ComputerVisionBlueprint PRIVATE 3rdparty/nodeeditor/src)
target_include_directories(ComputerVisionBlueprint PRIVATE 3rdparty/nodeeditor/include/QtNodes/internal)
