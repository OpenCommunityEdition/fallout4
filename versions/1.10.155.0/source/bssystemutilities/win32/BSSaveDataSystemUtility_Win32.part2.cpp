#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292c100
// BSSaveDataSystemUtility::QInstance   bssavedatasystemutility_win32.cpp:16
namespace f4m_14292c110 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_146733c10;
extern Obj stsaveDataSystemUtility_f;
extern void* QInstance_2_destroy_stsaveDataSystemUtility;
void BSSaveDataSystemUtility_ctor(Obj* obj);
void atexit_f(void* reg);
// Returns the singleton, constructing it on first use.
Obj* BSSaveDataSystemUtility_QInstance()
{
    if (!(DAT_146733c10 & 1)) {
        DAT_146733c10 |= 1;
        BSSaveDataSystemUtility_ctor(&stsaveDataSystemUtility_f);
        atexit_f(&QInstance_2_destroy_stsaveDataSystemUtility);
    }
    return &stsaveDataSystemUtility_f;
}
}   // namespace f4m_14292c110

// @f4 0x142c0bd40
// `BSSaveDataSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stsaveDataSystemUtility''
namespace f4m_142c0bd50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stsaveDataSystemUtility_f;
void BSSaveDataSystemUtility_dtor(void *object);

void QInstance_2_destroy_stsaveDataSystemUtility_2() { BSSaveDataSystemUtility_dtor(&stsaveDataSystemUtility_f); }
}   // namespace f4m_142c0bd50
