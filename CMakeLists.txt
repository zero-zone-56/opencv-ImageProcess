cmake_minimum_required(VERSION 3.16)

project(opencv_photoshop VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(OpenCV_DIR F:/CMake/OpenCV/opencv-build)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

find_package(OpenCV REQUIRED)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        affdialog.h
        affdialog.cpp
        affdialog.ui
        photo_frame.h
        photo_frame.cpp
        photo_frame.ui
        stdafx.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(opencv_photoshop
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET opencv_photoshop APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(opencv_photoshop SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(opencv_photoshop
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(opencv_photoshop PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

target_link_libraries(opencv_photoshop PRIVATE ${OpenCV_LIBS})

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.opencv_photoshop)
endif()
set_target_properties(opencv_photoshop PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS opencv_photoshop
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(opencv_photoshop)
endif()


# 其他写法
# cmake_minimum_required(VERSION 3.16)

# project(YourProjectName)

# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_INCLUDE_CURRENT_DIR ON)

# # Qt6 核心模块
# find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)
# qt_standard_project_setup()

# # 🔴 OpenCV 4.10 MinGW 配置（你只需要改这里的路径）
# set(OpenCV_DIR D:/opencv-4.10.0-mingw/x64/mingw/lib)
# find_package(OpenCV REQUIRED)
# include_directories(${OpenCV_INCLUDE_DIRS})

# # 源文件
# file(GLOB SOURCES *.cpp)
# file(GLOB HEADERS *.h)
# file(GLOB UI *.ui)

# qt_add_executable(${PROJECT_NAME}
#     ${SOURCES}
#     ${HEADERS}
#     ${UI}
# )

# # 链接库
# target_link_libraries(${PROJECT_NAME} PRIVATE
#     Qt6::Core
#     Qt6::Widgets
#     Qt6::Gui
#     ${OpenCV_LIBS}  # OpenCV 自动链接
# )

