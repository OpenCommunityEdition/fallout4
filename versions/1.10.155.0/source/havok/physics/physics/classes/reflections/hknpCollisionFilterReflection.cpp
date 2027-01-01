#include "f4_common.h"


// @f4 0x142b0dcf0
// `dynamic initializer for 'hknpCollisionFilterClass''   hknpcollisionfilterreflection.cpp:79
namespace f4m_142b0dd00 {
extern unsigned char hknpCollisionFilterEnums[];
extern unsigned char hknpCollisionFilterClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpCollisionFilterClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCollisionFilterClass()
{
    hkClass_ctor(hknpCollisionFilterClass_f, "hknpCollisionFilter", hkReferencedObjectClass_f, 24, 0, 0, hknpCollisionFilterEnums, 1, hknpCollisionFilterClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b0dd00

// @f4 0x142b0dd60
// `dynamic initializer for 'hknpCollisionFilterClass_Members''   hknpcollisionfilterreflection.cpp:62
namespace f4m_142b0dd70 {
extern uint64_t hknpCollisionFilterTypeEnum;
extern uint64_t DAT_143860d78;

// src: REASONED; Copies the static scalar value.
void init_hknpCollisionFilterClass_Members() {
    DAT_143860d78 = hknpCollisionFilterTypeEnum;
}
}   // namespace f4m_142b0dd70
