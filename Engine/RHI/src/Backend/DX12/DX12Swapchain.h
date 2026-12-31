//
// Created by alan on 08/08/2026.
//

#ifndef DERANGED_RHI_DX12SWAPCHAIN_H
#define DERANGED_RHI_DX12SWAPCHAIN_H

#include "RHI/Swapchain.h"
#include <dxgi1_4.h>
#include "Backend/DX12/DX12Fence.h"
#include "Backend/DX12/DX12Resource.h"
#include <array>
#include "Backend/DX12/DX12CommandQueue.h"

namespace dx {

class DX12Device;

class DX12Swapchain : public Swapchain {
    static constexpr uint32_t FRAMES_IN_FLIGHT = 3;

public:
    DX12Swapchain(const SwapchainDesc& desc, DX12Device* device, DX12CommandQueue* queue);
    ~DX12Swapchain() override;

    void Resize(uint32_t width, uint32_t height) override;
    bool IsValid() override;

    Texture* GetCurrentBackBuffer() override;

    void Present() override;

private:
    void UpdateSwapchainImages();

    void CreateSwapchain(const SwapchainDesc& desc);
    void CreateFence();

    void DestroySwapchain();
    void DestroyFence();

    DX12Device* m_Device = nullptr;
    DX12CommandQueue* m_Queue = nullptr;

    bool m_IsValid = true;
    uint32_t m_CurrentWidth = 0;
    uint32_t m_CurrentHeight = 0;

    IDXGISwapChain3* m_SwapChain = nullptr;
    std::array<DX12Texture*, FRAMES_IN_FLIGHT> m_Textures;

    DX12Fence* m_Fence = nullptr;
    uint64_t m_FenceValue = 0;
    std::array<uint64_t, FRAMES_IN_FLIGHT> m_FrameFenceValues;

    uint64_t m_CurrentFrame = 0;
    uint64_t m_CurrentImage = 0;

};

} // dx

#endif //DERANGED_RHI_DX12SWAPCHAIN_H
