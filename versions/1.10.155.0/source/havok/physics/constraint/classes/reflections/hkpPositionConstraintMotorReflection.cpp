#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/motor/position/hkppositionconstraintmotor.h"

extern const hkClass hkpPositionConstraintMotorClass;
extern const hkClass hkpLimitedForceConstraintMotorClass;
extern const hkTypeInfo hkpPositionConstraintMotorTypeInfo;

static const hkInternalClassMember hkpPositionConstraintMotorClass_Members[] = {
    {"tau", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPositionConstraintMotor, m_tau), 0},
    {"damping", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPositionConstraintMotor, m_damping), 0},
    {"proportionalRecoveryVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPositionConstraintMotor, m_proportionalRecoveryVelocity), 0},
    {"constantRecoveryVelocity", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPositionConstraintMotor, m_constantRecoveryVelocity), 0},
};

const hkClass hkpPositionConstraintMotorClass(
    "hkpPositionConstraintMotor",
    &hkpLimitedForceConstraintMotorClass,
    sizeof(hkpPositionConstraintMotor),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPositionConstraintMotorClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpPositionConstraintMotor::staticClass() {
    return hkpPositionConstraintMotorClass;
}

static void finishLoadedObjecthkpPositionConstraintMotor(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPositionConstraintMotor(f);
}

static void cleanupLoadedObjecthkpPositionConstraintMotor(void *p) {
    static_cast<hkpPositionConstraintMotor *>(p)->~hkpPositionConstraintMotor();
}

static const void *getVtablehkpPositionConstraintMotor() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPositionConstraintMotor)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPositionConstraintMotor(f);
    return u.pointer;
}

const hkTypeInfo hkpPositionConstraintMotorTypeInfo(
    "hkpPositionConstraintMotor",
    "!hkpPositionConstraintMotor",
    finishLoadedObjecthkpPositionConstraintMotor,
    cleanupLoadedObjecthkpPositionConstraintMotor,
    getVtablehkpPositionConstraintMotor(),
    sizeof(hkpPositionConstraintMotor));
