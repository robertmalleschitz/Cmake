/*##############################################################################
## @brief    Dummy Mock
## @author   Robert Malleschitz
## @mail     robert.malleschitz@<...>.de
##############################################################################*/


#ifndef MOCK_H
#define MOCK_H

#include <iostream>


class Mock_Dummy{
    protected:

    private:
        bool retval;

    public:
        // Constructor
        Mock_Dummy();

        // Destructor()
        ~Mock_Dummy();

        // Setter
        void set_retval(bool _val);

        // Getter
        bool get_retval(void) const;
};

#endif // MOCK_H