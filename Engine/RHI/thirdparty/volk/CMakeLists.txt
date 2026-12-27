cmake_minimum_required(VERSION 4.3)
project(volk LANGUAGES C)

find_package(Vulkan REQUIRED)

add_library(volk STATIC volk.h volk.c)

if(WIN32)
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_WIN32_KHR)
else()
    set(VOLK_STATIC_DEFINES VK_USE_PLATFORM_XCB_KHR VK_USE_PLATFORM_WAYLAND_KHR)
endif ()

target_compile_definitions(volk PUBLIC ${VOLK_STATIC_DEFINES})

target_link_libraries(volk PRIVATE
    Vulkan::Vulkan
)

target_include_directories(volk PUBLIC ${PROJECT_SOURCE_DIR})