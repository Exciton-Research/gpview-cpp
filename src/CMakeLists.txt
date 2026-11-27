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
  find_package(FLTK REQUIRED)

  add_executable(gpview ${GPVIEW_SHARED_SOURCES} ${GPVIEW_DESKTOP_SOURCES})
  target_compile_definitions(gpview PRIVATE GPVIEW_WITH_GUI=1)
  target_include_directories(gpview PRIVATE
    gui rendering ${FLTK_INCLUDE_DIR} ${FLTK_INCLUDE_DIRS})
  target_link_libraries(gpview PRIVATE
    gpview_numerical_dependencies ${FLTK_LIBRARIES} ${VTK_LIBRARIES})
  vtk_module_autoinit(TARGETS gpview MODULES ${VTK_LIBRARIES})

  if(WIN32)
    enable_language(RC)
    target_sources(gpview PRIVATE ../resources/windows/gpview.rc)
    target_include_directories(gpview PRIVATE ../resources/windows)
  endif()
  install(TARGETS gpview RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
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
