#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e0a140
// cleanupLoadedObjecthknpBodyQuality   hknpbodyqualityreflection.cpp:100
namespace f4m_141e0a150 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpBodyQuality_f() {
}
}   // namespace f4m_141e0a150

// @f4 0x142b12f70
// `dynamic initializer for 'hknpBodyQualityClass''   hknpbodyqualityreflection.cpp:90
namespace f4m_142b12f80 {
extern unsigned char hknpBodyQualityEnums[];
extern unsigned char hknpBodyQualityClass_Members_f[];
extern unsigned char hknpBodyQualityClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpBodyQualityClass()
{
    hkClass_ctor(hknpBodyQualityClass_f, "hknpBodyQuality", 0, 16, 0, 0, hknpBodyQualityEnums, 1, hknpBodyQualityClass_Members_f, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b12f80

// @f4 0x142b12fe0
// `dynamic initializer for 'hknpBodyQualityClass_Members''   hknpbodyqualityreflection.cpp:71
namespace f4m_142b12ff0 {
extern "C" uint64_t hknpBodyQualityFlagsEnumEnum;
extern "C" uint64_t DAT_143862948;
extern "C" uint64_t DAT_143862970;

extern "C" void init_hknpBodyQualityClass_Members()
{
    uint64_t value = hknpBodyQualityFlagsEnumEnum;
    DAT_143862948 = value;
    DAT_143862970 = value;
}
}   // namespace f4m_142b12ff0
