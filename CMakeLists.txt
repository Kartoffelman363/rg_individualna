cmake_minimum_required(VERSION 3.16)

project(individualna LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt: moc, uic (mainwindow.ui -> ui_mainwindow.h) and rcc run automatically
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Point CMake at the local Qt install unless the user already set a prefix path
# (e.g. via -DCMAKE_PREFIX_PATH=... or the CLion/Qt Creator kit).
#if(NOT CMAKE_PREFIX_PATH AND NOT DEFINED ENV{CMAKE_PREFIX_PATH} AND EXISTS "C:/Qt/6.12.0/mingw_64")
#    set(CMAKE_PREFIX_PATH "C:/Qt/6.12.0/mingw_64")
#endif()
if(NOT CMAKE_PREFIX_PATH AND NOT DEFINED ENV{CMAKE_PREFIX_PATH})
    if(WIN32 AND EXISTS "C:/Qt/6.12.0/mingw_64")
        set(CMAKE_PREFIX_PATH "C:/Qt/6.12.0/mingw_64")
    elseif(APPLE)
        # Prefer the official Qt installer build: Homebrew's Qt is a farm of symlinked
        # framework headers that CLion's code model can't resolve (the build works, the editor doesn't).
        # Fallback: Homebrew on Apple Silicon (/opt/homebrew) or Intel (/usr/local).
        foreach(_qt "$ENV{HOME}/Qt/6.12.0/macos" "/opt/homebrew/opt/qt" "/usr/local/opt/qt")
            if(EXISTS "${_qt}")
                set(CMAKE_PREFIX_PATH "${_qt}")
                break()
            endif()
        endforeach()
    endif()
endif()

find_package(QT NAMES Qt6 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets)
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    # In Qt6 QOpenGLWidget moved to OpenGLWidgets, QOpenGLFunctions_3_3_Core to OpenGL
    find_package(Qt6 REQUIRED COMPONENTS OpenGL OpenGLWidgets)
endif()

# GLM (bundled in ./glm) - header-only, no tests/install
set(GLM_BUILD_LIBRARY OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_TESTS   OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(glm)

add_executable(individualna
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    widgetopengldraw.cpp
    widgetopengldraw.h
        widgetpredogled.cpp
        widgetpredogled.h
        helper.cpp
        helper.h
        krivulje.cpp
        krivulje.h
)

qt_add_resources(individualna "shaders"
        PREFIX "/shaders"
        FILES vsencilnik.vert fsencilnik.frag vvrtenina.vert fvrtenina.frag
)

# ui_mainwindow.h (generated in the build dir) includes "widgetopengldraw.h"
target_include_directories(individualna PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(individualna PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    glm::glm
)
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    target_link_libraries(individualna PRIVATE Qt6::OpenGL Qt6::OpenGLWidgets)
endif()

if(WIN32)
    # Set to ON for a release build without a console window
    # (the console is handy for std::cout shader compile logs).
    option(RG_NO_CONSOLE "Build as a GUI app without console" OFF)
    if(RG_NO_CONSOLE)
        set_target_properties(individualna PROPERTIES WIN32_EXECUTABLE ON)
    endif()

    # Copy the required Qt DLLs/plugins next to the exe so it runs outside the IDE
    get_target_property(_qmake Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin "${_qmake}" DIRECTORY)
    find_program(WINDEPLOYQT windeployqt HINTS "${_qt_bin}")
    if(WINDEPLOYQT)
        add_custom_command(TARGET individualna POST_BUILD
            COMMAND "${WINDEPLOYQT}" --no-translations "$<TARGET_FILE:individualna>"
            COMMENT "Deploying Qt runtime with windeployqt")
    endif()
endif()
if(APPLE)
    # Qt 6.12 on macOS: include/QtX/*.h are stubs that #include_next into QtX.framework/Headers.
    # CLion's code model can't follow that, so give it plain <QtX/...> paths to the real headers.
    # (Harmless for the compiler: same headers, just found directly.)
    get_filename_component(_qt_prefix "${Qt6_DIR}/../../.." REALPATH)
    set(_qt_shim "${CMAKE_BINARY_DIR}/qt_framework_headers")
    file(MAKE_DIRECTORY "${_qt_shim}")
    foreach(_m Core Gui Widgets OpenGL OpenGLWidgets)
        set(_hdr "${_qt_prefix}/lib/Qt${_m}.framework/Headers")
        if(EXISTS "${_hdr}" AND NOT EXISTS "${_qt_shim}/Qt${_m}")
            get_filename_component(_hdr "${_hdr}" REALPATH)
            file(CREATE_LINK "${_hdr}" "${_qt_shim}/Qt${_m}" SYMBOLIC)
        endif()
    endforeach()
    target_include_directories(individualna SYSTEM BEFORE PRIVATE "${_qt_shim}")

    set_target_properties(individualna PROPERTIES MACOSX_BUNDLE ON)
    # Apple marks OpenGL as deprecated; this silences the flood of warnings (it still works up to 4.1)
    target_compile_definitions(individualna PRIVATE GL_SILENCE_DEPRECATION)
endif()