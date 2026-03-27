################################################################################
## @brief    CMakelists for module 'mw_msg_router'.
##           Creates a library, which can be linked with the main build target.
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
################################################################################

cmake_minimum_required(VERSION 4.1)

##< Get module name ============================================================
get_filename_component(MODULE_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)

##< Project name and version ===================================================
project(${MODULE_NAME} VERSION 0.0.1 LANGUAGES C)

##< Set c-standard =============================================================
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED True)

##< Get directories ============================================================
set(SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(HEADER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/inc")

##< Create library =============================================================
add_library(${MODULE_NAME} STATIC ${SOURCE_DIR}/${MODULE_NAME}.c)
# set_target_properties(${MODULE_NAME}
#     PROPERTIES
#         ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/modules/${MODULE_NAME}"
# )

##< Set include directories ====================================================
target_include_directories(${MODULE_NAME} 
    PUBLIC ${HEADER_DIR}
    PRIVATE ${SOURCE_DIR}
)