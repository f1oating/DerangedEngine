cmake_minimum_required(VERSION 4.3)
project(assimp)

add_library(assimp SHARED IMPORTED GLOBAL)

if(WIN32)
    set_target_properties(assimp PROPERTIES
        IMPORTED_IMPLIB ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/assimp-vc145-mt.lib
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )

    execute_process(
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/assimp-vc145-mt.dll ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    )
else()
    set_target_properties(assimp PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libassimp.so.6
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
endif()