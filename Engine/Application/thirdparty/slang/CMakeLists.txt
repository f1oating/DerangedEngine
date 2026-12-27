cmake_minimum_required(VERSION 4.3)
project(slang)

add_library(slang SHARED IMPORTED GLOBAL)

if(WIN32)
    set_target_properties(slang PROPERTIES
        IMPORTED_IMPLIB ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/slang.lib
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    execute_process(
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/slang.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/slang-compiler.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    )
else()
    set_target_properties(slang PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libslang-compiler.so.0.2026.14.1
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
endif()