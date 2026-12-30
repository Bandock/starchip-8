# CMakeList.txt : CMake project for starchip-8, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.28)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("starchip-8" VERSION 0.1 LANGUAGES C CXX)

find_package(Threads REQUIRED)
find_package(fmt REQUIRED)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
find_package(msbtfont REQUIRED)

option(ENABLE_OPENGL21_SUPPORT "Enables OpenGL 2.1 support. (Disables all OpenGL ES support)")
option(ENABLE_OPENGL33_SUPPORT "Enables OpenGL 3.3 support. (Disables all OpenGL ES support)")
option(ENABLE_OPENGLES2_SUPPORT "Enables OpenGL ES 2.0 support.")
option(ENABLE_OPENGLES3_SUPPORT "Enables OpenGL ES 3.0 support. (Disables OpenGL ES 2.0 support)")

list(APPEND RENDERER_SUPPORT_SOURCES "src/opengl33/renderer.cpp" "src/opengl21/renderer.cpp")

if (ENABLE_OPENGL21_SUPPORT OR ENABLE_OPENGL33_SUPPORT OR ENABLE_OPENGLES2_SUPPORT OR ENABLE_OPENGLES3_SUPPORT)
  find_package(OpenGL REQUIRED)
  set(OpenGL_LIB OpenGL::GL)
  if (ENABLE_OPENGL21_SUPPORT OR ENABLE_OPENGL33_SUPPORT)
    find_package(GLEW REQUIRED)
    set(GLEW_LIB GLEW::glew)
    set(OPENGL_SUPPORT_INCLUDE "GL/glew.h")
  endif ()
endif ()

if (ENABLE_OPENGL33_SUPPORT)
  set(OPENGL33_SUPPORT true)
  list(APPEND RENDERER_TYPE_SUPPORT "OpenGL_33")
  list(LENGTH RENDERER_TYPE_SUPPORT RENDERER_TYPE_COUNT)
  string(APPEND RENDERER_TYPE_SUPPORT_STR "RendererType::OpenGL_33")
else ()
  set(OPENGL33_SUPPORT false)
endif ()

if (ENABLE_OPENGL21_SUPPORT)
  set(OPENGL21_SUPPORT true)
  list(APPEND RENDERER_TYPE_SUPPORT "OpenGL_21")
  list(LENGTH RENDERER_TYPE_SUPPORT RENDERER_TYPE_COUNT)
  if (RENDERER_TYPE_COUNT GREATER 1)
    string(APPEND RENDERER_TYPE_SUPPORT_STR ", ")
  endif ()
  string(APPEND RENDERER_TYPE_SUPPORT_STR "RendererType::OpenGL_21")
else ()
  set(OPENGL21_SUPPORT false)
endif ()

if (NOT ENABLE_OPENGL21_SUPPORT AND NOT ENABLE_OPENGL33_SUPPORT)
  if (ENABLE_OPENGLES3_SUPPORT)
    set(OPENGLES3_SUPPORT true)
    list(APPEND RENDERER_TYPE_SUPPORT "OpenGLES_3")
    list(LENGTH RENDERER_TYPE_SUPPORT RENDERER_TYPE_COUNT)
    string(APPEND RENDERER_TYPE_SUPPORT_STR "RendererType::OpenGLES_3")
  else ()
    set(OPENGLES3_SUPPORT false)
  endif ()

  if (ENABLE_OPENGLES2_SUPPORT AND NOT ENABLE_OPENGLES3_SUPPORT)
    set(OPENGLES2_SUPPORT true)
    list(APPEND RENDERER_TYPE_SUPPORT "OpenGLES_2")
    list(LENGTH RENDERER_TYPE_SUPPORT RENDERER_TYPE_COUNT)
    if (RENDERER_TYPE_COUNT GREATER 1)
      string(APPEND RENDERER_TYPE_SUPPORT_STR ", ")
    endif ()
    string(APPEND RENDERER_TYPE_SUPPORT_STR "RendererType::OpenGLES_2")
    set(OPENGL_SUPPORT_INCLUDE, "GLES2/gl.h\nGLES2/glext.h")
  else ()
    set(OPENGLES2_SUPPORT false)
  endif ()
else ()
  set(OPENGLES3_SUPPORT false)
  set(OPENGLES2_SUPPORT false)
endif ()

set(CHIP8_CORE "CHIP-8" CACHE STRING "Core to use for the final executable.")
set_property(CACHE CHIP8_CORE PROPERTY STRINGS 
"CHIP-8;CHIP-8 ADSR;CHIP-8X;SUPERCHIP V1.0;SUPERCHIP V1.1;XO-CHIP")

if (CHIP8_CORE STREQUAL "CHIP-8")
  set(CHIP8_CORE_INCLUDE "chip8.hpp")
  set(CHIP8_CORE_NAMESPACE "CHIP8")
  set(CHIP8_FEATURE_PLANE_SUPPORT false)
  set(CHIP8_FEATURE_ADSR_SUPPORT false)
elseif (CHIP8_CORE STREQUAL "CHIP-8 ADSR")
  set(CHIP8_CORE_INCLUDE "chip8_adsr.hpp")
  set(CHIP8_CORE_NAMESPACE "CHIP8_ADSR")
  set(CHIP8_FEATURE_PLANE_SUPPORT false)
  set(CHIP8_FEATURE_ADSR_SUPPORT true)
elseif (CHIP8_CORE STREQUAL "CHIP-8X")
  set(CHIP8_CORE_INCLUDE "chip8x.hpp")
  set(CHIP8_CORE_NAMESPACE "CHIP8X")
  set(CHIP8_FEATURE_PLANE_SUPPORT false)
  set(CHIP8_FEATURE_ADSR_SUPPORT false)
endif ()

option(ENABLE_VIP_VF_RESET "Enables certain instructions to reset the VF register upon execution." ON)
option(ENABLE_CHIP48_SHIFT "Enables CHIP-48 behavior for bitwise shifts." OFF)
option(ENABLE_CHIP48_LOADSTORE "Enables CHIP-48 behavior for load and store instructions." OFF)
option(ENABLE_VIP_DISPLAY_INTERRUPT "Enables COSMAC VIP's Display Interrupt behavior." OFF)
option(ENABLE_VIP_CLIPPING "Enables COSMAC VIP's display clipping behavior." ON)
option(ENABLE_VIP_KEY_HANDLING "Enables COSMAC VIP style key behavior (1 key at a time)." OFF)

if (ENABLE_VIP_VF_RESET)
  set(CHIP8_MODIFIER_VIP_VF_RESET true)
else ()
  set(CHIP8_MODIFIER_VIP_VF_RESET false)
endif ()

if (ENABLE_CHIP48_SHIFT)
  set(CHIP8_MODIFIER_CHIP48_SHIFT true)
else ()
  set(CHIP8_MODIFIER_CHIP48_SHIFT false)
endif ()

if (ENABLE_CHIP48_LOADSTORE)
  set(CHIP8_MODIFIER_CHIP48_LOADSTORE true)
else ()
  set(CHIP8_MODIFIER_CHIP48_LOADSTORE false)
endif ()

if (ENABLE_VIP_DISPLAY_INTERRUPT)
  set(CHIP8_MODIFIER_VIP_DISPLAY_INTERRUPT true)
else ()
  set(CHIP8_MODIFIER_VIP_DISPLAY_INTERRUPT false)
endif ()

if (ENABLE_VIP_CLIPPING)
  set(CHIP8_MODIFIER_VIP_CLIPPING true)
else ()
  set(CHIP8_MODIFIER_VIP_CLIPPING false)
endif ()

if (ENABLE_VIP_KEY_HANDLING)
  set(CHIP8_MODIFIER_VIP_KEY_HANDLING true)
else ()
  set(CHIP8_MODIFIER_VIP_KEY_HANDLING false)
endif()

set(CHIP8_DISPLAY_STANDARD "NTSC" CACHE STRING "Display Standard to use for the final executable (affects CHIP-8's refresh rate as well as all the timers).")
set_property(CACHE CHIP8_DISPLAY_STANDARD PROPERTY STRINGS
"NTSC;PAL")

if (CHIP8_DISPLAY_STANDARD STREQUAL "NTSC")
  set(CHIP8_DISPLAY_TIMING 60)
elseif (CHIP8_DISPLAY_STANDARD STREQUAL "PAL")
  set(CHIP8_DISPLAY_TIMING 50)
endif ()

set(CHIP8_FONT "VIP" CACHE STRING "Font to use in conjunction with the core.")
set_property(CACHE CHIP8_FONT PROPERTY STRINGS
"VIP")

if (CHIP8_FONT STREQUAL "VIP")
  set(CHIP8_FONT_INCLUDE "vip.hpp")
endif ()

# Add source to this project's executable.
add_executable (starchip-8 "src/starchip-8.cpp" "${RENDERER_SUPPORT_SOURCES}")
configure_file(include/renderer_support.hpp.in ${PROJECT_SOURCE_DIR}/include/renderer_support.hpp @ONLY)
configure_file(include/timing.hpp.in ${PROJECT_SOURCE_DIR}/include/timing.hpp @ONLY)
configure_file(include/current_core.hpp.in ${PROJECT_SOURCE_DIR}/include/current_core.hpp @ONLY)
configure_file(include/opengl_base.hpp.in ${PROJECT_SOURCE_DIR}/include/opengl_base.hpp @ONLY)
target_include_directories (starchip-8 PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(starchip-8 PRIVATE fmt::fmt SDL3::SDL3 "${OpenGL_LIB}" "${GLEW_LIB}" Threads::Threads msbtfont::msbtfont)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET starchip-8 PROPERTY CXX_STANDARD 23)
endif()

# TODO: Add tests and install targets if needed.
