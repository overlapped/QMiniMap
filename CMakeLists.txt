cmake_minimum_required(VERSION 3.16)

project(QMiniMap VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# Ищем Qt6, если нет — Qt5
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Опция установки
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(_qminimap_top_level ON)
else()
    set(_qminimap_top_level OFF)
endif()

option(QMINIMAP_BUILD_EXAMPLES "Build QMiniMap examples" ${_qminimap_top_level})
option(QMINIMAP_INSTALL "Install QMiniMap" ${_qminimap_top_level})
option(QMINIMAP_BUILD_TESTS "Build QMiniMap tests" ${_qminimap_top_level})

add_subdirectory(src)

if(QMINIMAP_BUILD_EXAMPLES)
    add_subdirectory(examples/BasicView)
endif()

# --- Тесты ---
if(QMINIMAP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# --- Установка и экспорт ---
if(QMINIMAP_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    install(TARGETS QMiniMap
        EXPORT QMiniMapTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )

    # Устанавливаем заголовки (public API)
    install(DIRECTORY include/QMiniMap
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    # Генерируем QMiniMapConfig.cmake и QMiniMapConfigVersion.cmake
    set(QMINIMAP_CMAKEDIR ${CMAKE_INSTALL_LIBDIR}/cmake/QMiniMap)

    configure_package_config_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/QMiniMapConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/QMiniMapConfig.cmake
        INSTALL_DESTINATION ${QMINIMAP_CMAKEDIR}
    )

    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/QMiniMapConfigVersion.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
    )

    # Устанавливаем конфиги и экспорт
    install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/QMiniMapConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/QMiniMapConfigVersion.cmake
        DESTINATION ${QMINIMAP_CMAKEDIR}
    )

    install(EXPORT QMiniMapTargets
        FILE QMiniMapTargets.cmake
        NAMESPACE QMiniMap::
        DESTINATION ${QMINIMAP_CMAKEDIR}
    )
endif()
