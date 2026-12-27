cmake_minimum_required(VERSION 4.3)
project(glfw)

add_library(glfw STATIC IMPORTED GLOBAL)

if(WIN32)
    set_target_properties(glfw PROPERTIES
            IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/glfw3.lib
            INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
else()
    set_target_properties(glfw PROPERTIES
            IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libglfw3.a
            INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
endif()