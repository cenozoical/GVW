//
// Created by vuk on 10/12/25.
//
#include "gtest/gtest.h"
#include "symbol.h"

TEST(symbol_check_tests /*test suite name*/, non_integer_type /*test name*/) {
    try {
        symbol::getSymbol().setBaseTypeTrue();
        symbol::getSymbol().setTypeName("char");
        symbol::getSymbol().setSize(555);
        symbol::getSymbol().perform_type_check();
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ(e.what(), "Only integer types allowed.");
        SUCCEED();
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}
TEST(symbol_check_tests /*test suite name*/, invalid_size /*test name*/) {
    try {
        symbol::getSymbol().setBaseTypeTrue();
        symbol::getSymbol().setTypeName("short int");
        symbol::getSymbol().setSize(2);
        symbol::getSymbol().perform_type_check();
        FAIL() << "Expected an exception, but none was thrown.";
    } catch (const std::runtime_error& e) {
        ASSERT_STREQ(e.what(), "The specified integer variable must be either 4 or 8 bytes long");
        SUCCEED();
    } catch (const std::exception& e) {
        FAIL() << "Caught an unexpected exception: " << e.what();
    }
}