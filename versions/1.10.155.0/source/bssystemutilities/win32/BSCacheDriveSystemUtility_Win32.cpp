#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d2c0
// BSCacheDriveSystemUtility::QInstance   bscachedrivesystemutility_win32.cpp:17
namespace f4m_14292d2d0 {
extern int DAT_146734428;
extern unsigned char stCacheDriveSystemUtility_f[];
void BSCacheDriveSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stCacheDriveSystemUtility();

void* BSCacheDriveSystemUtility_QInstance()
{
    if ((DAT_146734428 & 1) == 0)
    {
        DAT_146734428 = DAT_146734428 | 1;
        BSCacheDriveSystemUtility_ctor(stCacheDriveSystemUtility_f);
        atexit_f(QInstance_2_destroy_stCacheDriveSystemUtility);
    }
    return stCacheDriveSystemUtility_f;
}
}   // namespace f4m_14292d2d0

// @f4 0x142c0be10
// `BSCacheDriveSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stCacheDriveSystemUtility''
namespace f4m_142c0be20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stCacheDriveSystemUtility_f;
void BSCacheDriveSystemUtility_dtor(void *object);

void QInstance_2_destroy_stCacheDriveSystemUtility() { BSCacheDriveSystemUtility_dtor(&stCacheDriveSystemUtility_f); }
}   // namespace f4m_142c0be20
