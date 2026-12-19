cmake_minimum_required(VERSION 3.22)
project(solstice CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(solstice SHARED
    src/SolsticeJNI.cpp
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_tables.cpp
    imgui/backends/imgui_impl_opengl3.cpp
    src/Features/GUI/ModernDropdown.cpp
    src/Features/Modules/Module.cpp
    src/Features/Modules/ModuleManager.cpp
    src/Features/Modules/Setting.cpp
    src/Features/Modules/Visual/ClickGui.cpp
    src/Features/Modules/Visual/Arraylist.cpp
    src/Features/Modules/Visual/Interface.cpp
    src/Features/Modules/Visual/Watermark.cpp
    src/Features/Modules/Visual/Notifications.cpp
    src/Features/FeatureManager.cpp
    src/Utils/FontHelper.cpp
    src/Utils/EmbeddedFonts.cpp
    src/Utils/Keyboard.cpp
    src/Utils/StringUtils.cpp
    src/Utils/MiscUtils/ImRenderUtils.cpp
    src/Utils/MiscUtils/ColorUtils.cpp
    src/Utils/MiscUtils/MathUtils.cpp
)

target_compile_definitions(solstice PRIVATE IMGUI_DEFINE_MATH_OPERATORS)
target_compile_options(solstice PRIVATE -include ${CMAKE_SOURCE_DIR}/src/pch_fix.hpp)

target_include_directories(solstice PRIVATE
    ${CMAKE_SOURCE_DIR}/imgui
    ${CMAKE_SOURCE_DIR}/imgui/backends
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/include
    ${CMAKE_SOURCE_DIR}/src/Utils
)

target_link_libraries(solstice android EGL GLESv3 log)
