#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x1406a2d00
// BGSAIOperationsMeter::BGSAIOperationsMeter   bgsaiopsmeter.cpp:43
namespace f4m_1406a2d10 {
extern uint64_t DAT_145a01710;
extern uint32_t DAT_143734d38;
extern uint32_t DAT_143734d68;
extern uint32_t DAT_143734d80;

uint64_t BGSAIOperationsMeter_ctor(uint64_t arg1)
{
    DAT_145a01710 = arg1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    const uint32_t value3 = DAT_143734d38;
    *reinterpret_cast<uint64_t*>(arg1 + 0x14) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value3;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0;
    const uint32_t value8 = DAT_143734d68;
    *reinterpret_cast<uint64_t*>(arg1 + 0x24) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value8;
    const uint32_t value11 = DAT_143734d80;
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value11;
    *reinterpret_cast<uint64_t*>(arg1 + 0x34) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x3c) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace f4m_1406a2d10
