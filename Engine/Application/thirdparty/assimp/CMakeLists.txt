cmake_minimum_required(VERSION 4.3)
project(assimp)

add_library(assimp SHARED IMPORTED GLOBAL)

set_target_properties(assimp PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libassimp.so.6
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
)