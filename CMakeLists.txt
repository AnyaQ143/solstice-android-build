cmake_minimum_required(VERSION 3.22)
project(solstice CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(solstice SHARED
    src/SolsticeJNI.cpp
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_tables.cpp
    imgui/backends/imgui_impl_opengl3.cpp
)

target_include_directories(solstice PRIVATE
    imgui
    imgui/backends
)

target_link_libraries(solstice android EGL GLESv3 log)
