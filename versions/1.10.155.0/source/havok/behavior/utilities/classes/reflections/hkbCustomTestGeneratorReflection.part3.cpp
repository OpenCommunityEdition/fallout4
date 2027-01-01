#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b04070
// `dynamic initializer for 'hkbCustomTestGeneratorClass''   hkbcustomtestgeneratorreflection.cpp:100
namespace f4m_142b04080 {
extern unsigned char hkbCustomTestGenerator_Members[];
extern unsigned char hkbCustomTestGenerator_Attributes[];
extern unsigned char hkbCustomTestGeneratorClass_f[];
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, uint32_t);

void init_hkbCustomTestGeneratorClass()
{
    hkClass_ctor(hkbCustomTestGeneratorClass_f, "hkbCustomTestGenerator", hkbCustomTestGeneratorAnnotatedTypesClass_f, 1680, 0, 0, 0, 0, hkbCustomTestGenerator_Members, 2, 0, hkbCustomTestGenerator_Attributes, 0, 4);
}
}   // namespace f4m_142b04080
