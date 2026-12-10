find_package(GTest CONFIG REQUIRED)

enable_testing()

add_executable(unit_tests
    test_liberty_set.cpp
)

target_link_libraries(unit_tests PRIVATE
    go_objs
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)

