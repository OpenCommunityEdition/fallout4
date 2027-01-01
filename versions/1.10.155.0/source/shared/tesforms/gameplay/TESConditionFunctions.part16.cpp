#include "f4_common.h"
#include <intrin.h>
#include <cstring>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include <type_traits>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <math.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include <new>
#include <cstdint>
#include <windows.h>

// @f4 0x1404de8e0
// BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>::QInstance   bstsingleton.h:200
namespace f4m_1404de8f0 {
extern void* DAT_1459d9dc8;

void* BSTSingletonSDM_QInstance()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de8f0

// @f4 0x1404de900
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::QInstance   bstsingleton.h:138
namespace f4m_1404de910 {
extern void* DAT_1459d9dc8;

void* BSTSingletonSDMBase_QInstance()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de910

// @f4 0x1404de920
// BSTSingletonSDMBase<BSTSDMTraits<CombatManager,BSTSingletonSDMOpStaticBuffer<CombatManager> > >::QInstancePtr   bstsingleton.h:81
namespace f4m_1404de930 {
// src: reasoned name

extern unsigned char DAT_1459d9dc8[];

void* BSTSingletonSDMBase_QInstancePtr()
{
    return DAT_1459d9dc8;
}
}   // namespace f4m_1404de930
