set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests)

get_target_property(QT_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)
get_filename_component(QT_BIN_DIR "${QT_QMAKE_EXECUTABLE}" DIRECTORY)

add_library(Catch2WithMain STATIC
    TestMain.cpp
)

target_include_directories(Catch2WithMain
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

add_library(Catch2::Catch2WithMain ALIAS Catch2WithMain)

function(add_graph_test target)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE GraphVisualizerCore Catch2::Catch2WithMain)
    add_test(NAME ${target} COMMAND ${target})
    set_tests_properties(${target} PROPERTIES
        ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:${QT_BIN_DIR};QT_QPA_PLATFORM=set:offscreen"
    )
endfunction()

function(add_graph_scenario target)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE GraphVisualizerCore)
    add_test(NAME ${target} COMMAND ${target})
    set_tests_properties(${target} PROPERTIES
        ENVIRONMENT_MODIFICATION
            "PATH=path_list_prepend:${QT_BIN_DIR};QT_QPA_PLATFORM=set:offscreen"
    )
endfunction()

add_graph_test(GraphTypesTests unit/GraphTypesTests.cpp)
add_graph_test(GraphBuilderTests unit/GraphBuilderTests.cpp)
add_graph_test(MatrixFileParserTests unit/MatrixFileParserTests.cpp)
add_graph_test(LayoutEngineTests unit/LayoutEngineTests.cpp)
add_graph_test(SvgRendererTests unit/SvgRendererTests.cpp)
add_graph_test(GraphPreviewWidgetTests unit/GraphPreviewWidgetTests.cpp)
add_graph_test(MainWindowTests unit/MainWindowTests.cpp)

add_graph_scenario(ScenarioSmallUndirected scenarios/ScenarioSmallUndirected.cpp)
add_graph_scenario(ScenarioDirectedExport scenarios/ScenarioDirectedExport.cpp)
add_graph_scenario(ScenarioFileMatrix scenarios/ScenarioFileMatrix.cpp)
add_graph_scenario(ScenarioInvalidFile scenarios/ScenarioInvalidFile.cpp)
add_graph_scenario(ScenarioLargeGraph scenarios/ScenarioLargeGraph.cpp)
