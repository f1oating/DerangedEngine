//
// Created by alan on 29/12/2026.
//

#include "Backend/Vulkan/VulkanDebug.h"
#include <sstream>
#include <algorithm>

namespace vk {

void VulkanDebug::LogVkResult(VkResult result) {
    switch (result) {
        case VK_SUCCESS: LogInfo("Command successfully completed"); break;
        case VK_NOT_READY: LogInfo("A fence or query has not yet completed (VK_NOT_READY)"); break;
        case VK_TIMEOUT: LogInfo("A wait operation has not completed \
                                            in the specified time (VK_TIMEOUT)"); break;
        case VK_EVENT_SET: LogInfo("An event is signaled (VK_EVENT_SET)"); break;
        case VK_EVENT_RESET: LogInfo("An event is unsignaled (VK_EVENT_RESET)"); break;
        case VK_INCOMPLETE: LogInfo("A return array was too small for the result (VK_INCOMPLETE)"); break;

        case VK_ERROR_OUT_OF_HOST_MEMORY: LogError(
                "A host memory allocation has failed (VK_ERROR_OUT_OF_HOST_MEMORY)"
            ); break;
        case VK_ERROR_OUT_OF_DEVICE_MEMORY: LogError(
                "A device memory allocation has failed (VK_ERROR_OUT_OF_DEVICE_MEMORY)"
            ); break;
        case VK_ERROR_INITIALIZATION_FAILED: LogError(
                "Initialization of an object could not be completed for \
                implementation-specific reasons (VK_ERROR_INITIALIZATION_FAILED)"
            ); break;
        case VK_ERROR_DEVICE_LOST: LogError(
                "The logical or physical device has been lost (VK_ERROR_DEVICE_LOST)"
            ); break;
        case VK_ERROR_MEMORY_MAP_FAILED: LogError(
                "Mapping of a memory object has failed (VK_ERROR_MEMORY_MAP_FAILED)"
            ); break;
        case VK_ERROR_LAYER_NOT_PRESENT: LogError(
                "A requested layer is not present or could not be loaded (VK_ERROR_LAYER_NOT_PRESENT)"
            ); break;
        case VK_ERROR_EXTENSION_NOT_PRESENT: LogError(
                "A requested extension is not supported (VK_ERROR_EXTENSION_NOT_PRESENT)"
            ); break;
        case VK_ERROR_FEATURE_NOT_PRESENT: LogError(
                "A requested feature is not supported (VK_ERROR_FEATURE_NOT_PRESENT)"
            ); break;
        case VK_ERROR_INCOMPATIBLE_DRIVER: LogError(
                "The requested version of Vulkan is not supported by the driver or is otherwise incompatible \
                for implementation-specific reasons (VK_ERROR_INCOMPATIBLE_DRIVER)"
            ); break;
        case VK_ERROR_TOO_MANY_OBJECTS: LogError(
                "Too many objects of the type have already been created (VK_ERROR_TOO_MANY_OBJECTS)"
            ); break;
        case VK_ERROR_FORMAT_NOT_SUPPORTED: LogError(
                "A requested format is not supported on this device (VK_ERROR_FORMAT_NOT_SUPPORTED)"
            ); break;
        case VK_ERROR_FRAGMENTED_POOL: LogError(
                "A pool allocation has failed due to fragmentation of the pool’s memory. \
                This must only be returned if no attempt to allocate host or device memory was made to accommodate \
                the new allocation. This should be returned in preference to VK_ERROR_OUT_OF_POOL_MEMORY, \
                but only if the implementation is certain that the pool allocation failure was \
                due to fragmentation (VK_ERROR_FRAGMENTED_POOL)"
            ); break;
        case VK_ERROR_UNKNOWN: LogError(
                "An unknown error has occurred; either the application has provided \
                invalid input, or an implementation failure has occurred (VK_ERROR_UNKNOWN)"
            ); break;
        default: LogError("Unrecognized error code"); break;
    }
}

bool VulkanDebug::CheckVkResult(VkResult result, std::source_location location) {
    bool success = result == VK_SUCCESS;
    if (!success) {
        LogLocation(location);
        LogVkResult(result);
    }
    return success;
}

void VulkanDebug::LogInstanceInfo(const VkInstanceCreateInfo& info) {
    LogInfo("Instance Info:");
    std::stringstream layers{};
    std::ranges::for_each(info.ppEnabledLayerNames,
        info.ppEnabledLayerNames + info.enabledLayerCount, [&layers](const char* layer) {
        layers << std::string(layer);
        layers << ",";
    });
    LogInfo(std::format(
        "\tLayers: [{0}]", layers.str()
    ));
    std::stringstream extensions{};
    std::ranges::for_each(info.ppEnabledExtensionNames,
        info.ppEnabledExtensionNames + info.enabledExtensionCount, [&extensions](const char* extension) {
        extensions << std::string(extension);
        extensions << ",";
    });
    LogInfo(std::format(
        "\tExtensions: [{0}]", extensions.str()
    ));
}

void VulkanDebug::LogPhysDeviceInfo(const VkPhysicalDeviceProperties& props) {
    LogInfo("Physical Device Info:");
    LogInfo(std::format(
        "\tName: {0}", props.deviceName
    ));
}

} // vk