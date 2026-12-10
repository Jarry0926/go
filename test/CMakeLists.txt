find_package(GTest CONFIG REQUIRED)

enable_testing()

add_executable(unit_tests PRIVATE
    test_liberty_set.cpp
)

target_include_libraries(unit_tests PRIVATE
    go_objs
    GTest::gtest_main
)

