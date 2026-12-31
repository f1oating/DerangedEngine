//
// Created by alan on 08/08/2026.
//

#include "Backend/DX12/DX12Swapchain.h"
#include "Backend/DX12/DX12Device.h"
#include "Backend/DX12/DX12Debug.h"
#include <algorithm>

namespace dx {

DX12Swapchain::DX12Swapchain(const SwapchainDesc& desc, DX12Device* device, DX12CommandQueue* queue) :
    m_Device(device), m_Queue(queue) {
    DX12Debug::Assert(device, "Device cannot be nullptr");
    DX12Debug::Assert(queue, "Queue cannot be nullptr");

    CreateSwapchain(desc);
    CreateFence();
}

DX12Swapchain::~DX12Swapchain() {
    m_Queue->WaitIdle();

    DestroyFence();
    DestroySwapchain();
}

void DX12Swapchain::Resize(uint32_t width, uint32_t height) {
    m_IsValid = width > 0 && height > 0;
    if (!m_IsValid) {
        DX12Debug::LogInfo("Swapchain width or height less then 1, means its no longer valid for use");
        return;
    }

    if (m_CurrentWidth != width || m_CurrentHeight != height) {
        m_CurrentWidth = width;
        m_CurrentHeight = height;

        m_Queue->WaitIdle();
        for (int i = 0; i < FRAMES_IN_FLIGHT; i++) {
            delete m_Textures[i];
        }

        DX12Debug::CheckHRESULT(
            m_SwapChain->ResizeBuffers(FRAMES_IN_FLIGHT, m_CurrentWidth, m_CurrentHeight, DXGI_FORMAT_B8G8R8A8_UNORM, 0));

        UpdateSwapchainImages();
    }
}

bool DX12Swapchain::IsValid() {
    return m_IsValid;
}

Texture* DX12Swapchain::GetCurrentBackBuffer() {
    return m_IsValid ? m_Textures[m_CurrentImage] : nullptr;
}

void DX12Swapchain::Present() {
    if (!m_IsValid) return;

    m_FrameFenceValues[m_CurrentFrame] = ++m_FenceValue;
    m_Queue->Signal(m_Fence, m_FrameFenceValues[m_CurrentFrame]);
    m_Queue->Flush();

    DX12Debug::CheckHRESULT(m_SwapChain->Present(1, 0));

    m_CurrentFrame = (m_CurrentFrame + 1) % FRAMES_IN_FLIGHT;
    m_CurrentImage = m_SwapChain->GetCurrentBackBufferIndex();

    m_Fence->Wait(m_FrameFenceValues[m_CurrentFrame]);
}

void DX12Swapchain::UpdateSwapchainImages() {
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) {
        ID3D12Resource* resource = nullptr;
        DX12Debug::CheckHRESULT(m_SwapChain->GetBuffer(i, IID_PPV_ARGS(&resource)));
        TextureDesc textureDesc = {
            .Width = m_CurrentWidth,
            .Height = m_CurrentHeight,
            .MipLevels = 1,
            .ArrayLayers = 1,
            .Samples = 1,
            .Format = TextureFormat::B8G8R8A8_UNORM,
            .BindFlags = TEXTURE_BIND_RENDER_TARGET | TEXTURE_BIND_TRANSFER_DST
        };
        DX12Debug::Assert(resource, "Swapchain image is nullptr");
        m_Textures[i] = new DX12Texture(textureDesc, resource, m_Device);
    }
    m_CurrentImage = m_SwapChain->GetCurrentBackBufferIndex();
}

void DX12Swapchain::CreateSwapchain(const SwapchainDesc& desc) {
    DX12Debug::Assert(desc.Window.Width > 0 || desc.Window.Height > 0, "Swapchain width or height less then 1");

    m_CurrentWidth = desc.Window.Width;
    m_CurrentHeight = desc.Window.Height;

    DXGI_MODE_DESC bufferMode = {
        .Width = m_CurrentWidth,
        .Height = m_CurrentHeight,
        .Format = DXGI_FORMAT_B8G8R8A8_UNORM,
    };

    DXGI_SAMPLE_DESC sampleDesc = {
        .Count = 1,
        .Quality = 0,
    };

    DXGI_SWAP_CHAIN_DESC swapChainDesc = {
        .BufferDesc = bufferMode,
        .SampleDesc = sampleDesc,
        .BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT,
        .BufferCount = FRAMES_IN_FLIGHT,
        .OutputWindow = static_cast<HWND>(desc.Window.Window),
        .Windowed = true,
        .SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD
    };

    IDXGISwapChain* tempSwapChain = nullptr;
    DX12Debug::CheckHRESULT(
        m_Device->GetDXGIFactory()->CreateSwapChain(m_Queue->GetDX12CommandQueue(), &swapChainDesc, &tempSwapChain));

    m_SwapChain = static_cast<IDXGISwapChain3*>(tempSwapChain);
    DX12Debug::Assert(m_SwapChain, "Failed to create Swapchain");

    UpdateSwapchainImages();
}

void DX12Swapchain::CreateFence() {
    m_Fence = new DX12Fence(m_Device);
    for (int i = 0; i < FRAMES_IN_FLIGHT; i++) {
        m_FrameFenceValues[i] = 0;
    }
}

void DX12Swapchain::DestroySwapchain() {
    if (m_SwapChain) {
        for (int i = 0; i < m_Textures.size(); i++) {
            delete m_Textures[i];
        }
        m_SwapChain->Release();
    }
}

void DX12Swapchain::DestroyFence() {
    if (m_Fence) {
        delete m_Fence;
    }
}

} // dx