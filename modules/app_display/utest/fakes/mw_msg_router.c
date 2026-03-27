/*##############################################################################
## @brief    Fake mw_msg_router
##
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##############################################################################*/

#include "mw_msg_router.h"

mw_msg_router__busMsg mw_msg_router__get_msg(void)
{
    mw_msg_router__busMsg recvMsg = {
        .msg.src = 111,
        .msg.dst = 222,
        .msg.highByte = 33,
        .msg.lowByte  = 44
    };

    return recvMsg;
}

