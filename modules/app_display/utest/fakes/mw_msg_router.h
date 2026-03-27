/*##############################################################################
## @brief    Fake mw_msg_router
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##############################################################################*/

#ifndef MW_MSG_ROUTER_H
#define MW_MSG_ROUTER_H

#ifdef __cplusplus
extern "C"{
#endif

#include <stdint.h>

union busMsg_TAG{
    struct{
        uint8_t src;
        uint8_t dst;
        uint8_t highByte;
        uint8_t lowByte;
    }msg;
    uint32_t data;
};

typedef union busMsg_TAG mw_msg_router__busMsg;

mw_msg_router__busMsg mw_msg_router__get_msg(void);

#ifdef __cplusplus
}
#endif

#endif // MW_MSG_ROUTER