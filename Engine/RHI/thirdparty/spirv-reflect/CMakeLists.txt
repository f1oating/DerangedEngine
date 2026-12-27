cmake_minimum_required(VERSION 4.3)
project(spirv-reflect)

add_library(spirv-reflect STATIC IMPORTED GLOBAL)

if(WIN32)
    set_target_properties(spirv-reflect PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/spirv-reflect-static.lib
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
else()
    set_target_properties(spirv-reflect PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libspirv-reflect-static.a
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
endif()