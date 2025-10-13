project(Google_tests)
set(GOOGLETEST_VERSION "1.17.0")
add_subdirectory(lib)
include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})


add_executable(Google_Tests_run
        name_from_path_extractor_test.cpp
        argv_interpreter_tests.cpp
        symbol_check_test.cpp)


target_link_libraries(Google_Tests_run src_to_be_tested)

target_link_libraries(Google_Tests_run gtest gtest_main)