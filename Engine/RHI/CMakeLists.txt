file(GLOB SOURCES_CORE
    src/*.cpp
)

file(GLOB_RECURSE SOURCES_VULKAN
    src/Backend/Vulkan/*.cpp
)

if(WIN32)
    file(GLOB_RECURSE SOURCES_DX12
        src/Backend/DX12/*.cpp
    )
endif()

find_package(Vulkan REQUIRED)

if(WIN32)
    add_subdirectory(thirdparty/agility)
    add_subdirectory(thirdparty/dxc)
ENDIF()

add_subdirectory(thirdparty/spdlog)
add_subdirectory(thirdparty/spirv-reflect)
add_subdirectory(thirdparty/volk)

add_library(RHI SHARED ${SOURCES_CORE} ${SOURCES_VULKAN} ${SOURCES_DX12})

target_compile_definitions(RHI
    PRIVATE
        $<$<PLATFORM_ID:Windows>:NOMINMAX>
)

target_include_directories(RHI
    PUBLIC
        include
    PRIVATE
        src
)

target_link_libraries(RHI
    PRIVATE
        volk
        Vulkan::Vulkan
        spirv-reflect
        spdlog
        $<$<PLATFORM_ID:Windows>:agility>
        $<$<PLATFORM_ID:Windows>:d3d12>
        $<$<PLATFORM_ID:Windows>:dxgi>
        $<$<PLATFORM_ID:Windows>:dxguid>
        $<$<PLATFORM_ID:Windows>:d3dcompiler>
        $<$<PLATFORM_ID:Windows>:dxc>
)