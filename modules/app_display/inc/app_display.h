/*##############################################################################
## @brief    app_display
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##############################################################################*/

#ifndef APP_DISPLAY_H
#define APP_DISPLAY_H

#ifdef __cplusplus
extern "C"{
#endif

////////////////////////////////////////////////////////////////////////////////
// Includes
////////////////////////////////////////////////////////////////////////////////

// standard libraries
#include <stddef.h>
#include <stdint.h>
// libraries
// application modules
// middleware modules
// driver modules

////////////////////////////////////////////////////////////////////////////////
// Macros
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Enums, Structures and Unions
////////////////////////////////////////////////////////////////////////////////

enum app_display__displayStates{
    DISPLAY_STATE__OFF     = 0,
    DISPLAY_STATE__STANDBY = 10,
    DISPLAY_STATE__ON      = 20
};

/** Display Controll Handler */
struct app_display__hdl{
    uint8_t xAxisOffsetValue;
    uint8_t yAxisOffsetValue;
    uint8_t * ptrBitmap;
};

////////////////////////////////////////////////////////////////////////////////
// Typedefs
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// (Global) Variables
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Functions Pointer
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// Functions Declarations
////////////////////////////////////////////////////////////////////////////////

/**
 * @brief    Initialize this modules
 * 
 * @param  'None'
 * @return  'None'
 */
void app_display__init(void);

/**
 * @brief    Creates an display handler.
 * 
 * @param [in]    '_xAxisOffsetValue'    Offset value for the x coordinate.
 * @param [in]    '_yAxisOffsetValue'    Offset value for the y coordinate.
 * @param [out]   '_hdl'                 Pointer to the handler we want to
 *                                       create.
 * @return  'None'
 */
void app_display__create_handler(
                        uint8_t _xAxisOffsetValue,
                            uint8_t _yAxisOffsetValue,
                                struct app_display__hdl * const _ptrHandle);

/**
 * @brief    Draw the start screen.
 * 
 * @param  'None'
 * @return 'None'
 */
void app_display__draw_start_screen(struct app_display__hdl const * _ptrHandle);

#ifdef __cplusplus
}
#endif

#endif //APP_DISPLAY_H