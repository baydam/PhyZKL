cmake_minimum_required(VERSION 3.24)
project(PhysicsLab
  VERSION 0.1.0
  DESCRIPTION "Physics Lab"
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Required for Zed / clangd autocomplete

include(cmake/Dependencies.cmake)

# 1. Core library (no Raylib)
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "src/core/*.cpp")
add_library(core STATIC ${CORE_SOURCES})
target_include_directories(core PUBLIC include)
target_compile_options(core PRIVATE -Wall -Wextra -Wpedantic)

# 2. Visualizer executable (links core + Raylib)
add_executable(visualizer apps/visualizer/main.cpp)
target_link_libraries(visualizer PRIVATE core raylib)
target_compile_options(visualizer PRIVATE -Wall -Wextra -Wpedantic)


if(CMAKE_EXPORT_COMPILE_COMMANDS)
  execute_process(
    COMMAND ${CMAKE_COMMAND} -E create_symlink
      ${CMAKE_BINARY_DIR}/compile_commands.json
      ${CMAKE_SOURCE_DIR}/compile_commands.json
  )
endif()
