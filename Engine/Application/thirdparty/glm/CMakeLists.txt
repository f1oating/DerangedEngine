cmake_minimum_required(VERSION 4.3)
project(glm)

add_library(glm STATIC IMPORTED GLOBAL)

set_target_properties(glm PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libglm.a
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
)