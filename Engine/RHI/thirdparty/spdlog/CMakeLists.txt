cmake_minimum_required(VERSION 4.3)
project(spdlog)

add_library(spdlog STATIC IMPORTED GLOBAL)

if(WIN32)
    set_target_properties(spdlog PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/win/spdlog.lib
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
else()
    set_target_properties(spdlog PROPERTIES
        IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/bin/linux/libspdlog.a
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
endif()