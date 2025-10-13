//
// Created by vuk on 10/12/25.
//
#include "gtest/gtest.h"
#include "utilities.h"

TEST(argv_interpreter_tests /*test suite name*/, valid_argv0/*test name*/) {
    const char* argv[] = {"gwatch", "--exec", "/programs/tracee", "5", "abc","--var", "x", nullptr};
    const int argc = 7;
    utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
    ASSERT_STREQ(res.tracee, "tracee");
    ASSERT_STREQ(res.tracee_path, "/programs/tracee");
    ASSERT_STREQ(res.symbol_name, "x");
    ASSERT_STREQ(res.tracee_args[0], "5");
    ASSERT_STREQ(res.tracee_args[1], "abc");
}

TEST(argv_interpreter_tests /*test suite name*/, valid_argv1/*test name*/) {
    const char* argv[] = {"gwatch","--var", "x", "--exec", "/programs/tracee", "5", "abc", nullptr};
    const int argc = 7;
    utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
    ASSERT_STREQ(res.tracee, "tracee");
    ASSERT_STREQ(res.tracee_path, "/programs/tracee");
    ASSERT_STREQ(res.symbol_name, "x");
    ASSERT_STREQ(res.tracee_args[0], "5");
    ASSERT_STREQ(res.tracee_args[1], "abc");
}
TEST(argv_interpreter_tests, no_tracee0) {
    try {
        const char* argv[] = {"gwatch","--var", "--exec", "/programs/tracee", "5", "abc", nullptr};
        const int argc = 6;
        utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ(e.what(), "Tracee path not specified");
        SUCCEED();
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}
TEST(argv_interpreter_tests, no_tracee1) {
    try {
        const char* argv[] = {"gwatch","--var", "x", "--exec", nullptr};
        const int argc = 4;
        utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ(e.what(), "Tracee path not specified");
        SUCCEED() ;
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}
TEST(argv_interpreter_tests, no_variable0) {
    try {
        const char* argv[] = {"gwatch", "--exec", "/programs/tracee", "5", "abc","--var", nullptr};
        const int argc = 6;
        utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ(e.what(), "Variable name not specified");
        SUCCEED() ;
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}
TEST(argv_interpreter_tests, no_variable1) {
    try {
        const char* argv[] = {"gwatch", "--exec","--var", "/programs/tracee", "5", "abc", nullptr};
        const int argc = 6;
        utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ(e.what(), "Variable name not specified");
        SUCCEED() ;
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}
TEST(argv_interpreter_tests, no_args) {
    try {
        const char* argv[] = {"gwatch",  nullptr};
        const int argc = 1;
        utilities::argv_info res = utilities::getSymbolAndTracee(argc, argv);
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        SUCCEED() ;
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}