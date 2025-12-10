cmake_minimum_required(VERSION 3.15)
project(ctk_tutorial_cmake)

if (MSVC)
    add_compile_options("/utf-8")
    add_definitions(-D_UNICODE -DUNICODE)
endif ()

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.8.3/msvc2022_64")

find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        Core5Compat
        StateMachine
        Concurrent
        Sql
        REQUIRED)


set(CTK_DIR "${CMAKE_SOURCE_DIR}/3rdparty/ctk_qt6/lib/ctk-0.1/CMake/")
find_package(CTK REQUIRED)
include_directories(${CTK_INCLUDE_DIRS})


#> Extract all library names starting with org_mydomain_
macro(GetMyTargetLibraries all_target_libraries varname)
    set(re_ctkplugin "^org_mydomain_[a-zA-Z0-9_]+$")
    set(_tmp_list)
    list(APPEND _tmp_list ${all_target_libraries})
    ctkMacroListFilter(_tmp_list re_ctkplugin OUTPUT_VARIABLE ${varname})
endmacro()

#> Create a list of available plug-ins and make them known to the build system
set(plugins
        plugins/org.mydomain.servicehello:ON
        plugins/org.mydomain.blogmanager:ON
        plugins/org.mydomain.blogeventhandler:ON
        plugins/org.mydomain.blogeventhandlerusingslots:ON
        plugins/org.mydomain.blogmanagerusingsignals:ON
        plugins/org.mydomain.log:ON
        plugins/org.mydomain.login:ON
)

include_directories(plugins/org.mydomain.servicehello)
include_directories(plugins/org.mydomain.log)
include_directories(plugins/org.mydomain.login)

set(CTK_DGRAPH_EXECUTABLE "C:/clion_ws/CTK/build/Utilities/DGraph/Debug/DGraph.exe")
ctkMacroSetupPlugins(${plugins})

add_subdirectory(hello_ctk)
add_subdirectory(event_ctk)
add_subdirectory(event_listener)
add_subdirectory(service_tracker)

if (WIN32 AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(DEBUG_SUFFIX)
    if (MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif ()

    set(QT_INSTALL_PATH "C:/Qt/6.8.3/msvc2022_64")
    if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
        set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        if (NOT EXISTS "${QT_INSTALL_PATH}/bin")
            set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        endif ()
    endif ()

    set(DEPS "dependency")
    add_custom_target(${DEPS}
            COMMAND ${CMAKE_COMMAND} -E echo "Coping dependency"
    )

    if (EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
        add_custom_command(TARGET ${DEPS} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory
                "${PROJECT_BINARY_DIR}/bin/plugins/platforms/")
        add_custom_command(TARGET ${DEPS} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
                "${PROJECT_BINARY_DIR}/bin/plugins/platforms/")
    endif ()

    foreach (QT_LIB Core Gui Widgets Sql)
        add_custom_command(TARGET ${DEPS} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${QT_INSTALL_PATH}/bin/Qt5${QT_LIB}${DEBUG_SUFFIX}.dll"
                "${PROJECT_BINARY_DIR}/bin/")
    endforeach (QT_LIB)

    add_custom_command(TARGET ${DEPS} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
            "${PROJECT_BINARY_DIR}/bin/sqldrivers/")
    foreach (SQL_LIB qsqlpsql qsqlodbc qsqlite)
        add_custom_command(TARGET ${DEPS} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${QT_INSTALL_PATH}/plugins/sqldrivers/${SQL_LIB}${DEBUG_SUFFIX}.dll"
                "${PROJECT_BINARY_DIR}/bin/sqldrivers/")
    endforeach ()

    message(STATUS "ctk lib path is ${CTK_LIBRARY_DIR}")
    foreach (CTK_LIB CTKCore CTKPluginFramework)
        add_custom_command(TARGET ${DEPS} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${CTK_LIBRARY_DIR}/${CTK_LIB}.dll"
                "${PROJECT_BINARY_DIR}/bin/")
    endforeach (CTK_LIB)

    file(GLOB_RECURSE CTK_PLUGIN_LIST ${CTK_LIBRARY_DIR}/plugins/*.dll)
    foreach (CTK_PLUGIN ${CTK_PLUGIN_LIST})
        add_custom_command(TARGET ${DEPS} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${CTK_PLUGIN}"
                "${PROJECT_BINARY_DIR}/bin/plugins/")
    endforeach (CTK_PLUGIN)
endif ()
