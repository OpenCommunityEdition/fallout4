#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <functional>
#include <vector>
#include <xmemory>
#include <memory>

// @f4 0x14069f5e0
// ActorValueInfo::AddEnumeration   actorvalue.cpp:976
namespace f4m_14069f5f0 {
void ActorValueInfo_AddEnumeration(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x178);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) + 0x1) >= 10)) {
        *reinterpret_cast<uint64_t*>(arg1 + (static_cast<uint64_t>(value1) * 8) + 0x110) = arg2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x178) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x178) + 1);
    }
}
}   // namespace f4m_14069f5f0
