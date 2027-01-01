#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/physics/constraint/motor/hkpconstraintmotor.h"

extern const hkClass hkpConstraintMotorClass;
extern const hkClassEnum *hkpConstraintMotorMotorTypeEnum;
extern const hkClass hkReferencedObjectClass;

static const hkInternalClassEnumItem hkpConstraintMotorMotorTypeEnumItems[] = {
    {0, "TYPE_INVALID"},
    {1, "TYPE_POSITION"},
    {2, "TYPE_VELOCITY"},
    {3, "TYPE_SPRING_DAMPER"},
    {4, "TYPE_CALLBACK"},
    {5, "TYPE_MAX"},
};

static const hkInternalClassEnum hkpConstraintMotorEnums[] = {
    {"MotorType", hkpConstraintMotorMotorTypeEnumItems, 6, 0, 0},
};

const hkClassEnum *hkpConstraintMotorMotorTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpConstraintMotorEnums[0]);

static const hkInternalClassMember hkpConstraintMotorClass_Members[] = {
    {"type", 0, hkpConstraintMotorMotorTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkpConstraintMotor, m_type), 0},
};

const hkClass hkpConstraintMotorClass(
    "hkpConstraintMotor",
    &hkReferencedObjectClass,
    sizeof(hkpConstraintMotor),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpConstraintMotorEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpConstraintMotorClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpConstraintMotor::staticClass() {
    return hkpConstraintMotorClass;
}
