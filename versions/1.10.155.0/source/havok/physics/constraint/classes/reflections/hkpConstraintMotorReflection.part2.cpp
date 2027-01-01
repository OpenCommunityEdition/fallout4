#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b11760
// `dynamic initializer for 'hkpConstraintMotorClass''   hkpconstraintmotorreflection.cpp:77
namespace f4m_142b11770 {
extern unsigned char hkpConstraintMotorEnums[];
extern unsigned char hkpConstraintMotorClass_Members_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkpConstraintMotorClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpConstraintMotorClass()
{
    hkClass_ctor(hkpConstraintMotorClass_f, "hkpConstraintMotor", hkReferencedObjectClass_f, 24, 0, 0, hkpConstraintMotorEnums, 1, hkpConstraintMotorClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b11770

// @f4 0x142b117d0
// `dynamic initializer for 'hkpConstraintMotorClass_Members''   hkpconstraintmotorreflection.cpp:60
namespace f4m_142b117e0 {
extern uint64_t hkpConstraintMotorMotorTypeEnum;
extern uint64_t DAT_143861dc0;

void init_hkpConstraintMotorClass_Members()
{
    DAT_143861dc0 = hkpConstraintMotorMotorTypeEnum;
}
}   // namespace f4m_142b117e0
