# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.16)
project(GPView VERSION 1.2.1 LANGUAGES C CXX)

option(GPVIEW_BUILD_DESKTOP "Build the FLTK and VTK desktop application" ON)
option(GPVIEW_BUILD_DYNAMICS "Build the Linux dynamics command-line application" OFF)
option(GPVIEW_BUNDLE_DEPENDENCIES "Bundle macOS application runtime libraries during installation" OFF)
set(GPVIEW_MACOS_ICON "" CACHE FILEPATH "Optional .icns application icon")
set(GPVIEW_BUNDLE_SEARCH_DIRS "" CACHE STRING "Additional macOS runtime dependency directories")

if(NOT GPVIEW_BUILD_DESKTOP AND NOT GPVIEW_BUILD_DYNAMICS)
  message(FATAL_ERROR "Enable GPVIEW_BUILD_DESKTOP or GPVIEW_BUILD_DYNAMICS.")
endif()
if(GPVIEW_BUILD_DYNAMICS AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
  message(FATAL_ERROR "The dynamics workflows currently require Linux.")
endif()

include(GNUInstallDirs)
include(CTest)
add_subdirectory(src)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
