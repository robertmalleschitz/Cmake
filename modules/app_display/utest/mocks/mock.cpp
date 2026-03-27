/*##############################################################################
## @brief    Dummy Mock
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##############################################################################*/

#include <iostream>
#include "mock.h"

Mock_Dummy::Mock_Dummy()
{
    std::cout << "\n>>> Mock_Dummy Constructor invoked\n" << std::endl;
    retval = false;
}

Mock_Dummy::~Mock_Dummy()
{
    std::cout << "\n>>> Mock_Dummy Destructor invoked\n" << std::endl;
}

void Mock_Dummy::set_retval(bool _val)
{
    retval = _val;
}

bool Mock_Dummy::get_retval(void) const
{
    return retval;
}
