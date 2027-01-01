#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d180
// BSMsgDialogSystemUtility::QInstance   bsmsgdialogsystemutility_win32.cpp:16
namespace f4m_14292d190 {
extern int DAT_1467343a0;
extern unsigned char stmsgDialogSystemUtility_f[];
void BSMsgDialogSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stmsgDialogSystemUtility();

void* BSMsgDialogSystemUtility_QInstance()
{
    if ((DAT_1467343a0 & 1) == 0)
    {
        DAT_1467343a0 = DAT_1467343a0 | 1;
        BSMsgDialogSystemUtility_ctor(stmsgDialogSystemUtility_f);
        atexit_f(QInstance_2_destroy_stmsgDialogSystemUtility);
    }
    return stmsgDialogSystemUtility_f;
}
}   // namespace f4m_14292d190

// @f4 0x142c0bdd0
// `BSMsgDialogSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stmsgDialogSystemUtility''
namespace f4m_142c0bde0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stmsgDialogSystemUtility_f;
void BSMsgDialogSystemUtility_dtor(void *object);

void QInstance_2_destroy_stmsgDialogSystemUtility() { BSMsgDialogSystemUtility_dtor(&stmsgDialogSystemUtility_f); }
}   // namespace f4m_142c0bde0
