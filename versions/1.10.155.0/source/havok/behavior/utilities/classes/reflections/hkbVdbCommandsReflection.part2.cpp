#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b02930
// `dynamic initializer for 'hkbBehaviorInfoIdToNamePairClass''   hkbvdbcommandsreflection.cpp:425
namespace f4m_142b02940 {
extern unsigned char hkbBehaviorInfo_IdToNamePairClass_Members_f[];
extern unsigned char hkbBehaviorInfoIdToNamePairClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorInfoIdToNamePairClass()
{
    hkClass_ctor(hkbBehaviorInfoIdToNamePairClass_f, "hkbBehaviorInfoIdToNamePair", 0, 24, 0, 0, 0, 0, hkbBehaviorInfo_IdToNamePairClass_Members_f, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b02940
