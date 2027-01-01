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

// @f4 0x141b1aff0
// BSCore::KillSDM   bscore.cpp:31
namespace f4m_141b1b000 {
class Heap_1458cec18 {
public:
    virtual void Slot00(unsigned int flags);
};

extern Heap_1458cec18* DAT_1458cec18;
extern bool bCoreInitialized;

// src: reasoned; destroys the global heap (slot 0 with 0) and clears it, once it was created. Name unknown.
void BSCore_KillSDM()
{
    if (bCoreInitialized) {
        if (DAT_1458cec18) {
            DAT_1458cec18->Slot00(0);
            DAT_1458cec18 = 0;
        }
        bCoreInitialized = false;
    }
}
}   // namespace f4m_141b1b000
