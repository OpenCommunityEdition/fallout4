#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d460
// BSDiscBootSystemUtility::QInstance   bsdiscbootsystemutility_win32.cpp:16
namespace f4m_14292d470 {
extern int DAT_1467344d8;
extern unsigned char stdiscBootSystemUtility_f[];
void BSDiscBootSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stdiscBootSystemUtility();

void* BSDiscBootSystemUtility_QInstance()
{
    if ((DAT_1467344d8 & 1) == 0)
    {
        DAT_1467344d8 = DAT_1467344d8 | 1;
        BSDiscBootSystemUtility_ctor(stdiscBootSystemUtility_f);
        atexit_f(QInstance_2_destroy_stdiscBootSystemUtility);
    }
    return stdiscBootSystemUtility_f;
}
}   // namespace f4m_14292d470

// @f4 0x142c0be20
// `BSDiscBootSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stdiscBootSystemUtility''
namespace f4m_142c0be30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stdiscBootSystemUtility_f;
void BSDiscBootSystemUtility_dtor(void *object);

void QInstance_2_destroy_stdiscBootSystemUtility() { BSDiscBootSystemUtility_dtor(&stdiscBootSystemUtility_f); }
}   // namespace f4m_142c0be30
