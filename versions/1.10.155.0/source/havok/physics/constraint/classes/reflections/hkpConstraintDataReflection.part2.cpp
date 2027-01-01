#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89520
// hkpConstraintData::staticClass   hkpconstraintdatareflection.cpp:121
namespace f4m_141a89530 {
extern unsigned char hkpConstraintDataClass_f[];

void* hkpConstraintData_staticClass()
{
    return hkpConstraintDataClass_f;
}
}   // namespace f4m_141a89530

// @f4 0x142ae9180
// `dynamic initializer for 'hkpConstraintDataClass''   hkpconstraintdatareflection.cpp:118
namespace f4m_142ae9190 {
extern unsigned char hkpConstraintDataEnums[];
extern unsigned char hkpConstraintDataClass_Members[];
extern unsigned char hkpConstraintData_Default[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkpConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpConstraintDataClass()
{
    hkClass_ctor(hkpConstraintDataClass_f, "hkpConstraintData", hkReferencedObjectClass_f, 24, 0, 0, hkpConstraintDataEnums, 1, hkpConstraintDataClass_Members, 1, hkpConstraintData_Default, 0, 0, 0);
}
}   // namespace f4m_142ae9190
