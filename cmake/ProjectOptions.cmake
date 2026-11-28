option(ENABLE_SANITIZERS
"Enable Address and UndefinedBehavior sanitizers in Debug builds"
ON
)

add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_20)

# Compiler warnings
target_compile_options(project_options INTERFACE
  "$<$<CXX_COMPILER_ID:MSVC>:/W4>"
  "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic>"
)

# Sanitizers (GCC / Clang in Debug builds only)
if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(project_options INTERFACE
      "$<$<CONFIG:Debug>:-fsanitize=address,undefined;-fno-omit-frame-pointer>"
  )
  target_link_options(project_options INTERFACE
    "$<$<CONFIG:Debug>:-fsanitize=address,undefined>"
  )
endif()
