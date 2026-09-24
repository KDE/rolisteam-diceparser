cmake_minimum_required(VERSION 3.16)

if(NOT NO_BUILD_CLI)
    add_subdirectory(cli)
endif()

option(BUILD_DICEGUI OFF)
if(BUILD_DICEGUI)
    #add_subdirectory(gui)
    add_subdirectory(gui2)
endif()