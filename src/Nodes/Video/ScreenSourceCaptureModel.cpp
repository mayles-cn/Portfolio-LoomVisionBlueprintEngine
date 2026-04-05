#include "ScreenSourceCaptureModel.h"

#include <algorithm>

#include <QtCore/QJsonObject>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#endif

namespace {
#ifdef _WIN32

struct DxgiCaptureContext {
    Microsoft::WRL::ComPtr<ID3D11Device> device;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
    Microsoft::WRL::ComPtr<IDXGIOutputDuplication> duplication;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> stagingTexture;
    int width = 0;
    int height = 0;

    bool ensureInitialized()
    {
        if (duplication) {
            return true;
        }

        UINT creationFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;
        HRESULT hr = D3D11CreateDevice(nullptr,
                                       D3D_DRIVER_TYPE_HARDWARE,
                                       nullptr,
                                       creationFlags,
                                       &featureLevel,
                                       1,
                                       D3D11_SDK_VERSION,
                                       device.GetAddressOf(),
                                       nullptr,
                                       context.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        Microsoft::WRL::ComPtr<IDXGIDevice> dxgiDevice;
        hr = device.As(&dxgiDevice);
        if (FAILED(hr)) {
            return false;
        }

        Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
        hr = dxgiDevice->GetAdapter(adapter.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        Microsoft::WRL::ComPtr<IDXGIOutput> output;
        hr = adapter->EnumOutputs(0, output.GetAddressOf());
        if (FAILED(hr)) {
            return false;
        }

        Microsoft::WRL::ComPtr<IDXGIOutput1> output1;
        hr = output.As(&output1);
        if (FAILED(hr)) {
            return false;
        }

        hr = output1->DuplicateOutput(device.Get(), duplication.GetAddressOf());
        return SUCCEEDED(hr);
    }

    bool capture(QImage& image)
    {
        if (!ensureInitialized()) {
            return false;
        }

        DXGI_OUTDUPL_FRAME_INFO frameInfo{};
        Microsoft::WRL::ComPtr<IDXGIResource> resource;

        HRESULT hr = duplication->AcquireNextFrame(100, &frameInfo, resource.GetAddressOf());
        if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
            return false;
        }
        if (FAILED(hr)) {
            duplication.Reset();
            return false;
        }

        bool success = false;

        Microsoft::WRL::ComPtr<ID3D11Texture2D> frameTexture;
        hr = resource.As(&frameTexture);
        if (SUCCEEDED(hr)) {
            D3D11_TEXTURE2D_DESC frameDesc{};
            frameTexture->GetDesc(&frameDesc);

            if (!stagingTexture || width != static_cast<int>(frameDesc.Width)
                || height != static_cast<int>(frameDesc.Height)) {
                D3D11_TEXTURE2D_DESC stagingDesc{};
                stagingDesc.Width = frameDesc.Width;
                stagingDesc.Height = frameDesc.Height;
                stagingDesc.MipLevels = 1;
                stagingDesc.ArraySize = 1;
                stagingDesc.Format = frameDesc.Format;
                stagingDesc.SampleDesc.Count = 1;
                stagingDesc.Usage = D3D11_USAGE_STAGING;
                stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;

                hr = device->CreateTexture2D(&stagingDesc, nullptr, stagingTexture.ReleaseAndGetAddressOf());
                if (SUCCEEDED(hr)) {
                    width = static_cast<int>(stagingDesc.Width);
                    height = static_cast<int>(stagingDesc.Height);
                }
            }

            if (stagingTexture) {
                context->CopyResource(stagingTexture.Get(), frameTexture.Get());

                D3D11_MAPPED_SUBRESOURCE mapped{};
                hr = context->Map(stagingTexture.Get(), 0, D3D11_MAP_READ, 0, &mapped);
                if (SUCCEEDED(hr)) {
                    QImage captured(width, height, QImage::Format_ARGB32);
                    for (int y = 0; y < height; ++y) {
                        const auto* srcRow = static_cast<const uchar*>(mapped.pData) + y * mapped.RowPitch;
                        auto* dstRow = captured.scanLine(y);
                        std::memcpy(dstRow, srcRow, static_cast<size_t>(width) * 4);
                    }
                    context->Unmap(stagingTexture.Get(), 0);
                    image = captured;
                    success = !image.isNull();
                }
            }
        }

        duplication->ReleaseFrame();
        return success;
    }
};

DxgiCaptureContext& captureContext()
{
    static DxgiCaptureContext context;
    return context;
}
#endif
} // namespace

ScreenSourceCaptureModel::ScreenSourceCaptureModel()
{
    connect(&m_timer, &QTimer::timeout, this, &ScreenSourceCaptureModel::captureSingleFrame);
}

ScreenSourceCaptureModel::~ScreenSourceCaptureModel() = default;

unsigned int ScreenSourceCaptureModel::nPorts(const QtNodes::PortType portType) const
{
    return portType == QtNodes::PortType::Out ? 1U : 0U;
}

QtNodes::NodeDataType ScreenSourceCaptureModel::dataType(QtNodes::PortType, QtNodes::PortIndex) const
{
    return ImageData().type();
}

std::shared_ptr<QtNodes::NodeData> ScreenSourceCaptureModel::outData(QtNodes::PortIndex)
{
    return m_outImageData;
}

QWidget* ScreenSourceCaptureModel::embeddedWidget()
{
    if (m_widget) {
        return m_widget;
    }

    m_widget = new QWidget();
    auto* root = new QVBoxLayout(m_widget);

    auto* rowControl = new QHBoxLayout();
    m_captureButton = new QPushButton(QStringLiteral("抓取一帧"), m_widget);
    m_startStopButton = new QPushButton(QStringLiteral("开始连续抓取"), m_widget);
    rowControl->addWidget(m_captureButton);
    rowControl->addWidget(m_startStopButton);
    root->addLayout(rowControl);

    auto* fpsLayout = new QHBoxLayout();
    fpsLayout->addWidget(new QLabel(QStringLiteral("帧率(FPS)"), m_widget));
    m_fpsSpin = new QSpinBox(m_widget);
    m_fpsSpin->setRange(1, 240);
    m_fpsSpin->setValue(30);
    fpsLayout->addWidget(m_fpsSpin);
    root->addLayout(fpsLayout);

    auto* regionLayout = new QGridLayout();
    regionLayout->addWidget(new QLabel(QStringLiteral("区域X"), m_widget), 0, 0);
    m_xSpin = new QSpinBox(m_widget);
    m_xSpin->setRange(0, 16384);
    regionLayout->addWidget(m_xSpin, 0, 1);

    regionLayout->addWidget(new QLabel(QStringLiteral("区域Y"), m_widget), 1, 0);
    m_ySpin = new QSpinBox(m_widget);
    m_ySpin->setRange(0, 16384);
    regionLayout->addWidget(m_ySpin, 1, 1);

    regionLayout->addWidget(new QLabel(QStringLiteral("区域宽(0=全宽)"), m_widget), 2, 0);
    m_widthSpin = new QSpinBox(m_widget);
    m_widthSpin->setRange(0, 16384);
    m_widthSpin->setValue(0);
    regionLayout->addWidget(m_widthSpin, 2, 1);

    regionLayout->addWidget(new QLabel(QStringLiteral("区域高(0=全高)"), m_widget), 3, 0);
    m_heightSpin = new QSpinBox(m_widget);
    m_heightSpin->setRange(0, 16384);
    m_heightSpin->setValue(0);
    regionLayout->addWidget(m_heightSpin, 3, 1);

    root->addLayout(regionLayout);

    m_statusLabel = new QLabel(QStringLiteral("等待抓取"), m_widget);
    m_statusLabel->setWordWrap(true);
    root->addWidget(m_statusLabel);

    m_previewLabel = new QLabel(QStringLiteral("无画面"), m_widget);
    m_previewLabel->setMinimumSize(220, 140);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    root->addWidget(m_previewLabel);

    connect(m_captureButton, &QPushButton::clicked, this, &ScreenSourceCaptureModel::captureSingleFrame);
    connect(m_startStopButton, &QPushButton::clicked, this, &ScreenSourceCaptureModel::toggleCapture);
    connect(m_fpsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this,
            &ScreenSourceCaptureModel::onFrameRateChanged);

    return m_widget;
}

QJsonObject ScreenSourceCaptureModel::save() const
{
    QJsonObject json = NodeDelegateModel::save();
    json["fps"] = m_fpsSpin ? m_fpsSpin->value() : 30;
    json["x"] = m_xSpin ? m_xSpin->value() : 0;
    json["y"] = m_ySpin ? m_ySpin->value() : 0;
    json["width"] = m_widthSpin ? m_widthSpin->value() : 0;
    json["height"] = m_heightSpin ? m_heightSpin->value() : 0;
    return json;
}

void ScreenSourceCaptureModel::load(const QJsonObject& json)
{
    if (!embeddedWidget()) {
        return;
    }

    m_fpsSpin->setValue(std::clamp(json.value("fps").toInt(30), 1, 240));
    m_xSpin->setValue(std::max(0, json.value("x").toInt(0)));
    m_ySpin->setValue(std::max(0, json.value("y").toInt(0)));
    m_widthSpin->setValue(std::max(0, json.value("width").toInt(0)));
    m_heightSpin->setValue(std::max(0, json.value("height").toInt(0)));
    onFrameRateChanged(m_fpsSpin->value());
}

void ScreenSourceCaptureModel::captureSingleFrame()
{
    captureFrameToOutput();
}

void ScreenSourceCaptureModel::toggleCapture()
{
    if (m_timer.isActive()) {
        m_timer.stop();
        if (m_startStopButton) {
            m_startStopButton->setText(QStringLiteral("开始连续抓取"));
        }
        return;
    }

    onFrameRateChanged(m_fpsSpin ? m_fpsSpin->value() : 30);
    m_timer.start();
    if (m_startStopButton) {
        m_startStopButton->setText(QStringLiteral("停止连续抓取"));
    }
    captureFrameToOutput();
}

void ScreenSourceCaptureModel::onFrameRateChanged(const int value)
{
    const int safeFps = std::max(1, value);
    m_timer.setInterval(1000 / safeFps);
}

bool ScreenSourceCaptureModel::captureFrameToOutput()
{
#ifdef _WIN32
    QImage fullFrame;
    if (!captureContext().capture(fullFrame) || fullFrame.isNull()) {
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("DXGI 抓取失败，请确认系统支持桌面复制接口"));
        }
        return false;
    }

    const QRect captureRect = buildCaptureRect(fullFrame.size());
    const QImage output = fullFrame.copy(captureRect);

    if (output.isNull()) {
        if (m_statusLabel) {
            m_statusLabel->setText(QStringLiteral("区域无效，未输出画面"));
        }
        return false;
    }

    m_outImageData = std::make_shared<ImageData>(output);
    updatePreview(output);
    if (m_statusLabel) {
        m_statusLabel->setText(
            QStringLiteral("输出区域: x=%1, y=%2, w=%3, h=%4")
                .arg(captureRect.x())
                .arg(captureRect.y())
                .arg(captureRect.width())
                .arg(captureRect.height()));
    }
    emit dataUpdated(0);
    return true;
#else
    if (m_statusLabel) {
        m_statusLabel->setText(QStringLiteral("当前平台未启用 DXGI 抓取"));
    }
    return false;
#endif
}

void ScreenSourceCaptureModel::updatePreview(const QImage& image)
{
    if (!m_previewLabel || image.isNull()) {
        return;
    }

    m_previewLabel->setPixmap(QPixmap::fromImage(image).scaled(m_previewLabel->size(),
                                                                Qt::KeepAspectRatio,
                                                                Qt::SmoothTransformation));
}

QRect ScreenSourceCaptureModel::buildCaptureRect(const QSize& fullSize) const
{
    const int maxWidth = fullSize.width();
    const int maxHeight = fullSize.height();

    int x = std::clamp(m_xSpin ? m_xSpin->value() : 0, 0, std::max(0, maxWidth - 1));
    int y = std::clamp(m_ySpin ? m_ySpin->value() : 0, 0, std::max(0, maxHeight - 1));

    int width = m_widthSpin ? m_widthSpin->value() : 0;
    int height = m_heightSpin ? m_heightSpin->value() : 0;

    if (width <= 0) {
        width = maxWidth - x;
    }
    if (height <= 0) {
        height = maxHeight - y;
    }

    width = std::clamp(width, 1, std::max(1, maxWidth - x));
    height = std::clamp(height, 1, std::max(1, maxHeight - y));

    return QRect(x, y, width, height);
}
