cmake_minimum_required(VERSION 3.16)
project(sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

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

# One executable per sims/<name>/main.cpp
file(GLOB SIM_DIRS LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/sims/*")
foreach(dir ${SIM_DIRS})
  if(IS_DIRECTORY "${dir}" AND EXISTS "${dir}/main.cpp")
    get_filename_component(name "${dir}" NAME)
    add_executable(${name} "${dir}/main.cpp")
    target_link_libraries(${name} PRIVATE mujoco::mujoco)
  endif()
endforeach()
