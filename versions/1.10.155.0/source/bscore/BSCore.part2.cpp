#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x141b1afb0
// BSCore::InitSDM   bscore.cpp:19
namespace f4m_141b1afc0 {
extern unsigned char bCoreInitialized;
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* BSTGlobalEvent_ctor(void*);

void BSCore_InitSDM()
{
    if (bCoreInitialized == 0)
    {
        bCoreInitialized = 1;
        if (DAT_1458cec18 == 0)
        {
            DAT_1458cec18 = BSTGlobalEvent_ctor(DAT_145b5bc60);
        }
    }
}
}   // namespace f4m_141b1afc0
