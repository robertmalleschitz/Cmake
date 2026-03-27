################################################################################
## @brief    Easy example of a CMakeList, which takes one source file with
##           the corresponding header file and builds the software.
##
## @note     To run this CMakeLists.txt:
##           Step 1: Navigate in a Terminal tool to the folder containing the
##                   CMakeLists.txt!
##           Step 2: Configure cmake:
##                   >>> cmake -S . -B build
##                   OR
##                   >>> cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
##                   OR
##                   >>> cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
##           Step 3: Build Project:
##                   >>> cmake --build build
##                   OR
##                   >>> cmake --build build --config Debug --clearn-first
##                   OR
##                   >>> cmake --build build --config Release --clean-first
##           Step 4: If neccessary, remove build folder:
##                   >>> rm -r build
##                   OR
##                   >>> rm -r build/Debug
##                   OR
##                   >>> rm -r build/Release
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
################################################################################

cmake_minimum_required(VERSION 4.1.0)

##< Includes ===================================================================
include(${CMAKE_SOURCE_DIR}/cmakes/config.cmake)


##< Set global variables =======================================================

## --- Set c-standard ---
set(CMAKE_C_STANDARD ${PROG_STANDARD})
set(CMAKE_C_STANDARD_REQUIRED True)

# --- Set common variables
set(TARGET ${PROJECT_NAME})
set(ROOT_DIR ${CMAKE_SOURCE_DIR})
set(BUILD_DIR ${CMAKE_CURRENT_BINARY_DIR})
set(BUILD_CONFIG ${CMAKE_CFG_INTDIR})
# --- set(SRC_FILES ${ROOT_DIR}/main.c ${ROOT_DIR}/startup.c) ---
set(SRC_FILES "")
set(HDR_FILES "")
set(INCLUDE_DIRS "")
set(UTEST_DIRS "")
# set(MODULE_NAMES "")
set(MODULE_DIRS "")

##< Project name and version ===================================================
project(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES ${PROG_LANGUAGE})

##< Testing ====================================================================
# Tell CMake, that we want to create tests.
enable_testing()

##< Search for all source files in the root path (excluding the modules!) ======
file(GLOB SRC_FILES RELATIVE ${ROOT_DIR} ${ROOT_DIR}/*.c)

##< Search for all header files and include directories ========================

# --- Search for all subdirectories in /modules! ---
file(GLOB FOUND_MODULES RELATIVE ${ROOT_DIR}/modules ${ROOT_DIR}/modules/*)

# --- loop every single module path! ---
foreach(MODULE ${FOUND_MODULES})

    set(CURRENT_MODULE_PATH "${ROOT_DIR}/modules/${MODULE}")

    # --- Check if path is a directory! --- 
    if(IS_DIRECTORY ${CURRENT_MODULE_PATH})
        # --- Store module directory ---
        list(APPEND MODULE_DIRS ${CURRENT_MODULE_PATH})

        # --- check if /inc folder exist within the path! ---
        if(EXISTS "${CURRENT_MODULE_PATH}/inc")
            # --- search recursive in each /src and /inc directorie! ---
            file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS ${CURRENT_MODULE_PATH}/inc/*.h)
            # --- Add each header file and include directory to the corresponding list! ---
            list(APPEND HDR_FILES ${HEADERS})
            list(APPEND INCLUDE_DIRS ${CURRENT_MODULE_PATH}/inc)
        endif() # EXISTS "${MODULE_PATH}/src" AND EXISTS "${MODULE_PATH}/inc"

        # --- Add utest path ----
        if(EXISTS "${CURRENT_MODULE_PATH}/utest")
            list(APPEND UTEST_DIRS ${CURRENT_MODULE_PATH}/utest)
        endif() # EXISTS "${MODULE_PATH}/utest"

    endif() # IS_DIRECTORY ${MODULE_PATH}
endforEach() # MODULE ${FOUND_MODULES}

##< Include all include directories ============================================
include_directories(${INCLUDE_DIRS})
##< Add all modules ============================================================
foreach(MODULE_PATH ${MODULE_DIRS})
    add_subdirectory(${MODULE_PATH})
endforeach()

##< Add all unit test subdirectories ===========================================
option(BUILD_UNIT_TESTS "Build all unit tests" OFF)

if(BUILD_UNIT_TESTS)
    enable_testing()
    foreach(UTEST_PATH ${UTEST_DIRS})
        # --- add utest path only if 'BUILD_UNIT_TESTS' is 'ON' ---
        add_subdirectory(${UTEST_PATH})
    endforeach()
endif()

# foreach(UTEST_PATH ${UTEST_DIRS})
#     add_subdirectory(${UTEST_PATH})
# endforeach()

# foreach(UTEST_PATH ${UTEST_DIRS})
#     # Diese Ordner werden nur gebaut, wenn man sie explizit aufruft
#     add_subdirectory(${UTEST_PATH} "${CMAKE_CURRENT_BINARY_DIR}/tests/${UTEST_PATH}" EXCLUDE_FROM_ALL)
# endforeach()

##< Main build =================================================================
add_executable(${TARGET})

target_sources(${TARGET}
    PRIVATE
        ${SRC_FILES}
        ${HDR_FILES}
)

##< Link options ===============================================================
target_link_options(${TARGET}
    PRIVATE
        "-Wl,--start-group"
        ${LINKER_FLAGS}
        "-Wl,--end-group"
)

##< Link all lib-files to the target software ==================================
# Use --start-group and --end-group to resolve cyclic dependencies between the
# modules!
target_link_libraries(${TARGET}
    PRIVATE
        "-Wl,--start-group"
        ${FOUND_MODULES}
        "-Wl,--end-group"
)

##< Create binaries ------------------------------------------------------------

# Create binares and hex-files!
# add_custom_command(TARGET ${TARGET} POST_BUILD
#     COMMAND ${OBJCOPY} -O binary "$<TARGET_FILE:${TARGET}>" "$<TARGET_FILE_DIR:${TARGET}>/${TARGET}.bin"
#     COMMAND ${OBJCOPY} -O ihex "$<TARGET_FILE:${TARGET}>" "$<TARGET_FILE_DIR:${TARGET}>/${TARGET}.hex"
# )
# add_custom_command(TARGET ${TARGET} POST_BUILD
#     COMMAND ${OBJCOPY} -O binary ${BUILD_DIR}/${BUILD_CONFIG}/${TARGET}.elf ${BUILD_DIR}/${BUILD_CONFIG}/${TARGET}.bin
#     COMMAND ${OBJCOPY} -O ihex ${BUILD_DIR}/${BUILD_CONFIG}/${TARGET}.elf ${BUILD_DIR}/${BUILD_CONFIG}/${TARGET}.hex
# )

if(DEFINED CMAKE_SCRIPT_DEBUG AND CMAKE_SCRIPT_DEBUG)
    include(${CMAKE_SOURCE_DIR}/cmakes/debug_script.cmake)
endif() # DEFINED CMAKE_SCRIPT_DEBUG AND CMAKE_SCRIPT_DEBUG