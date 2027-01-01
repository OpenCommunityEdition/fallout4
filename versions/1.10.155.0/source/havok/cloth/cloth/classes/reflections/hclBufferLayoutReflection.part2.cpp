#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x142b11ac0
// `dynamic initializer for 'hclBufferLayout_BufferElementClass_Members''   hclbufferlayoutreflection.cpp:71
namespace f4m_142b11ad0 {
extern uint64_t hclRuntimeConversionInfoVectorConversionEnum;
extern uint64_t DAT_143861e20;

void init_hclBufferLayout_BufferElementClass_Members()
{
    DAT_143861e20 = hclRuntimeConversionInfoVectorConversionEnum;
}
}   // namespace f4m_142b11ad0

// @f4 0x142b11ad0
// `dynamic initializer for 'hclBufferLayout_SlotClass_Members''   hclbufferlayoutreflection.cpp:125
namespace f4m_142b11ae0 {
extern uint64_t hclBufferLayoutSlotFlagsEnum;
extern uint64_t DAT_143861ef0;

void init_hclBufferLayout_SlotClass_Members()
{
    DAT_143861ef0 = hclBufferLayoutSlotFlagsEnum;
}
}   // namespace f4m_142b11ae0
