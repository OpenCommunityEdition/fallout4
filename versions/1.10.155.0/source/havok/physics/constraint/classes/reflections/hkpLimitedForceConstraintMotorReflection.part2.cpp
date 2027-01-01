#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12660
// hkpLimitedForceConstraintMotor::staticClass   hkplimitedforceconstraintmotorreflection.cpp:61
namespace f4m_141e12670 {
extern unsigned char hkpLimitedForceConstraintMotorClass_f[];

void* hkpLimitedForceConstraintMotor_staticClass()
{
    return hkpLimitedForceConstraintMotorClass_f;
}
}   // namespace f4m_141e12670

// @f4 0x142b13b60
// `dynamic initializer for 'hkpLimitedForceConstraintMotorClass''   hkplimitedforceconstraintmotorreflection.cpp:58
namespace f4m_142b13b70 {
extern unsigned char hkpLimitedForceConstraintMotorClass_Members[];
extern unsigned char hkpConstraintMotorClass[];
extern unsigned char hkpLimitedForceConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLimitedForceConstraintMotorClass()
{
    hkClass_ctor(hkpLimitedForceConstraintMotorClass_f, "hkpLimitedForceConstraintMotor", hkpConstraintMotorClass, 32, 0, 0, 0, 0, hkpLimitedForceConstraintMotorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b13b70
