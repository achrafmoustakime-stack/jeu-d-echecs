cmake_minimum_required(VERSION 3.16)

project(graphique_chess VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# 1. On liste UNIQUEMENT les fichiers réellement présents dans votre dossier graphique
set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    plateau.cpp
    plateau.h
    ressources.qrc  # <-- INDISPENSABLE pour compiler tes images SVG
)
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    # 2. On donne la liste propre à compiler pour Qt 6
    qt_add_executable(graphique_chess
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        mainwindow.h
        main.cpp
    )
else()
    if(ANDROID)
        add_library(graphique_chess SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(graphique_chess
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(graphique_chess PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.graphique_chess)
endif()

set_target_properties(graphique_chess PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS graphique_chess
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(graphique_chess)
endif()