#include "f4_common.h"


// @f4 0x142b07a80
// `dynamic initializer for 'hkpWrappedConstraintDataClass''   hkpwrappedconstraintdatareflection.cpp:59
namespace f4m_142b07a90 {
extern unsigned char hkpWrappedConstraintData_Members[];
extern unsigned char hkpConstraintDataClass[];
extern unsigned char hkpWrappedConstraintDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpWrappedConstraintDataClass()
{
    hkClass_ctor(hkpWrappedConstraintDataClass_f, "hkpWrappedConstraintData", hkpConstraintDataClass, 32, 0, 0, 0, 0, hkpWrappedConstraintData_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b07a90
