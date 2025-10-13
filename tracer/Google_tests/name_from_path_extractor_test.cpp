//
// Created by vuk on 10/12/25.
//
#include "gtest/gtest.h"
#include "utilities.h"

TEST(Name_from_path_tests /*test suite name*/, full_path_test /*test name*/) {
   const char * result_name = utilities::getNameFromPath("/vegetables/potatoes/sweet_potato.cpp");
   ASSERT_STREQ(result_name, "sweet_potato.cpp");
   ASSERT_STRNE(result_name, "cpp");
}
TEST(Name_from_path_tests /*test suite name*/, relative_path_test /*test name*/) {
   const char * result_name = utilities::getNameFromPath("vegetables/potatoes/sweet_potato.cpp");
   ASSERT_STREQ(result_name, "sweet_potato.cpp");
   ASSERT_STRNE(result_name, "cpp");
}

TEST (Name_from_path_tests /*test suite name*/, empty_path_test /*test name*/) {
   const char * result_name = utilities::getNameFromPath("");
   ASSERT_STREQ(result_name, "");
   ASSERT_STRNE(result_name, "/");
}

TEST (Name_from_path_tests /*test suite name*/, forward_slas_test /*test name*/) {
   const char * result_name = utilities::getNameFromPath("/");
   ASSERT_STREQ(result_name, "");
   ASSERT_STRNE(result_name, "/");
}
TEST (Name_from_path_tests /*test suite name*/, name_given_test/*test name*/) {
   const char * result_name = utilities::getNameFromPath("specific_file.cpp");
   ASSERT_STREQ(result_name, "specific_file.cpp");
   ASSERT_STRNE(result_name, "");
}