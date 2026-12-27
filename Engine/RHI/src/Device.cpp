//
// Created by alan on 08/08/2026.
//

#include "../include/RHI/Device.h"

#include "Backend/Vulkan/VulkanDevice.h"
#ifdef _WIN32
    #include "Backend/DX12/DX12Device.h"
#endif

Device* Device::Create(DeviceDesc desc) {
#ifdef _WIN32
    switch (desc.Backend) {
        case RenderingBackend::Dx12:
            return new dx::DX12Device(desc);
        case RenderingBackend::Vulkan:
            return new vk::VulkanDevice(desc);
    }
#else
    return new vk::VulkanDevice(desc);
#endif
}
