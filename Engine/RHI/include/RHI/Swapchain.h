//
// Created by alan on 08/08/2026.
//

#ifndef DERANGED_RHI_SWAPCHAIN_H
#define DERANGED_RHI_SWAPCHAIN_H

#include "RHI/Resource.h"

struct WindowInfo {
    uint32_t Width;
    uint32_t Height;
#ifdef _WIN32
    void* Window;
    void* Instance;
#else
    union {
        struct {
            uint32_t Window;
            void* Connection;
        } Xcb;
        struct {
            void* Display;
            void* Surface;
        } Wayland;
    };
#endif
};

struct SwapchainDesc {
    WindowInfo Window;
};

class Swapchain {
public:
    virtual ~Swapchain() = default;

    virtual void Resize(uint32_t width, uint32_t height) = 0;
    virtual bool IsValid() = 0;

    virtual Texture* GetCurrentBackBuffer() = 0;

    virtual void Present() = 0;

};

#endif //DERANGED_RHI_SWAPCHAIN_H
