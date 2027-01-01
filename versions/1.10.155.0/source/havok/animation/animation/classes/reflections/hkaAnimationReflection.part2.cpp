#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae4950
// `dynamic initializer for 'hkaAnimation::Members''   hkaanimationreflection.cpp:63
namespace f4m_142ae4960 {
extern uint64_t hkaAnimationAnimationTypeEnum;
extern uint64_t DAT_1438395f0;

void init_Members()
{
    DAT_1438395f0 = hkaAnimationAnimationTypeEnum;
}
}   // namespace f4m_142ae4960

// @f4 0x142ae4960
// `dynamic initializer for 'hkaAnimationClass''   hkaanimationreflection.cpp:85
namespace f4m_142ae4970 {
extern unsigned char hkaAnimationEnums[];
extern unsigned char hkaAnimation_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaAnimationClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaAnimationClass()
{
    hkClass_ctor(hkaAnimationClass_f, "hkaAnimation", hkReferencedObjectClass_f, 56, 0, 0, hkaAnimationEnums, 1, hkaAnimation_Members, 6, 0, 0, 0, 3);
}
}   // namespace f4m_142ae4970
