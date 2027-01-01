#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af9740
// `dynamic initializer for 'hkbProceduralBlenderGeneratorClass''   hkbproceduralblendergeneratorreflection.cpp:59
namespace f4m_142af9750 {
extern unsigned char hkbProceduralBlenderGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbProceduralBlenderGeneratorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbProceduralBlenderGeneratorClass()
{
    hkClass_ctor(hkbProceduralBlenderGeneratorClass_f, "hkbProceduralBlenderGenerator", hkbGeneratorClass, 144, 0, 0, 0, 0, hkbProceduralBlenderGenerator_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142af9750
