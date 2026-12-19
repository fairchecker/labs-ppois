cmake_minimum_required(VERSION 3.21)
project(generics VERSION 1.0.0 LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/../cmake")
include(Common)
include(Coverage)
include(Testing)

add_library(generics_lib STATIC src/console_app.cpp)
target_include_directories(generics_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
ppois_set_cxx_standard(generics_lib)
ppois_enable_warnings(generics_lib)

add_executable(generics src/main.cpp)
target_link_libraries(generics PRIVATE generics_lib)
ppois_set_cxx_standard(generics)
ppois_enable_warnings(generics)

if(BUILD_TESTING)
    enable_testing()
    ppois_setup_googletest()
    add_executable(test_generics tests/test_sort.cpp tests/test_graph.cpp tests/test_cli.cpp)
    target_link_libraries(test_generics PRIVATE generics_lib)
    ppois_set_cxx_standard(test_generics)
    ppois_enable_warnings(test_generics)
    ppois_add_googletest(test_generics)

    # The course requires strictly more than 90% line coverage.
    if(CODE_COVERAGE AND (NOT PPOIS_COVERAGE_MIN_LINES OR PPOIS_COVERAGE_MIN_LINES LESS 91))
        set(PPOIS_COVERAGE_MIN_LINES 91)
    endif()
    ppois_enable_coverage(test_generics generics_lib
        include/generics/shell_sort.hpp
        include/generics/radix_sort.hpp
        include/generics/graph.hpp
        include/generics/iterator_range.hpp
        src/console_app.cpp
    )
    if(CODE_COVERAGE)
        add_dependencies(coverage test_generics)
    endif()
endif()
