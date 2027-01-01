#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aeb240
// `dynamic initializer for 'hkVertexFormat_ElementClass_Members''   hkmeshvertexbufferreflection.cpp:172
namespace f4m_142aeb250 {
extern void* hkVertexFormatComponentTypeEnum;
extern void* hkVertexFormatComponentUsageEnum;
extern void* hkVertexFormatHintFlagsEnum;
extern void* DAT_143841890;
extern void* DAT_1438418e0;
extern void* DAT_143841930;

void init_hkVertexFormat_ElementClass_Members()
{
    DAT_143841890 = hkVertexFormatComponentTypeEnum;
    DAT_1438418e0 = hkVertexFormatComponentUsageEnum;
    DAT_143841930 = hkVertexFormatHintFlagsEnum;
}
}   // namespace f4m_142aeb250
