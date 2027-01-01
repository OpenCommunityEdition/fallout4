#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07140
// hclBufferUsage::staticClass   hclbufferusagereflection.cpp:88
namespace f4m_141e07150 {
extern unsigned char hclBufferUsageClass_f[];

void* hclBufferUsage_staticClass()
{
    return hclBufferUsageClass_f;
}
}   // namespace f4m_141e07150

// @f4 0x141e07150
// cleanupLoadedObjecthclBufferUsage   hclbufferusagereflection.cpp:95
namespace f4m_141e07160 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferUsage_f() {
}
}   // namespace f4m_141e07160

// @f4 0x142b11ae0
// `dynamic initializer for 'hclBufferUsageClass''   hclbufferusagereflection.cpp:85
namespace f4m_142b11af0 {
extern unsigned char hclBufferUsageEnums[];
extern unsigned char hclBufferUsageClass_Members[];
extern unsigned char hclBufferUsageClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferUsageClass()
{
    hkClass_ctor(hclBufferUsageClass_f, "hclBufferUsage", 0, 5, 0, 0, hclBufferUsageEnums, 2, hclBufferUsageClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11af0
