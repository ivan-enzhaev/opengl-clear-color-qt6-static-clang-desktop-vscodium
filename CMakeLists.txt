cmake_minimum_required(VERSION 3.29)

if(NOT CMAKE_BUILD_TYPE)
    if(WIN32)
        set(CMAKE_BUILD_TYPE "RelWithDebInfo")
    else()
        set(CMAKE_BUILD_TYPE "Debug")
    endif()
endif()

project(opengl-clear-color-qt6-static-clang-desktop-vscodium LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
    set(QT_PATH "C:/Qt/6.12.1_static_clang_msvc" CACHE PATH "Path to static Qt 6 installation")
else()
    set(QT_PATH "$ENV{HOME}/libs/qt-6.12.1-static-clang" CACHE PATH "Path to static Qt 6 installation")
endif()

list(PREPEND CMAKE_PREFIX_PATH "${QT_PATH}")

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGLWidgets)
if(UNIX AND NOT APPLE)
    find_package(Qt6 QUIET COMPONENTS WaylandClient)
endif()

set(APP_TARGET app)

set(PROJECT_SOURCES
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
)

qt_add_executable(${APP_TARGET} ${PROJECT_SOURCES})

set_target_properties(${APP_TARGET} PROPERTIES
    AUTOMOC ON
)

target_include_directories(${APP_TARGET} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${APP_TARGET} PRIVATE
    Qt6::Widgets
    Qt6::OpenGLWidgets
)

if(WIN32)
    set_target_properties(${APP_TARGET} PROPERTIES
        LINKER_TYPE LLD
    )

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        set_target_properties(${APP_TARGET} PROPERTIES
            WIN32_EXECUTABLE TRUE
        )
    endif()

    target_link_libraries(${APP_TARGET} PRIVATE opengl32)
elseif(UNIX AND NOT APPLE)
    if(TARGET Qt6::WaylandClient)
        target_link_libraries(${APP_TARGET} PRIVATE Qt6::WaylandClient)
    endif()
    if(TARGET Qt6::QWaylandIntegrationPlugin)
        qt_import_plugins(${APP_TARGET} INCLUDE Qt6::QWaylandIntegrationPlugin)
    endif()

    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_link_options(${APP_TARGET} PRIVATE -fuse-ld=lld)
    endif()

    # Semi-static linking: static Qt, libgcc, and libstdc++; dynamic glibc and system graphics libs
    target_link_options(${APP_TARGET} PRIVATE -static-libgcc -static-libstdc++)

    if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_compile_options(${APP_TARGET} PRIVATE -Os)
        target_link_options(${APP_TARGET} PRIVATE -s)
    endif()
endif()
