#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d4d4d0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d4e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_10()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4d4e0

// @f4 0x140d4e160
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e170 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4660;
extern SingletonSource DAT_145aa8960;
Singleton* BGSDecalManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_11()
{
    if (!DAT_1458d4660)
        DAT_1458d4660 = BGSDecalManager_ctor(&DAT_145aa8960);
}
}   // namespace f4m_140d4e170

// @f4 0x140d4eeb0
// BSTSingletonSDM<BGSDecalManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eec0 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDM_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4eec0

// @f4 0x140d4fc10
// BSTSingletonSDMBase<BSTSDMTraits<BGSDecalManager,BSTSingletonSDMOpStaticBuffer<BGSDecalManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc20 {
extern void* DAT_1458d4660;
void BGSDecalManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_5()
{
    if (DAT_1458d4660 != 0)
    {
        BGSDecalManager_dtor(DAT_1458d4660);
        DAT_1458d4660 = 0;
    }
}
}   // namespace f4m_140d4fc20
