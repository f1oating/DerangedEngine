cmake_minimum_required(VERSION 4.3)
project(Application)

file(GLOB_RECURSE SOURCES
    src/*.cpp
)

add_library(Application STATIC ${SOURCES})

add_subdirectory(thirdparty/assimp)
add_subdirectory(thirdparty/glfw)
add_subdirectory(thirdparty/glm)
add_subdirectory(thirdparty/slang)

target_include_directories(Application
    PUBLIC
        include
        src
)

target_compile_definitions(Application
    PRIVATE
        $<$<PLATFORM_ID:Windows>:RENDERING_BACKEND_DX12>
)

target_link_libraries(Application
    PUBLIC
        RHI
        assimp
        slang
        glm
        glfw
        $<$<PLATFORM_ID:Linux>:X11-xcb>
)