include(FetchContent)

set(RAYLIB_VERSION 6.2)
set(RAYLIB_REPO https://github.com/raysan5/raylib)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Force native Wayland backend on GNOME Wayland
if(UNIX AND NOT APPLE)
  set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)
  set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
  raylib
  URL ${RAYLIB_REPO}/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_Declare(
  imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.93.1-docking
  GIT_SHALLOW TRUE
)

FetchContent_Declare(
  rlimgui
  GIT_REPOSITORY https://github.com/raylib-extras/rlImGui
  GIT_TAG main
  GIT_SHALLOW TRUE
)

FetchContent_Declare(
implot
  GIT_REPOSITORY https://github.com/epezent/implot.git
  GIT_TAG v1.1
  GIT_SHALLOW TRUE
)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
  GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(
  raylib
  imgui
  rlimgui
  implot
  Catch2
)

# Add imGui library
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})
# Add rlImGui library
add_library(rlimgui STATIC
    ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)
target_include_directories(rlimgui PUBLIC ${rlimgui_SOURCE_DIR})
target_link_libraries(rlimgui PUBLIC raylib imgui)
# Add imPlot library
add_library(implot STATIC
    ${implot_SOURCE_DIR}/implot.cpp
    ${implot_SOURCE_DIR}/implot_items.cpp
    ${implot_SOURCE_DIR}/implot_demo.cpp
)
target_include_directories(implot PUBLIC ${implot_SOURCE_DIR})
target_link_libraries(implot PUBLIC imgui)
