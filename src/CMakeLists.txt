# SPDX-License-Identifier: Apache-2.0
include(Sources.cmake)
find_package(Armadillo REQUIRED)

add_library(gpview_numerical_dependencies INTERFACE)
target_include_directories(gpview_numerical_dependencies INTERFACE
  "${CMAKE_CURRENT_SOURCE_DIR}" ${ARMADILLO_INCLUDE_DIRS})
target_link_libraries(gpview_numerical_dependencies INTERFACE ${ARMADILLO_LIBRARIES})
target_compile_features(gpview_numerical_dependencies INTERFACE cxx_std_17)

if(GPVIEW_BUILD_DESKTOP)
  find_package(VTK 9.0 REQUIRED COMPONENTS
    ChartsCore CommonCore CommonDataModel DomainsChemistry
    FiltersCore FiltersGeneral FiltersGeometry FiltersModeling FiltersSources
    IOChemistry IOImage IOOggTheora InteractionImage InteractionStyle
    InteractionWidgets RenderingAnnotation RenderingContextOpenGL2 RenderingCore
    RenderingFreeType RenderingLabel RenderingLOD RenderingOpenGL2 RenderingUI
    ViewsContext2D)

  # The UI uses base FLTK widgets; VTK owns its separate OpenGL window.
  set(FLTK_SKIP_FLUID TRUE)
  set(FLTK_SKIP_FORMS TRUE)
  set(FLTK_SKIP_IMAGES TRUE)
  set(FLTK_SKIP_OPENGL TRUE)
  find_package(FLTK CONFIG QUIET)
  if(TARGET fltk::fltk)
    set(FLTK_LIBRARIES fltk::fltk)
  elseif(TARGET fltk)
    set(FLTK_LIBRARIES fltk)
  else()
    find_package(FLTK MODULE REQUIRED)
  endif()

  add_library(gpview_desktop_dependencies INTERFACE)
  target_compile_definitions(gpview_desktop_dependencies INTERFACE GPVIEW_WITH_GUI=1)
  target_include_directories(gpview_desktop_dependencies INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/gui" "${CMAKE_CURRENT_SOURCE_DIR}/rendering"
    ${FLTK_INCLUDE_DIR} ${FLTK_INCLUDE_DIRS})
  target_link_libraries(gpview_desktop_dependencies INTERFACE
    gpview_numerical_dependencies ${FLTK_LIBRARIES} ${VTK_LIBRARIES})

  add_executable(gpview ${GPVIEW_SHARED_SOURCES} ${GPVIEW_DESKTOP_SOURCES})
  target_compile_definitions(gpview PRIVATE GPVIEW_VERSION="${PROJECT_VERSION}")
  target_link_libraries(gpview PRIVATE gpview_desktop_dependencies)
  vtk_module_autoinit(TARGETS gpview MODULES ${VTK_LIBRARIES})

  if(WIN32)
    enable_language(RC)
    target_sources(gpview PRIVATE ../resources/windows/gpview.rc)
    target_include_directories(gpview PRIVATE ../resources/windows)
  endif()
  if(APPLE)
    set_target_properties(gpview PROPERTIES
      MACOSX_BUNDLE TRUE OUTPUT_NAME GPView
      MACOSX_BUNDLE_INFO_PLIST "${PROJECT_SOURCE_DIR}/packaging/macos/Info.plist.in"
      MACOSX_BUNDLE_BUNDLE_NAME GPView
      MACOSX_BUNDLE_GUI_IDENTIFIER org.excitonresearch.gpview
      MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
      MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
      INSTALL_RPATH "@executable_path/../Frameworks")
    if(GPVIEW_MACOS_ICON)
      target_sources(gpview PRIVATE "${GPVIEW_MACOS_ICON}")
      set_source_files_properties("${GPVIEW_MACOS_ICON}" PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
      set_target_properties(gpview PROPERTIES MACOSX_BUNDLE_ICON_FILE GPView.icns)
    endif()
  elseif(UNIX)
    set_target_properties(gpview PROPERTIES INSTALL_RPATH "$ORIGIN/../lib")
    install(FILES ../packaging/linux/org.excitonresearch.gpview.desktop
      DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES ../packaging/icons/gpview.svg
      DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
    install(FILES ../packaging/icons/gpview.png
      DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps)
    install(FILES ../packaging/linux/org.excitonresearch.gpview.metainfo.xml
      DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
  endif()
  install(TARGETS gpview BUNDLE DESTINATION . RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

  if(APPLE AND GPVIEW_BUNDLE_DEPENDENCIES)
    set(GPVIEW_BUNDLE_SEARCH_DIRS "")
    foreach(dependency IN LISTS ARMADILLO_LIBRARIES FLTK_LIBRARIES VTK_LIBRARIES)
      if(TARGET "${dependency}")
        foreach(configuration IN ITEMS "" _RELEASE _RELWITHDEBINFO _DEBUG _NONE)
          get_target_property(location "${dependency}" "IMPORTED_LOCATION${configuration}")
          if(location AND IS_ABSOLUTE "${location}")
            get_filename_component(directory "${location}" DIRECTORY)
            list(APPEND GPVIEW_BUNDLE_SEARCH_DIRS "${directory}")
          endif()
        endforeach()
      elseif(IS_ABSOLUTE "${dependency}")
        get_filename_component(directory "${dependency}" DIRECTORY)
        list(APPEND GPVIEW_BUNDLE_SEARCH_DIRS "${directory}")
      endif()
    endforeach()
    list(REMOVE_DUPLICATES GPVIEW_BUNDLE_SEARCH_DIRS)
    configure_file(../packaging/macos/FixupBundle.cmake.in
      "${CMAKE_CURRENT_BINARY_DIR}/FixupBundle.cmake" @ONLY)
    install(SCRIPT "${CMAKE_CURRENT_BINARY_DIR}/FixupBundle.cmake")
  endif()
  if(APPLE)
    install(FILES ../LICENSE ../NOTICE
      DESTINATION GPView.app/Contents/Resources/licenses/gpview)
  else()
    install(FILES ../LICENSE ../NOTICE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/gpview)
  endif()
endif()

if(GPVIEW_BUILD_DYNAMICS)
  find_package(GSL REQUIRED)
  add_executable(gpview-dynamics ${GPVIEW_SHARED_SOURCES} ${GPVIEW_DYNAMICS_SOURCES})
  target_compile_definitions(gpview-dynamics PRIVATE GPVIEW_WITH_DYNAMICS=1)
  target_include_directories(gpview-dynamics PRIVATE dynamics)
  target_link_libraries(gpview-dynamics PRIVATE
    gpview_numerical_dependencies GSL::gsl GSL::gslcblas)
  install(TARGETS gpview-dynamics RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
  install(DIRECTORY dynamics/ping DESTINATION ${CMAKE_INSTALL_DATADIR}/gpview/dynamics)
  target_compile_definitions(gpview-dynamics PRIVATE
    GPVIEW_INSTALLED_DYNAMICS_DATA_DIR="${CMAKE_INSTALL_FULL_DATADIR}/gpview/dynamics")
endif()
