//
// Created by alan on 08/08/2026.
//

#include "Backend/Vulkan/VulkanSwapchain.h"
#include "Backend/Vulkan/VulkanDevice.h"
#include "Backend/Vulkan/VulkanDebug.h"
#include <vector>

namespace vk {

VulkanSwapchain::VulkanSwapchain(const SwapchainDesc& desc, VulkanCommandQueue* queue, VulkanDevice* device) :
    m_Device(device), m_Queue(queue), m_Desc(desc), m_CurrentWidth(desc.Window.Width),
    m_CurrentHeight(desc.Window.Height) {
    VulkanDebug::Assert(device, "Device cannot be nullptr");
    VulkanDebug::Assert(queue, "Queue cannot be nullptr");

    CreateSurface();
    CheckQueueSupport();
    CreateSwapchain();
    CreateSync();
    CreateFence();

    m_Fence->Wait(m_FrameFenceValues[m_CurrentFrame]);

    AcquireImage();
}

VulkanSwapchain::~VulkanSwapchain() {
    m_Queue->WaitIdle();
    DestroyFence();
    DestroySync();
    DestroySwapchain();
    DestroySurface();
}

void VulkanSwapchain::Resize(uint32_t width, uint32_t height) {
    m_IsValid = width > 0 && height > 0;
    if (!m_IsValid) {
        VulkanDebug::LogInfo("Swapchain width or height less then 1, means its no longer valid for use");
        return;
    }

    if (m_CurrentWidth != width || m_CurrentHeight != height) {
        m_CurrentWidth = width;
        m_CurrentHeight = height;

        m_Queue->WaitIdle();
        DestroySync();
        DestroySwapchain();
        CreateSwapchain();
        CreateSync();
        AcquireImage();
    }
}

bool VulkanSwapchain::IsValid() {
    return m_IsValid;
}

Texture* VulkanSwapchain::GetCurrentBackBuffer() {
    return m_IsValid ? m_Textures[m_ImageIndex] : nullptr;
}

void VulkanSwapchain::Present() {
    if (!m_IsValid) return;

    m_FrameFenceValues[m_CurrentFrame] = ++m_FenceValue;

    m_Queue->AddSignalSemaphore(m_RenderSemaphores[m_ImageIndex]);
    m_Queue->Signal(m_Fence, m_FenceValue);
    m_Queue->Flush();

    VkPresentInfoKHR presentInfo = {
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &m_RenderSemaphores[m_ImageIndex],
        .swapchainCount = 1,
        .pSwapchains = &m_SwapChain,
        .pImageIndices = &m_ImageIndex
    };
    VulkanDebug::CheckVkResult(vkQueuePresentKHR(m_Queue->GetVkQueue(), &presentInfo));

    m_CurrentFrame = (m_CurrentFrame + 1) % FRAMES_IN_FLIGHT;
    m_Fence->Wait(m_FrameFenceValues[m_CurrentFrame]);

    AcquireImage();
}

void VulkanSwapchain::AcquireImage() {
    VulkanDebug::CheckVkResult(
        vkAcquireNextImageKHR(m_Device->GetVkDevice(), m_SwapChain,
        UINT64_MAX, m_AcquireSemaphores[m_CurrentFrame], nullptr, &m_ImageIndex));

    m_Queue->AddWaitSemaphore(m_AcquireSemaphores[m_CurrentFrame]);
}

void VulkanSwapchain::UpdateSwapchainImages() {
    uint32_t imageCount;
    std::vector<VkImage> swapchainImages;

    VulkanDebug::CheckVkResult(
        vkGetSwapchainImagesKHR(m_Device->GetVkDevice(), m_SwapChain, &imageCount, nullptr));

    swapchainImages.resize(imageCount);

    VulkanDebug::CheckVkResult(
        vkGetSwapchainImagesKHR(m_Device->GetVkDevice(), m_SwapChain, &imageCount, swapchainImages.data()));

    m_Textures.resize(imageCount);
    for (int i = 0; i < imageCount; i++) {
        TextureDesc desc = {
            .Width = m_CurrentWidth,
            .Height = m_CurrentHeight,
            .MipLevels = 1,
            .ArrayLayers = 1,
            .Samples = 1,
            .Format = TextureFormat::B8G8R8A8_UNORM,
            .BindFlags = TEXTURE_BIND_RENDER_TARGET || TEXTURE_BIND_TRANSFER_DST
        };
        VulkanDebug::Assert(swapchainImages[i], "Swapchain image is nullptr");
        m_Textures[i] = new VulkanTexture(desc, m_Device, swapchainImages[i]);
    }
}

void VulkanSwapchain::CheckQueueSupport() {
    VkBool32 support;
    VulkanDebug::CheckVkResult(vkGetPhysicalDeviceSurfaceSupportKHR(m_Device->GetVkPhysicalDevice(),
        m_Queue->GetQueueFamilyIndex(), m_Surface, &support));
    VulkanDebug::Assert(support, "Queue dont support this Surface");
}

void VulkanSwapchain::CreateSurface() {
#ifdef _WIN32
    VkWin32SurfaceCreateInfoKHR createInfo = {
        .sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
        .hinstance = static_cast<HINSTANCE>(m_Desc.Window.Instance),
        .hwnd = static_cast<HWND>(m_Desc.Window.Window)
    };
    VulkanDebug::CheckVkResult(
        vkCreateWin32SurfaceKHR(m_Device->GetVkInstance(), &createInfo, nullptr, &m_Surface));
    VulkanDebug::Assert(m_Surface, "Failed to create Surface");
#else
    if (m_Device->GetDesc().WindowProtocol == DisplayServerProtocol::DISPLAY_SERVER_PROTOCOL_WAYLAND) {
        VkWaylandSurfaceCreateInfoKHR waylandCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR,
            .display = static_cast<wl_display*>(m_Desc.Window.Wayland.Display),
            .surface = static_cast<wl_surface*>(m_Desc.Window.Wayland.Surface)
        };
        VulkanDebug::CheckVkResult(
            vkCreateWaylandSurfaceKHR(m_Device->GetVkInstance(), &waylandCreateInfo, nullptr, &m_Surface));
        VulkanDebug::Assert(m_Surface, "Failed to create Surface");
    } else {
        VkXcbSurfaceCreateInfoKHR xcbCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_XCB_SURFACE_CREATE_INFO_KHR,
            .connection = static_cast<xcb_connection_t*>(m_Desc.Window.Xcb.Connection),
            .window = m_Desc.Window.Xcb.Window
        };
        VulkanDebug::CheckVkResult(
            vkCreateXcbSurfaceKHR(m_Device->GetVkInstance(), &xcbCreateInfo, nullptr, &m_Surface));
        VulkanDebug::Assert(m_Surface, "Failed to create Surface");
    }
#endif
}

void VulkanSwapchain::CreateSwapchain() {
    VulkanDebug::Assert(m_CurrentWidth > 0 || m_CurrentHeight > 0, "Swapchain width or height less then 1");

    VkSurfaceCapabilitiesKHR surfaceCapabilities;
    VulkanDebug::CheckVkResult(
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_Device->GetVkPhysicalDevice(), m_Surface, &surfaceCapabilities));

    uint32_t surfaceFormatCount;
    std::vector<VkSurfaceFormatKHR> surfaceFormats;

    VulkanDebug::CheckVkResult(
        vkGetPhysicalDeviceSurfaceFormatsKHR(m_Device->GetVkPhysicalDevice(), m_Surface, &surfaceFormatCount, nullptr));

    surfaceFormats.resize(surfaceFormatCount);

    VulkanDebug::CheckVkResult(
        vkGetPhysicalDeviceSurfaceFormatsKHR(m_Device->GetVkPhysicalDevice(), m_Surface,
            &surfaceFormatCount, surfaceFormats.data()));

    int surfaceFormatIndex = -1;
    for (int i = 0; i < surfaceFormatCount; i++) {
        if (surfaceFormats[i].format == VK_FORMAT_B8G8R8A8_UNORM) {
            surfaceFormatIndex = i;
        }
    }
    VulkanDebug::Assert(surfaceFormatIndex >= 0, "No suitable Swapchain surface format found");

    VkSwapchainCreateInfoKHR swapchainCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = m_Surface,
        .minImageCount = surfaceCapabilities.minImageCount,
        .imageFormat = surfaceFormats[surfaceFormatIndex].format,
        .imageColorSpace = surfaceFormats[surfaceFormatIndex].colorSpace,
        .imageExtent = { m_CurrentWidth, m_CurrentHeight },
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .preTransform = surfaceCapabilities.currentTransform,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = VK_PRESENT_MODE_FIFO_KHR,
        .clipped = true
    };

    VulkanDebug::CheckVkResult(
        vkCreateSwapchainKHR(m_Device->GetVkDevice(), &swapchainCreateInfo, nullptr, &m_SwapChain));
    VulkanDebug::Assert(m_SwapChain, "Failed to create Swapchain");

    UpdateSwapchainImages();
}

void VulkanSwapchain::CreateSync() {
    VkSemaphoreCreateInfo semaphoreCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO
    };
    m_AcquireSemaphores.resize(FRAMES_IN_FLIGHT);
    for (size_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
        VulkanDebug::CheckVkResult(
            vkCreateSemaphore(m_Device->GetVkDevice(), &semaphoreCreateInfo, nullptr, &m_AcquireSemaphores[i]));
        VulkanDebug::Assert(m_AcquireSemaphores[i], "Failed to create AcquireSemaphore");
    }
    m_RenderSemaphores.resize(m_Textures.size());
    for (size_t i = 0; i < m_RenderSemaphores.size(); i++) {
        VulkanDebug::CheckVkResult(
            vkCreateSemaphore(m_Device->GetVkDevice(), &semaphoreCreateInfo, nullptr, &m_RenderSemaphores[i]));
        VulkanDebug::Assert(m_RenderSemaphores[i], "Failed to create RenderSemaphore");
    }
}

void VulkanSwapchain::CreateFence() {
    m_Fence = new VulkanFence(m_Device);
    m_FrameFenceValues.resize(FRAMES_IN_FLIGHT);
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
        m_FrameFenceValues[i] = 0;
    }
}

void VulkanSwapchain::DestroySurface() {
    if (m_Surface) {
        vkDestroySurfaceKHR(m_Device->GetVkInstance(), m_Surface, nullptr);
    }
}

void VulkanSwapchain::DestroySwapchain() {
    for (auto texture : m_Textures) {
        delete texture;
    }
    if (m_SwapChain) {
        vkDestroySwapchainKHR(m_Device->GetVkDevice(), m_SwapChain, nullptr);
    }
}

void VulkanSwapchain::DestroySync() {
    for (size_t i = 0; i < m_AcquireSemaphores.size(); i++) {
        vkDestroySemaphore(m_Device->GetVkDevice(), m_AcquireSemaphores[i], nullptr);
    }
    for (size_t i = 0; i < m_RenderSemaphores.size(); i++) {
        vkDestroySemaphore(m_Device->GetVkDevice(), m_RenderSemaphores[i], nullptr);
    }
}

void VulkanSwapchain::DestroyFence() {
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
        m_FrameFenceValues[i] = 0;
    }
    m_FenceValue = 0;
    if (m_Fence) {
        delete m_Fence;
    }
}

} // vk