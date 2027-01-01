#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b02a00
// `dynamic initializer for 'hkbBehaviorInfo_IdToNamePairClass_Members''   hkbvdbcommandsreflection.cpp:408
namespace f4m_142b02a10 {
extern void* hkbToolNodeTypeNodeTypeEnum;
extern void* DAT_14385aef0;

void* init_hkbBehaviorInfo_IdToNamePairClass_Members()
{
    DAT_14385aef0 = hkbToolNodeTypeNodeTypeEnum;
    return hkbToolNodeTypeNodeTypeEnum;
}
}   // namespace f4m_142b02a10
