#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x142b11980
// `dynamic initializer for 'hclBufferLayoutBufferElementClass''   hclbufferlayoutreflection.cpp:90
namespace f4m_142b11990 {
extern unsigned char hclBufferLayout_BufferElementClass_Members_f[];
extern unsigned char hclBufferLayoutBufferElementClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutBufferElementClass()
{
    hkClass_ctor(hclBufferLayoutBufferElementClass_f, "hclBufferLayoutBufferElement", 0, 4, 0, 0, 0, 0, hclBufferLayout_BufferElementClass_Members_f, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b11990

// @f4 0x142b11a60
// `dynamic initializer for 'hclBufferLayoutSlotClass''   hclbufferlayoutreflection.cpp:142
namespace f4m_142b11a70 {
extern unsigned char hclBufferLayout_SlotClass_Members_f[];
extern unsigned char hclBufferLayoutSlotClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferLayoutSlotClass()
{
    hkClass_ctor(hclBufferLayoutSlotClass_f, "hclBufferLayoutSlot", 0, 2, 0, 0, 0, 0, hclBufferLayout_SlotClass_Members_f, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11a70
