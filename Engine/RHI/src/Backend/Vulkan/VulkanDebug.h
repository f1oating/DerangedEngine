//
// Created by alan on 29/12/2026.
//

#ifndef DERANGEDENGINE_VULKANDEBUG_H
#define DERANGEDENGINE_VULKANDEBUG_H

#include <volk.h>
#include "Debug.h"

namespace vk {

class VulkanDebug : public Debug {
public:
    static void LogVkResult(VkResult result);

    static bool CheckVkResult(VkResult result, std::source_location location = std::source_location::current());

    static void LogInstanceInfo(const VkInstanceCreateInfo& info);
    static void LogPhysDeviceInfo(const VkPhysicalDeviceProperties& props);

};

} // vk

#endif //DERANGEDENGINE_VULKANDEBUG_H
