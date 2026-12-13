cmake_minimum_required(VERSION 3.16)
project(sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write build/compile_commands.json so the editor (clangd) knows include paths like Eigen
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Web build (emcmake, see scripts/build_web.sh): only the tenmin/ sims, as .html/.js/.wasm.
# raylib is fetched and built for PLATFORM_WEB; Eigen is header-only, so it is just an include path.
# MuJoCo is skipped. return() at the end leaves the native build below untouched.
if(EMSCRIPTEN)
  include(FetchContent)
  set(PLATFORM Web CACHE STRING "" FORCE)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(raylib)

  set(EIGEN3_INCLUDE_DIR "/usr/include/eigen3" CACHE PATH "Eigen headers (the folder holding Eigen/)")

  set(CMAKE_EXECUTABLE_SUFFIX ".html")
  file(GLOB TENMIN_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/tenmin/*")
  foreach(dir ${TENMIN_DIRS})
    if(IS_DIRECTORY "${dir}" AND EXISTS "${dir}/main.cpp")
      file(SIZE "${dir}/main.cpp" sz)
      if(sz GREATER 0)
        get_filename_component(name "${dir}" NAME)
        add_executable(${name} "${dir}/main.cpp")
        target_include_directories(${name} PRIVATE "${EIGEN3_INCLUDE_DIR}")
        target_link_libraries(${name} PRIVATE raylib)
        # ASYNCIFY lets the plain while (!WindowShouldClose()) loops yield to the browser
        target_link_options(${name} PRIVATE
          -sUSE_GLFW=3 -sASYNCIFY -sALLOW_MEMORY_GROWTH=1
          "--shell-file=${CMAKE_SOURCE_DIR}/scripts/web_shell.html")
        set_target_properties(${name} PROPERTIES LINK_DEPENDS "${CMAKE_SOURCE_DIR}/scripts/web_shell.html")
      endif()
    endif()
  endforeach()
  return()
endif()

# MuJoCo release extracted outside the repo (override with -DMUJOCO_DIR=...)
set(MUJOCO_DIR "$ENV{HOME}/tools/mujoco" CACHE PATH "MuJoCo install directory")

find_path(MUJOCO_INCLUDE_DIR mujoco/mujoco.h
  PATHS "${MUJOCO_DIR}/include" NO_DEFAULT_PATH REQUIRED)
find_library(MUJOCO_LIBRARY mujoco
  PATHS "${MUJOCO_DIR}/lib" NO_DEFAULT_PATH REQUIRED)
get_filename_component(MUJOCO_LIB_DIR "${MUJOCO_LIBRARY}" DIRECTORY)

add_library(mujoco::mujoco SHARED IMPORTED)
set_target_properties(mujoco::mujoco PROPERTIES
  IMPORTED_LOCATION "${MUJOCO_LIBRARY}"
  INTERFACE_INCLUDE_DIRECTORIES "${MUJOCO_INCLUDE_DIR}")

# Embed the MuJoCo lib dir so binaries run without LD_LIBRARY_PATH
set(CMAKE_BUILD_RPATH "${MUJOCO_LIB_DIR}")
set(CMAKE_INSTALL_RPATH "${MUJOCO_LIB_DIR}")

# Only build folders whose main.cpp is non-empty (empty = not started yet)
function(has_main dir out)
  set(${out} FALSE PARENT_SCOPE)
  if(IS_DIRECTORY "${dir}" AND EXISTS "${dir}/main.cpp")
    file(SIZE "${dir}/main.cpp" sz)
    if(sz GREATER 0)
      set(${out} TRUE PARENT_SCOPE)
    endif()
  endif()
endfunction()

# MuJoCo sims: one executable per sims/<name>/main.cpp
file(GLOB SIM_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/sims/*")
foreach(dir ${SIM_DIRS})
  has_main("${dir}" ok)
  if(ok)
    get_filename_component(name "${dir}" NAME)
    add_executable(${name} "${dir}/main.cpp")
    target_link_libraries(${name} PRIVATE mujoco::mujoco)
  endif()
endforeach()

# Ten Minute Physics, written from scratch: raylib draws, Eigen does vector math.
# Targets are named tenmin_<episode>, e.g. tenmin_01_cannonball2d
find_package(raylib QUIET)
find_package(Eigen3 QUIET NO_MODULE)
if(raylib_FOUND AND TARGET Eigen3::Eigen)
  file(GLOB TENMIN_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/tenmin/*")
  foreach(dir ${TENMIN_DIRS})
    has_main("${dir}" ok)
    if(ok)
      get_filename_component(name "${dir}" NAME)
      add_executable(tenmin_${name} "${dir}/main.cpp")
      target_link_libraries(tenmin_${name} PRIVATE raylib Eigen3::Eigen)
    endif()
  endforeach()
else()
  message(WARNING "raylib or Eigen3 not found - skipping tenmin/ targets (sudo pacman -S raylib eigen)")
endif()
