cmake_minimum_required(VERSION 3.16)

project(GraphVisualizer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if(MSVC)
    add_compile_options(/Zc:__cplusplus)
    if(EXISTS "C:/Qt/6.8.2/msvc2022_64/lib/cmake/Qt6")
        list(PREPEND CMAKE_PREFIX_PATH "C:/Qt/6.8.2/msvc2022_64")
    endif()
elseif(MINGW)
    if(EXISTS "C:/Qt/6.8.2/mingw_64/lib/cmake/Qt6")
        list(PREPEND CMAKE_PREFIX_PATH "C:/Qt/6.8.2/mingw_64")
    endif()
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(GraphVisualizerCore STATIC)

target_sources(GraphVisualizerCore PRIVATE
    src/MainWindow.cpp
    src/GraphBuilder.cpp
    src/MatrixFileParser.cpp
    src/LayoutEngine.cpp
    src/SvgRenderer.cpp
    src/GraphPreviewWidget.cpp
    include/GraphVisualizer/MainWindow.h
    include/GraphVisualizer/GraphTypes.h
    include/GraphVisualizer/GraphBuilder.h
    include/GraphVisualizer/MatrixFileParser.h
    include/GraphVisualizer/LayoutEngine.h
    include/GraphVisualizer/SvgRenderer.h
    include/GraphVisualizer/GraphPreviewWidget.h
)

target_include_directories(GraphVisualizerCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(GraphVisualizerCore PUBLIC Qt6::Widgets)

add_executable(GraphVisualizer src/main.cpp)
target_link_libraries(GraphVisualizer PRIVATE GraphVisualizerCore)

install(TARGETS GraphVisualizer
    RUNTIME DESTINATION bin
)

enable_testing()
add_subdirectory(tests)
