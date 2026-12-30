//
// Created by alan on 30/12/2026.
//

#ifndef DERANGEDENGINE_VULKANALLOCATOR_H
#define DERANGEDENGINE_VULKANALLOCATOR_H

#include <volk.h>
#include <deque>

namespace vk {

inline uint64_t AlignUp(uint64_t size, uint64_t alignment) {
    return (size + (alignment - 1)) / alignment * alignment;
}

class VulkanRingBuffer {
public:
    VulkanRingBuffer(VkDevice device, VkPhysicalDevice physDevice, uint64_t size = 512 * 512 * 4);
    ~VulkanRingBuffer();
    VulkanRingBuffer(const VulkanRingBuffer& other) = delete;
    VulkanRingBuffer& operator=(const VulkanRingBuffer& other) = delete;
    VulkanRingBuffer(VulkanRingBuffer&& other) = delete;
    VulkanRingBuffer& operator=(VulkanRingBuffer&& other) = delete;

    uint64_t Allocate(uint64_t size);

    void SetTail(uint64_t tail) { m_Tail = tail; }
    VkDeviceMemory GetMemory() const { return m_Memory; }
    uint64_t GetHead() const { return m_Head; }
    void* GetMapped() const { return m_Mapped; }

private:
    VkDevice m_Device = nullptr;
    VkPhysicalDevice m_PhysDevice = nullptr;
    VkDeviceMemory m_Memory = nullptr;
    uint64_t m_Size = 0;
    uint64_t m_Head = 0;
    uint64_t m_Tail = 0;
    void* m_Mapped = nullptr;

};

class VulkanCommandBufferPool {
public:
    VulkanCommandBufferPool(VkDevice device, uint32_t queueFamily);
    ~VulkanCommandBufferPool();
    VulkanCommandBufferPool(const VulkanCommandBufferPool& other) = delete;
    VulkanCommandBufferPool& operator=(const VulkanCommandBufferPool& other) = delete;
    VulkanCommandBufferPool(VulkanCommandBufferPool&& other) = delete;
    VulkanCommandBufferPool& operator=(VulkanCommandBufferPool&& other) = delete;

    VkCommandBuffer AcquireCommandBuffer();
    void ReleaseCommandBuffer(VkCommandBuffer commandBuffer, uint64_t value);

    void Poll(uint64_t value);

private:
    VkDevice m_Device = nullptr;
    VkCommandPool m_CommandPool = nullptr;
    std::deque<VkCommandBuffer> m_AcquireBuffers;
    std::deque<std::pair<VkCommandBuffer, uint64_t>> m_ReleaseBuffers;

};

class VulkanDescriptorPool {
public:
    VulkanDescriptorPool(VkDevice device);
    ~VulkanDescriptorPool();
    VulkanDescriptorPool(const VulkanDescriptorPool& other) = delete;
    VulkanDescriptorPool& operator=(const VulkanDescriptorPool& other) = delete;
    VulkanDescriptorPool(VulkanDescriptorPool&& other) = delete;
    VulkanDescriptorPool& operator=(VulkanDescriptorPool&& other) = delete;

    VkDescriptorSet Allocate(VkDescriptorSetLayout layout);
    void Free(VkDescriptorSet set);

private:
    VkDevice m_Device = nullptr;
    VkDescriptorPool m_DescriptorPool = nullptr;
    uint32_t m_Size = 128;

};

} // vk

#endif //DERANGEDENGINE_VULKANALLOCATOR_H
