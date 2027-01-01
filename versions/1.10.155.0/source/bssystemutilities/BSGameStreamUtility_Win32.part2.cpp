#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d0d0
// BSGameStreamUtility::QInstance   bsgamestreamutility_win32.cpp:18
namespace f4m_14292d0e0 {
extern int DAT_146734380;
extern unsigned char DAT_1430a2120[];
extern void* gameStreamUtilityS_f;
void* atexit_f(void (*)());
void QInstance_2_destroy_gameStreamUtilityS();

void* BSGameStreamUtility_QInstance()
{
    if ((DAT_146734380 & 1) == 0)
    {
        DAT_146734380 = DAT_146734380 | 1;
        gameStreamUtilityS_f = DAT_1430a2120;
        atexit_f(QInstance_2_destroy_gameStreamUtilityS);
    }
    return &gameStreamUtilityS_f;
}
}   // namespace f4m_14292d0e0

// @f4 0x14292d120
// BSGameStreamUtility::`scalar deleting destructor'
namespace f4m_14292d130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGameStreamUtility_dtor(void*, int);

void* BSGameStreamUtility_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSGameStreamUtility_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14292d130

// @f4 0x142c0bdc0
// `BSGameStreamUtility::QInstance'::`2'::`dynamic atexit destructor for 'gameStreamUtilityS''
namespace f4m_142c0bdd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char gameStreamUtilityS_f;
void BSGameStreamUtility_dtor(void *object);

void QInstance_2_destroy_gameStreamUtilityS() { BSGameStreamUtility_dtor(&gameStreamUtilityS_f); }
}   // namespace f4m_142c0bdd0
