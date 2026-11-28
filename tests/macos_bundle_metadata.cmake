# SPDX-License-Identifier: Apache-2.0
# Exercise CMake's real bundle parser; this does not execute a Mac binary.
set(MACOSX_BUNDLE_EXECUTABLE_NAME GPView)
set(MACOSX_BUNDLE_SHORT_VERSION_STRING 1.2.1)
set(MACOSX_BUNDLE_BUNDLE_VERSION 1.2.1)
set(MACOSX_BUNDLE_ICON_FILE GPView.icns)
set(bundle "${GPVIEW_TEST_DIR}/GPView.app")
file(MAKE_DIRECTORY "${bundle}/Contents/MacOS")
file(WRITE "${bundle}/Contents/MacOS/GPView" "metadata test fixture\n")
# The template uses CMake's ${...} substitution, as MACOSX_BUNDLE does.
configure_file("${GPVIEW_SOURCE_DIR}/packaging/macos/Info.plist.in"
  "${bundle}/Contents/Info.plist")
include(BundleUtilities)
get_bundle_and_executable("${bundle}" actual_bundle executable valid)
if(NOT valid OR NOT executable STREQUAL "${bundle}/Contents/MacOS/GPView")
  message(FATAL_ERROR "CMake could not resolve the app executable: ${executable}")
endif()
