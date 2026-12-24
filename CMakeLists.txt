cmake_minimum_required(VERSION 3.25)
project(PhysicsLab
  VERSION 0.1.0
  DESCRIPTION "Physics Lab"
  LANGUAGES C CXX
)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # Required for Zed / clangd autocomplete

include(cmake/ProjectOptions.cmake)
include(cmake/Dependencies.cmake)

# 1. Core library (no Raylib)
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "src/core/*.cpp")
add_library(core STATIC ${CORE_SOURCES})
target_include_directories(core PUBLIC include)
target_link_libraries(core PRIVATE project_options)

# 2. Visualizer executable (links core + Raylib)
add_executable(visualizer
apps/visualizer/main.cpp
apps/visualizer/scenes/oscillator_scene.cpp
)
target_link_libraries(visualizer PRIVATE
  core
  raylib
  rlimgui
  implot
  project_options
)


if(CMAKE_EXPORT_COMPILE_COMMANDS)
  execute_process(
    COMMAND ${CMAKE_COMMAND} -E create_symlink
      ${CMAKE_BINARY_DIR}/compile_commands.json
      ${CMAKE_SOURCE_DIR}/compile_commands.json
  )
endif()

include(CTest)

if(BUILD_TESTING)
  add_executable(tests
        tests/test_vec2.cpp
        tests/test_integrators.cpp
    )

  target_link_libraries(tests PRIVATE
        core
        Catch2::Catch2WithMain
        project_options
    )

  list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
  include(Catch)
  catch_discover_tests(tests)
endif()
