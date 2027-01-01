#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292cf10
// BSSysInfoSystemUtility::QInstance   bssysinfosystemutility_win32.cpp:16
namespace f4m_14292cf20 {
extern int DAT_146734360;
extern unsigned char stsysInfoSystemUtility_f[];
void BSSysInfoSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stsysInfoSystemUtility();

void* BSSysInfoSystemUtility_QInstance()
{
    if ((DAT_146734360 & 1) == 0)
    {
        DAT_146734360 = DAT_146734360 | 1;
        BSSysInfoSystemUtility_ctor(stsysInfoSystemUtility_f);
        atexit_f(QInstance_2_destroy_stsysInfoSystemUtility);
    }
    return stsysInfoSystemUtility_f;
}
}   // namespace f4m_14292cf20

// @f4 0x142c0bdb0
// `BSSysInfoSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stsysInfoSystemUtility''
namespace f4m_142c0bdc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stsysInfoSystemUtility_f;
void BSSysInfoSystemUtility_dtor(void *object);

void QInstance_2_destroy_stsysInfoSystemUtility() { BSSysInfoSystemUtility_dtor(&stsysInfoSystemUtility_f); }
}   // namespace f4m_142c0bdc0
