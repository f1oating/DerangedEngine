cmake_minimum_required(VERSION 4.3)
project(slang)

add_library(slang SHARED IMPORTED GLOBAL)

set_target_properties(slang PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libslang-compiler.so.0.2026.14.1
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(WIN32)
    execute_process(
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${PROJECT_SOURCE_DIR}/ThirdParty/Assimp/win/bin/x64/assimp-vc145-mt.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    )
    execute_process(
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_BINARY_DIR}/slang/bin/slang.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_BINARY_DIR}/slang/bin/slang-compiler.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    )
endif()