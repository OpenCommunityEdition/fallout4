#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aeb1e0
// `dynamic initializer for 'hkVertexFormatElementClass''   hkmeshvertexbufferreflection.cpp:193
namespace f4m_142aeb1f0 {
extern unsigned char hkVertexFormat_ElementClass_Members_f[];
extern unsigned char hkVertexFormatElementClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkVertexFormatElementClass()
{
    hkClass_ctor(hkVertexFormatElementClass_f, "hkVertexFormatElement", 0, 8, 0, 0, 0, 0, hkVertexFormat_ElementClass_Members_f, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb1f0
