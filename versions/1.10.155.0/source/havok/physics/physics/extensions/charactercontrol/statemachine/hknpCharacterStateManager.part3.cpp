#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141720fc0
// hknpCharacterStateManager::hknpCharacterStateManager   hknpcharacterstatemanager.cpp:14
namespace f4m_141720fd0 {
extern unsigned char DAT_142dc2708[];

uint64_t hknpCharacterStateManager_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142dc2708);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x10), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(11));
    return arg1;
}
}   // namespace f4m_141720fd0
