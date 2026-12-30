//
// Created by alan on 08/08/2026.
//

#ifndef DERANGED_RHI_VULKANSWAPCHAIN_H
#define DERANGED_RHI_VULKANSWAPCHAIN_H

#include <volk.h>
#include "RHI/Swapchain.h"
#include "Backend/Vulkan/VulkanCommandQueue.h"
#include "Backend/Vulkan/VulkanFence.h"
#include "Backend/Vulkan/VulkanResource.h"

namespace vk {

class VulkanDevice;

class VulkanSwapchain : public Swapchain {
    static constexpr uint32_t FRAMES_IN_FLIGHT = 3;

public:
    VulkanSwapchain(SwapchainDesc desc, VulkanCommandQueue* queue, VulkanDevice* device);
    ~VulkanSwapchain() override;

    void Resize() override;

    Texture* GetCurrentBackBuffer() override;
    SwapchainDesc GetDesc() override;

    void Present() override;

private:
    void AcquireImage();

    void CreateSurface();
    void CheckQueueSupport();
    void CreateSwapchain();
    void CreateSync();
    void CreateFence();

    void DestroySurface();
    void DestroySwapchain();
    void DestroySync();
    void DestroyFence();

    void Recreate();

    VulkanDevice* m_Device = nullptr;
    VulkanCommandQueue* m_Queue = nullptr;
    SwapchainDesc m_Desc;

    VkSurfaceKHR m_Surface = nullptr;
    VkSwapchainKHR m_SwapChain = nullptr;

    std::vector<VulkanTexture*> m_Textures;

    std::vector<VkSemaphore> m_AcquireSemaphores;
    std::vector<VkSemaphore> m_RenderSemaphores;

    VulkanFence* m_Fence = nullptr;
    uint64_t m_FenceValue = 0;
    std::vector<uint64_t> m_FrameFenceValues;

    uint64_t m_CurrentFrame = 0;
    uint32_t m_ImageIndex = 0;

};

} // vk

#endif //DERANGED_RHI_VULKANSWAPCHAIN_H
