################################################################################
## @brief    Common defines and configurations
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
################################################################################

##< Project Configurations -----------------------------------------------------
set(PROJECT_NAME            "CMake")
set(PROJECT_VERSION         "0.0.1")

##< Define programing language and standard ------------------------------------
set(PROG_LANGUAGE           "C")
set(PROG_STANDARD           "99")

set(LINKER_FLAGS "")
# set(LINKER_FLAGS         -Wl,--gc-sections -lc -lm -lnosys --specs=nano.specs -nostartfiles)