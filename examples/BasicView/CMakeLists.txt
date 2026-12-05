add_executable(BasicView main.cpp)

target_link_libraries(BasicView
    PRIVATE
        QMiniMap::QMiniMap
)