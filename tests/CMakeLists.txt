# SPDX-License-Identifier: Apache-2.0
add_executable(cube_regression
  cube_regression.cpp
  ../src/GenFunc.cpp ../src/ReadG09Cube.cpp ../src/WriteG09Cube.cpp)
target_link_libraries(cube_regression PRIVATE gpview_numerical_dependencies)
add_test(NAME cube_regression COMMAND cube_regression "${CMAKE_CURRENT_BINARY_DIR}")

if(GPVIEW_BUILD_DESKTOP)
  add_test(NAME desktop_help COMMAND gpview --help)
  set_tests_properties(desktop_help PROPERTIES PASS_REGULAR_EXPRESSION "Usage: gpview")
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
