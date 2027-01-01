#include "f4_common.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d095b0
// BGSSaveFormBuffer::GetOverhead   bgssaveformbuffer.cpp:87
namespace f4m_140d095c0 {
uint64_t GetSizeTypeForSize(uint32_t);
uint64_t GetSizeTypeSize(uint32_t);

uint64_t BGSSaveFormBuffer_GetOverhead(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x14);
    const uint64_t callResult1 = GetSizeTypeForSize(value1);
    const uint64_t callResult2 = GetSizeTypeSize(static_cast<uint32_t>(callResult1));
    return (static_cast<uint64_t>((static_cast<uint32_t>(callResult2) + static_cast<uint32_t>(callResult2))) + 9);
}
}   // namespace f4m_140d095c0
