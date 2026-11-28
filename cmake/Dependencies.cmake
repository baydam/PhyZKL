include(FetchContent)

set(RAYLIB_VERSION 6.2)
set(GIT_REPOSITORY https://github.com/raysan5/raylib)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Force native Wayland backend on GNOME Wayland
if(UNIX AND NOT APPLE)
  set(GLFW_BUILD_WAYLAND ON CACHE BOOL "" FORCE)
  set(GLFW_BUILD_X11 OFF CACHE BOOL "" FORCE)
endif()

FetchContent_Declare(
  raylib
  URL ${GIT_REPOSITORY}/archive/refs/tags/${RAYLIB_VERSION}.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(raylib)
