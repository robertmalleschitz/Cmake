/*##############################################################################
## @brief    Unit test for the module "app_display" using the gTest Framework.
##
## @note     To run this unit test with gTest:
##           Step 1: Navigate in a Terminal tool to this folder!
##           Step 2: Configure cmake:
##                   $ cmake -G "MinGW Makefiles" -S . -B build
##                   OR
##                   $ cmake -G "MinGW Makefiles" -S . -B build -DCMAKE_BUILD_TYPE=Debug
##                   OR
##                   $ cmake -G "MinGW Makefiles" -S . -B build -DCMAKE_BUILD_TYPE=Release
##           Step 3: Build Project!
##                   $ cmake --build build
##                   OR
##                   $ cmake --build build --config Debug --clearn-first
##                   OR
##                   $ cmake --build build --config Release --clean-first
##           Step 4: Run Test!
##                   $ ctest --test-dir build -C Debug
##                   OR
##                   $ ctest --test-dir build -C Release
##           Step 4: Or run Test directly!
##                   $ .\build\Debug\test_app_display.exe
##                   $ .\build\Release\test_app_display.exe
##                   $ .\build\Release\test_app_display.exe --gtest_filter=TestAppDisplay.return_ok_if_actual_and_expected_values_are_equal
##                   $ .\build\Release\test_app_display.exe --gtest_filter=TestAppDisplay.return_ok_if_actual_and_expected_values_are_not_equal
##                   $ .\build\Release\test_app_display.exe --gtest_filter=TestAppDisplay.return_ok_if_creating_handler_was_successfull
##                   $ .\build\Release\test_app_display.exe --gtest_filter=TestAppDisplay.return_ok_if_we_can_include_test_helpers
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##############################################################################*/

////////////////////////////////////////////////////////////////////////////////
// Includes
////////////////////////////////////////////////////////////////////////////////

// standard libraries
#include <iostream>
// libraries
#include <gtest/gtest.h>
// test files
// fakes
#include "fake.h"
// mocks
#include "mock.h"
// stubs
#include "stub.h"

#ifdef __cplusplus
extern "C"{
#endif
    #include <app_display.h>
    #include "fakes/mw_msg_router.h"
#ifdef __cplusplus
}
#endif                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               


////////////////////////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Enums, Structures and Unions
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Typedefs
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// (Global) Variables
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Classes
////////////////////////////////////////////////////////////////////////////////
class TestAppDisplay : public ::testing::Test {
protected:
    // --- Class memebers ---
    unsigned char actual;
    unsigned char expected;

    // --- Setup ---
    void SetUp() override {
        actual = 1;
        expected = 1;
    }

    // --- Teardown ---
    void TearDown() override {
        actual = 0;
        expected = 0;
    }
};

////////////////////////////////////////////////////////////////////////////////
// Test Cases
////////////////////////////////////////////////////////////////////////////////

/** This Test is determined always to pass! */
TEST_F(TestAppDisplay, return_ok_if_actual_and_expected_values_are_equal)
{
    EXPECT_EQ(actual, expected);
}

/** This Test is determined always to fail! */
TEST_F(TestAppDisplay, return_ok_if_actual_and_expected_values_are_not_equal)
{
    expected = 0;
    EXPECT_NE(actual, expected);
}

/** The purpouse of this test is to check the possibility to test project
 * intern modules
*/
TEST_F(TestAppDisplay, return_ok_if_creating_handler_was_successfull)
{
    app_display__init();
    struct app_display__hdl dispHandler;
    app_display__create_handler(0U, 0U, &dispHandler);
    EXPECT_EQ(dispHandler.xAxisOffsetValue, 0U);
    EXPECT_EQ(dispHandler.yAxisOffsetValue, 0U);
    ASSERT_EQ(dispHandler.ptrBitmap, nullptr);
}

/** Dummy Test to check if we can include stuff from, fakes, mocks or stubs. */
TEST_F(TestAppDisplay, return_ok_if_we_can_include_test_helpers)
{
    Mock_Dummy mocky;
    mocky.set_retval(true);
    EXPECT_TRUE(mocky.get_retval());
    
}

////////////////////////////////////////////////////////////////////////////////
// Code
////////////////////////////////////////////////////////////////////////////////

int main(int argc, char** argv)
{
    testing::GTEST_FLAG(color) = "yes";
    
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}