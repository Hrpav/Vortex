add_executable(test_engine_info test_engine_info.cpp)
target_link_libraries(test_engine_info PRIVATE vortex_core vortex_warnings)
add_test(NAME engine_info COMMAND test_engine_info)

# Checks that the real executable starts and prints its banner.
add_test(NAME startup COMMAND vortex)
set_tests_properties(startup PROPERTIES PASS_REGULAR_EXPRESSION "Vortex ${PROJECT_VERSION}")
