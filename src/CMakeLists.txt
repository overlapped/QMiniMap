add_library(QMiniMap STATIC
    QMiniMapView.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/QMiniMap/QMiniMapView.h
)

target_include_directories(QMiniMap
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(QMiniMap
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Widgets
)

add_library(QMiniMap::QMiniMap ALIAS QMiniMap)