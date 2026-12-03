cmake_minimum_required(VERSION 3.16)

project(shujuku VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 优先找 Qt6，找不到再 Qt5，同时带上 Sql
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(shujuku
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        dbhelper.h
        dbhelper.cpp
        loginwidget.h
        loginwidget.cpp
        mainwidget.h
        mainwidget.cpp
        pateditdialog.h
        pateditdialog.cpp
        patientwidget.h
        patientwidget.cpp
        welcomewidget.h
        welcomewidget.cpp
    )
else()
    if(ANDROID)
        add_library(shujuku SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(shujuku
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# 链接数据库模块
target_link_libraries(shujuku PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.shujuku)
endif()
set_target_properties(shujuku PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS shujuku
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(shujuku)
endif()
