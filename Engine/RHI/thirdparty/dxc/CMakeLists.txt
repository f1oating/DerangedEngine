cmake_minimum_required(VERSION 4.3)
project(dxc)

add_library(dxc SHARED IMPORTED GLOBAL)

set_target_properties(dxc PROPERTIES
    IMPORTED_IMPLIB ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/dxcompiler.lib
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
)

execute_process(
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/dxil.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/dxcompiler.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)