foreach(name IN ITEMS engine_info types fen bitboard board attacks board_printer move make_move movegen)
    add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE vortex_core vortex_warnings)
    add_test(NAME ${name} COMMAND test_${name})
endforeach()

# Checks that the real executable starts and prints its banner.
add_test(NAME startup COMMAND vortex)
set_tests_properties(startup PROPERTIES PASS_REGULAR_EXPRESSION "Vortex ${PROJECT_VERSION}")

add_test(NAME invalid_fen COMMAND vortex "not a fen")
set_tests_properties(invalid_fen PROPERTIES WILL_FAIL TRUE)

add_test(NAME checkmate_status COMMAND vortex "R5k1/5ppp/8/8/8/8/8/4K3 b - - 0 1")
set_tests_properties(checkmate_status PROPERTIES PASS_REGULAR_EXPRESSION "Checkmate")
