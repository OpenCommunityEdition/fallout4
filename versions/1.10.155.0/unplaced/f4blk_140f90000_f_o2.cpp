#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>


// 1.10.163: 0x140f9f3c0
namespace f4m_140f9f3c0 {
uint64_t FUN_141d83d40(uint64_t, uint32_t);

bool FUN_140f9f3c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = FUN_141d83d40(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(value7);
    return value8 == static_cast<uint8_t>(0);
}
}   // namespace f4m_140f9f3c0
