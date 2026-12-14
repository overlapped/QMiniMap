find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)

add_executable(tst_qminimap tst_qminimap.cpp)

target_link_libraries(tst_qminimap
    PRIVATE
        QMiniMap::QMiniMap
        Qt${QT_VERSION_MAJOR}::Test
)

add_test(NAME tst_qminimap COMMAND tst_qminimap)
