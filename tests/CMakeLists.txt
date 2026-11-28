# SPDX-License-Identifier: Apache-2.0
add_test(NAME macos_bundle_metadata
  COMMAND "${CMAKE_COMMAND}"
    "-DGPVIEW_SOURCE_DIR=${PROJECT_SOURCE_DIR}"
    "-DGPVIEW_TEST_DIR=${CMAKE_CURRENT_BINARY_DIR}/macos-metadata"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/macos_bundle_metadata.cmake")

add_executable(linear_algebra_regression linear_algebra_regression.cpp)
target_link_libraries(linear_algebra_regression PRIVATE gpview_numerical_dependencies)
add_test(NAME linear_algebra_regression COMMAND linear_algebra_regression)

add_executable(cube_regression
  cube_regression.cpp
  ../src/GenFunc.cpp ../src/ReadG09Cube.cpp ../src/WriteG09Cube.cpp)
target_link_libraries(cube_regression PRIVATE gpview_numerical_dependencies)
add_test(NAME cube_regression COMMAND cube_regression "${CMAKE_CURRENT_BINARY_DIR}")

if(GPVIEW_BUILD_DESKTOP)
  add_test(NAME desktop_help COMMAND gpview --help)
  set_tests_properties(desktop_help PROPERTIES PASS_REGULAR_EXPRESSION "Usage: gpview")
  add_test(NAME desktop_version COMMAND gpview --version)
  set_tests_properties(desktop_version PROPERTIES PASS_REGULAR_EXPRESSION "GPView ${PROJECT_VERSION}")
  add_executable(video_export_regression video_export_regression.cpp ../src/rendering/Image2AVI.cpp)
  target_link_libraries(video_export_regression PRIVATE gpview_desktop_dependencies)
  add_test(NAME video_export_regression COMMAND video_export_regression "${CMAKE_CURRENT_BINARY_DIR}")
endif()

if(GPVIEW_BUILD_DYNAMICS)
  add_executable(workflow_parameters workflow_parameters.cpp)
  target_compile_features(workflow_parameters PRIVATE cxx_std_17)
  target_include_directories(workflow_parameters PRIVATE ../src/dynamics)
  add_test(NAME workflow_parameters
    COMMAND workflow_parameters "${CMAKE_CURRENT_BINARY_DIR}/parameters-test.txt")
  add_test(NAME dynamics_help COMMAND gpview-dynamics --help)
  set_tests_properties(dynamics_help PROPERTIES PASS_REGULAR_EXPRESSION "1215:")
  add_test(NAME dynamics_missing_arguments COMMAND gpview-dynamics)
  set_tests_properties(dynamics_missing_arguments PROPERTIES WILL_FAIL TRUE)
endif()
