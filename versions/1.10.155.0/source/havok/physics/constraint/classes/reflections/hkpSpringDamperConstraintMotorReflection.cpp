#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/motor/springdamper/hkpspringdamperconstraintmotor.h"

extern const hkClass hkpSpringDamperConstraintMotorClass;
extern const hkClass hkpLimitedForceConstraintMotorClass;
extern const hkTypeInfo hkpSpringDamperConstraintMotorTypeInfo;

static const hkInternalClassMember hkpSpringDamperConstraintMotorClass_Members[] = {
    {"springConstant", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSpringDamperConstraintMotor, m_springConstant), 0},
    {"springDamping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpSpringDamperConstraintMotor, m_springDamping), 0},
};

const hkClass hkpSpringDamperConstraintMotorClass(
    "hkpSpringDamperConstraintMotor",
    &hkpLimitedForceConstraintMotorClass,
    sizeof(hkpSpringDamperConstraintMotor),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpSpringDamperConstraintMotorClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpSpringDamperConstraintMotor::staticClass() {
    return hkpSpringDamperConstraintMotorClass;
}

static void finishLoadedObjecthkpSpringDamperConstraintMotor(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpSpringDamperConstraintMotor(f);
}

static void cleanupLoadedObjecthkpSpringDamperConstraintMotor(void *p) {
    static_cast<hkpSpringDamperConstraintMotor *>(p)->~hkpSpringDamperConstraintMotor();
}

static const void *getVtablehkpSpringDamperConstraintMotor() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpSpringDamperConstraintMotor)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpSpringDamperConstraintMotor(f);
    return u.pointer;
}

const hkTypeInfo hkpSpringDamperConstraintMotorTypeInfo(
    "hkpSpringDamperConstraintMotor",
    "!hkpSpringDamperConstraintMotor",
    finishLoadedObjecthkpSpringDamperConstraintMotor,
    cleanupLoadedObjecthkpSpringDamperConstraintMotor,
    getVtablehkpSpringDamperConstraintMotor(),
    sizeof(hkpSpringDamperConstraintMotor));
