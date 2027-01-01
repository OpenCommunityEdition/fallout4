#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x142b13070
// `dynamic initializer for 'hclRuntimeConversionInfoElementConversionClass''   hclruntimeconversioninforeflection.cpp:131
namespace f4m_142b13080 {
extern unsigned char hclRuntimeConversionInfo_ElementConversionClass_Members_f[];
extern unsigned char hclRuntimeConversionInfoElementConversionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoElementConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoElementConversionClass_f, "hclRuntimeConversionInfoElementConversion", 0, 3, 0, 0, 0, 0, hclRuntimeConversionInfo_ElementConversionClass_Members_f, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b13080
