/*##############################################################################
## @brief    Unit test for the module "aux_fifo" using the gTest Framework.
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
##                   $ .\build\Debug\test_aux_fifo.exe
##                   $ .\build\Release\test_aux_fifo.exe
##                   $ .\build\Release\test_aux_fifo.exe --gtest_filter=TestAuxFifo.return_ok_if_actual_and_expected_values_are_equal
##                   $ .\build\Release\test_aux_fifo.exe --gtest_filter=TestAuxFifo.return_ok_if_actual_and_expected_values_are_not_equal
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
    #include "aux_fifo.h"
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

class TestAuxFifo : public ::testing::Test {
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
TEST_F(TestAuxFifo, return_ok_if_actual_and_expected_values_are_equal)
{
    EXPECT_EQ(actual, expected);
}

/** This Test is determined always to fail! */
TEST_F(TestAuxFifo, return_ok_if_actual_and_expected_values_are_not_equal)
{
    expected = 0;
    EXPECT_NE(actual, expected);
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