# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.16)
if(NOT GPVIEW_EXECUTABLE OR NOT GPVIEW_DESTINATION OR NOT GPVIEW_DLL_DIRECTORIES)
  message(FATAL_ERROR "Set GPVIEW_EXECUTABLE, GPVIEW_DESTINATION and GPVIEW_DLL_DIRECTORIES")
endif()
if(GPVIEW_OBJDUMP)
  set(CMAKE_GET_RUNTIME_DEPENDENCIES_PLATFORM windows+pe)
  set(CMAKE_GET_RUNTIME_DEPENDENCIES_TOOL objdump)
  set(CMAKE_GET_RUNTIME_DEPENDENCIES_COMMAND "${GPVIEW_OBJDUMP}")
endif()
# Windows API sets and operating-system DLLs are supplied by Windows itself.
# Compiler, VTK, FLTK and numerical DLLs are resolved and copied recursively.
set(system_dlls
  advapi32 avifil32 bcrypt bcryptprimitives cabinet cfgmgr32 comctl32 comdlg32 crypt32
  d3d11 dbghelp dnsapi dwmapi dwrite dxgi gdi32 gdiplus glu32 imm32 iphlpapi kernel32 kernelbase
  mpr msimg32 msvcrt netapi32 normaliz ntdll ole32 oleacc oleaut32 opengl32
  powrprof propsys psapi rpcrt4 secur32 setupapi shell32 shlwapi ucrtbase
  user32 userenv usp10 uxtheme version winhttp wininet winmm wintrust wldap32
  ws2_32 wtsapi32)
set(exclusions "^[Aa][Pp][Ii]-[Mm][Ss]-" "^[Ee][Xx][Tt]-[Mm][Ss]-")
foreach(dll IN LISTS system_dlls)
  # CMake normalizes PE dependency names to lower case before matching.
  list(APPEND exclusions "^${dll}\\.dll$")
endforeach()
list(APPEND exclusions "^winspool\\.drv$")
file(MAKE_DIRECTORY "${GPVIEW_DESTINATION}")
if(NOT CMAKE_HOST_WIN32)
  # PE imports are case insensitive; the cross-build filesystem is not.
  # Prefer the first explicit SDK directory when an override is supplied.
  set(alias_directory "${GPVIEW_DESTINATION}/.runtime-search")
  file(MAKE_DIRECTORY "${alias_directory}")
  foreach(directory IN LISTS GPVIEW_DLL_DIRECTORIES)
    file(GLOB dlls "${directory}/*.[dD][lL][lL]")
    foreach(library IN LISTS dlls)
      get_filename_component(name "${library}" NAME)
      string(TOLOWER "${name}" name)
      if(NOT EXISTS "${alias_directory}/${name}")
        file(CREATE_LINK "${library}" "${alias_directory}/${name}" SYMBOLIC)
      endif()
    endforeach()
  endforeach()
  set(GPVIEW_DLL_DIRECTORIES "${alias_directory}")
endif()
file(GET_RUNTIME_DEPENDENCIES
  EXECUTABLES "${GPVIEW_EXECUTABLE}"
  DIRECTORIES ${GPVIEW_DLL_DIRECTORIES}
  RESOLVED_DEPENDENCIES_VAR resolved
  UNRESOLVED_DEPENDENCIES_VAR unresolved
  CONFLICTING_DEPENDENCIES_PREFIX conflicts
  PRE_EXCLUDE_REGEXES ${exclusions})
if(unresolved)
  message(FATAL_ERROR "Missing Windows runtime DLLs: ${unresolved}")
endif()
if(conflicts_FILENAMES)
  message(FATAL_ERROR "Conflicting Windows runtime DLLs: ${conflicts_FILENAMES}")
endif()
file(WRITE "${GPVIEW_DESTINATION}/runtime-paths.txt" "")
foreach(library IN LISTS resolved)
  # No operating-system implementation, including a Wine substitute, is shipped.
  if(library MATCHES "[Ww][Ii][Nn][Dd][Oo][Ww][Ss]/[Ss][Yy][Ss][Tt][Ee][Mm]32/")
    message(FATAL_ERROR "Unexpected dependency from System32: ${library}")
  endif()
  get_filename_component(name "${library}" NAME)
  configure_file("${library}" "${GPVIEW_DESTINATION}/${name}" COPYONLY)
  file(APPEND "${GPVIEW_DESTINATION}/runtime-paths.txt" "${library}\n")
endforeach()
if(alias_directory)
  file(REMOVE_RECURSE "${alias_directory}")
endif()
