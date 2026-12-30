//
// Created by alan on 30/12/2026.
//

#ifndef DERANGEDENGINE_DX12ALLOCATOR_H
#define DERANGEDENGINE_DX12ALLOCATOR_H

#include <cstdint>
#include <d3d12.h>
#include <deque>
#include "VariableSizeAllocationManager.h"

namespace dx {

class DX12CommandAllocatorPool {
public:
    DX12CommandAllocatorPool(ID3D12Device10* device);
    ~DX12CommandAllocatorPool();
    DX12CommandAllocatorPool(const DX12CommandAllocatorPool& other) = delete;
    DX12CommandAllocatorPool& operator=(const DX12CommandAllocatorPool& other) = delete;
    DX12CommandAllocatorPool(DX12CommandAllocatorPool&& other) = delete;
    DX12CommandAllocatorPool operator=(DX12CommandAllocatorPool&& other) = delete;

    ID3D12CommandAllocator* AcquireCommandAllocator();
    void ReleaseCommandAllocator(ID3D12CommandAllocator* commandAllocator, uint64_t value);

    void Poll(uint64_t value);

private:
    ID3D12Device10* m_Device = nullptr;
    std::deque<ID3D12CommandAllocator*> m_AcquireQueue;
    std::deque<std::pair<ID3D12CommandAllocator*, uint64_t>> m_ReleaseQueue;

};

class DX12DescriptorHeapAllocation {
public:
    DX12DescriptorHeapAllocation();
    DX12DescriptorHeapAllocation(ID3D12DescriptorHeap* heap, D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle,
        D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle, uint32_t handlesCount, uint32_t descriptorSize);
    ~DX12DescriptorHeapAllocation() = default;
    DX12DescriptorHeapAllocation(const DX12DescriptorHeapAllocation& other) = default;
    DX12DescriptorHeapAllocation& operator=(const DX12DescriptorHeapAllocation& other) = default;
    DX12DescriptorHeapAllocation(DX12DescriptorHeapAllocation&& other);
    DX12DescriptorHeapAllocation& operator=(DX12DescriptorHeapAllocation&& other);

    D3D12_CPU_DESCRIPTOR_HANDLE GetCPUHandle(uint32_t offset) const;
    D3D12_GPU_DESCRIPTOR_HANDLE GetGPUHandle(uint32_t offset) const;

    ID3D12DescriptorHeap* GetHeap() const { return m_Heap; }
    uint64_t GetNumHandles() const { return m_NumHandles; }

    bool IsNull() const { return m_CPUHandle.ptr == 0; }
    bool IsShaderVisible() const { return m_GPUHandle.ptr != 0; }
    uint32_t GetDescriptorSize() const { return m_DescriptorSize; }

private:
    ID3D12DescriptorHeap* m_Heap = nullptr;
    uint64_t m_NumHandles = 0;
    D3D12_CPU_DESCRIPTOR_HANDLE m_CPUHandle = {};
    D3D12_GPU_DESCRIPTOR_HANDLE m_GPUHandle = {};
    uint32_t m_DescriptorSize = 0;

};

class DescriptorHeap {
public:
    DescriptorHeap(ID3D12Device10* device, D3D12_DESCRIPTOR_HEAP_TYPE type,
        uint32_t numDescriptors, bool shaderVisible);
    ~DescriptorHeap();
    DescriptorHeap(const DescriptorHeap& other) = delete;
    DescriptorHeap& operator=(const DescriptorHeap& other) = delete;
    DescriptorHeap(DescriptorHeap&& other) = delete;
    DescriptorHeap& operator=(DescriptorHeap&& other) = delete;

    DX12DescriptorHeapAllocation Allocate(uint32_t numHandles);
    void Free(DX12DescriptorHeapAllocation allocation);

    ID3D12DescriptorHeap* GetDX12Heap() const { return m_Heap; }

private:
    ID3D12Device10* m_Device = nullptr;
    ID3D12DescriptorHeap* m_Heap = nullptr;
    uint64_t m_NumDescriptors = 0;
    uint32_t m_DescriptorSize = 0;
    VariableSizeAllocationManager m_VariableSizeAllocationManager;
    bool m_ShaderVisible = false;

};

inline uint64_t AlignUp(uint64_t size, uint64_t alignment) {
    return (size + (alignment - 1)) / alignment * alignment;
}

class DX12RingBuffer {
public:
    DX12RingBuffer(ID3D12Device10* device, uint64_t size = 512 * 512 * 4);
    ~DX12RingBuffer();
    DX12RingBuffer(const DX12RingBuffer&) = delete;
    DX12RingBuffer& operator=(const DX12RingBuffer&) = delete;
    DX12RingBuffer(DX12RingBuffer&&) = delete;
    DX12RingBuffer& operator=(DX12RingBuffer&&) = delete;

    uint64_t Allocate(uint64_t size);

    void SetTail(uint64_t tail) { m_Tail = tail; }

    uint64_t GetHead() const { return m_Head; }
    ID3D12Heap* GetDX12Heap() { return m_Heap; }

private:
    ID3D12Device10* m_Device = nullptr;
    ID3D12Heap* m_Heap = nullptr;
    uint64_t m_Tail = 0;
    uint64_t m_Head = 0;
    uint64_t m_Size = 0;

};

} // dx

#endif //DERANGEDENGINE_DX12ALLOCATOR_H
