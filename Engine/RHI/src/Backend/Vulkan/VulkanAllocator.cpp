//
// Created by alan on 30/12/2026.
//

#include "Backend/Vulkan/VulkanAllocator.h"
#include "Backend/Vulkan/VulkanDebug.h"

namespace vk {

VulkanRingBuffer::VulkanRingBuffer(VkDevice device, VkPhysicalDevice physDevice, uint64_t size) :
    m_Device(device), m_PhysDevice(physDevice), m_Size(size) {
    VkPhysicalDeviceMemoryProperties memoryProperties;
    vkGetPhysicalDeviceMemoryProperties(m_PhysDevice, &memoryProperties);

    uint32_t memoryTypeIndex = 0;
    for (int i = 0; i < memoryProperties.memoryTypeCount; i++) {
        if (memoryProperties.memoryTypes[i].propertyFlags &
            (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
            memoryTypeIndex = i;
            break;
            }
    }

    VkMemoryAllocateInfo memoryAllocateInfo = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = m_Size,
        .memoryTypeIndex = memoryTypeIndex,
    };

    VulkanDebug::CheckVkResult(vkAllocateMemory(m_Device, &memoryAllocateInfo, nullptr, &m_Memory));
    VulkanDebug::CheckVkResult(vkMapMemory(m_Device, m_Memory, 0, m_Size, 0, &m_Mapped));
}

VulkanRingBuffer::~VulkanRingBuffer() {
    if (m_Memory) {
        vkUnmapMemory(m_Device, m_Memory);
        vkFreeMemory(m_Device, m_Memory, nullptr);
    }
}

uint64_t VulkanRingBuffer::Allocate(uint64_t size) {
    uint64_t alignedSize = AlignUp(size, 256);

    if (m_Head + alignedSize > m_Size) {
        m_Head = 0;
    }

    if (m_Head < m_Tail && m_Head + alignedSize > m_Tail) {
        VulkanDebug::Assert(false, std::format(
            "RingBuffer Overflow: Head:{0} Tail:{1} AllocationSize:{2}", m_Head, m_Tail, alignedSize
        ));
    }

    uint64_t offset = m_Head;
    m_Head += alignedSize;

    return offset;
}

VulkanCommandBufferPool::VulkanCommandBufferPool(VkDevice device, uint32_t queueFamily)
    : m_Device(device) {
    VkCommandPoolCreateInfo commandPoolCreateInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
        .queueFamilyIndex = queueFamily
    };

    VulkanDebug::CheckVkResult(
        vkCreateCommandPool(m_Device, &commandPoolCreateInfo, nullptr, &m_CommandPool));
}

VulkanCommandBufferPool::~VulkanCommandBufferPool() {
    if (m_CommandPool) {
        vkDestroyCommandPool(m_Device, m_CommandPool, nullptr);
    }
}

VkCommandBuffer VulkanCommandBufferPool::AcquireCommandBuffer() {
    if (!m_AcquireBuffers.empty()) {
        VkCommandBuffer commandBuffer = m_AcquireBuffers.front();
        m_AcquireBuffers.pop_front();
        return commandBuffer;
    }

    VkCommandBuffer commandBuffer;

    VkCommandBufferAllocateInfo commandBufferAllocateInfo = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = m_CommandPool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = 1,
    };
    VulkanDebug::CheckVkResult(
        vkAllocateCommandBuffers(m_Device, &commandBufferAllocateInfo, &commandBuffer));

    return commandBuffer;
}

void VulkanCommandBufferPool::ReleaseCommandBuffer(VkCommandBuffer commandBuffer, uint64_t value) {
    m_ReleaseBuffers.emplace_back(commandBuffer, value);
}

void VulkanCommandBufferPool::Poll(uint64_t value) {
    while (!m_ReleaseBuffers.empty()) {
        if (m_ReleaseBuffers.front().second <= value) {
            m_AcquireBuffers.push_back(m_ReleaseBuffers.front().first);
            m_ReleaseBuffers.pop_front();
            continue;
        }
        break;
    }
}

VulkanDescriptorPool::VulkanDescriptorPool(VkDevice device) :
     m_Device(device) {

    VkDescriptorPoolSize sizes[] = {
        { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 60 },
        { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 120 },
        { VK_DESCRIPTOR_TYPE_SAMPLER, 80 },
        { VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 80 },
        { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 80 }
    };

    VkDescriptorPoolCreateInfo createInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
        .maxSets = m_Size,
        .poolSizeCount = sizeof(sizes) / sizeof(sizes[0]),
        .pPoolSizes = sizes
    };
    VulkanDebug::CheckVkResult(
        vkCreateDescriptorPool(m_Device, &createInfo, nullptr, &m_DescriptorPool));
}

VulkanDescriptorPool::~VulkanDescriptorPool() {
    if (m_DescriptorPool) {
        vkDestroyDescriptorPool(m_Device, m_DescriptorPool, nullptr);
    }
}

VkDescriptorSet VulkanDescriptorPool::Allocate(VkDescriptorSetLayout layout) {
    VkDescriptorSet descriptorSet = nullptr;

    VkDescriptorSetAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = m_DescriptorPool,
        .descriptorSetCount = 1,
        .pSetLayouts = &layout,
    };
    VulkanDebug::CheckVkResult(vkAllocateDescriptorSets(m_Device, &allocInfo, &descriptorSet));

    --m_Size;
    return descriptorSet;
}

void VulkanDescriptorPool::Free(VkDescriptorSet set) {
    VulkanDebug::CheckVkResult(vkFreeDescriptorSets(m_Device, m_DescriptorPool, 1, &set));
    ++m_Size;
}

} // vk