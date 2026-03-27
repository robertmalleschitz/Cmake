################################################################################
## @brief    CMakelists to unit test with gTest Framework module 'mw_msg_router'.
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
################################################################################

cmake_minimum_required(VERSION 4.1)

##< Get module name ============================================================
get_filename_component(CURRENT_DIR "${CMAKE_CURRENT_SOURCE_DIR}" ABSOLUTE)
get_filename_component(PARENT_DIR "${CURRENT_DIR}" DIRECTORY)
get_filename_component(MODULE_NAME ${PARENT_DIR} NAME)

##< Project name and version ===================================================
project("test_${MODULE_NAME}" VERSION 0.0.1 LANGUAGES C CXX)

##< Enable testing =============================================================
enable_testing()

##< Set global variables =======================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

##< Set the directories to the local gtest =====================================
file(TO_CMAKE_PATH "$ENV{USERPROFILE}/.gtest" GTEST_ROOT_DIR)
set(GTEST_INCLUDE_DIR "${GTEST_ROOT_DIR}/googletest/include")
set(GTEST_DEBUG_LIB_DIR "")
set(GTEST_RELEASE_LIB_DIR "")

##< Set libraries source files =================================================
set(GTEST_DEBUG_LIB_FILES "")
set(GTEST_RELEASE_LIB_FILES "")

##< Search in each build subdirectory for subfolders! ==========================
file (GLOB GTEST_BUILD_DIRS RELATIVE ${GTEST_ROOT_DIR}/build ${GTEST_ROOT_DIR}/build/*)
foreach(BUILD_FOLDER ${GTEST_BUILD_DIRS})
    if(IS_DIRECTORY "${GTEST_ROOT_DIR}/build/${BUILD_FOLDER}")
        if(BUILD_FOLDER STREQUAL "Debug")
            # Search recursive for all .lib-files in the subfolders
            file(GLOB_RECURSE GTEST_DEBUG_LIB_FILES
                "${GTEST_ROOT_DIR}/build/${BUILD_FOLDER}/*.a"
                "${GTEST_ROOT_DIR}/build/${BUILD_FOLDER}/*.lib"
            )
            # Get first element of the lib files list
            list(GET GTEST_DEBUG_LIB_FILES 0 FIRST_LIB)
            # Get lib directory
            get_filename_component(GTEST_DEBUG_LIB_DIR ${FIRST_LIB} DIRECTORY)
        elseif(BUILD_FOLDER STREQUAL "Release")
            # search recursive for all .lib-files in the subfolders
            file(GLOB_RECURSE GTEST_RELEASE_LIB_FILES
                "${GTEST_ROOT_DIR}/build/${BUILD_FOLDER}/*.a"
                "${GTEST_ROOT_DIR}/build/${BUILD_FOLDER}/*.lib"
            )
            # Get first element of the lib files list
            list(GET GTEST_RELEASE_LIB_FILES 0 FIRST_LIB)
            # Get lib directory
            get_filename_component(GTEST_RELEASE_LIB_DIR ${FIRST_LIB} DIRECTORY)
        endif() # BUILD_FOLDER_NAME STREQUAL "Debug/Release"
    endif() # IS_DIRECTORY "${GTEST_ROOT_DIR}/build/${BUILD_FOLDER}"
endforeach() # BUILD_FOLDER ${GTEST_BUILD_DIRS}

##< Get sources, headers and directories =======================================
file(GLOB_RECURSE SOURCES ${PARENT_DIR}/src/*.c)
file(GLOB_RECURSE HEADERS ${PARENT_DIR}/inc/*.h)
file(GLOB_RECURSE TEST_HELPERS_H_FILES
    "${CURRENT_DIR}/fakes/*.h"
    "${CURRENT_DIR}/mocks/*.h"
    "${CURRENT_DIR}/stubs/*.h"
)
file(GLOB_RECURSE TEST_HELPERS_C_FILES
    "${CURRENT_DIR}/fakes/*.c"
    "${CURRENT_DIR}/mocks/*.c"
    "${CURRENT_DIR}/stubs/*.c"
)
file(GLOB_RECURSE TEST_HELPERS_CPP_FILES
    "${CURRENT_DIR}/fakes/*.cpp"
    "${CURRENT_DIR}/mocks/*.cpp"
    "${CURRENT_DIR}/stubs/*.cpp"
)
set(TEST_FILE "${CURRENT_DIR}/${PROJECT_NAME}.cpp")

##< Make sure all .c-files will be compiled as C-language! =====================
set_source_files_properties(${SOURCES} PROPERTIES LANGUAGE C)
set_source_files_properties(${TEST_HELPERS_C_FILES} PROPERTIES LANGUAGE C)

##< Create Test-Executable =====================================================
add_executable(${PROJECT_NAME}
  ${SOURCES}
  ${TEST_HELPERS_H_FILES}
  ${TEST_HELPERS_C_FILES}
  ${TEST_HELPERS_CPP_FILES}
  ${TEST_FILE}
)

##< Include directories ========================================================
target_include_directories(${PROJECT_NAME} 
    PRIVATE "${PARENT_DIR}/inc"
            "${CURRENT_DIR}/fakes"
            "${CURRENT_DIR}/mocks"
            "${CURRENT_DIR}/stubs"
            "${GTEST_INCLUDE_DIR}"
)

##< Link the corresponding libary dependent of the build configuration! ========
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        $<$<CONFIG:Debug>:${GTEST_DEBUG_LIB_FILES}>
        $<$<CONFIG:Release>:${GTEST_RELEASE_LIB_FILES}>
)

##< Add Test to CTest-Suit =====================================================
include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME}
    PROPERTIES
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DISCOVERY_TIMEOUT 60
        LABELS "unit"
)

##< CTest handling =============================================================
include(CTest)

# Get all registred tests
get_property(TEST_NAMES DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY TESTS)

# Set label for each tests
foreach(TEST_NAME IN LISTS TEST_NAMES)
    set_tests_properties(${TEST_NAME} PROPERTIES LABELS "${PROJECT_NAME}")
endforeach() # TEST_NAME IN LISTS TEST_NAMES