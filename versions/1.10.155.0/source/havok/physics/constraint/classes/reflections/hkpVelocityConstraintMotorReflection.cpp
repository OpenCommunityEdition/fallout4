#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/motor/velocity/hkpvelocityconstraintmotor.h"

extern const hkClass hkpVelocityConstraintMotorClass;
extern const hkClass hkpLimitedForceConstraintMotorClass;
extern const hkTypeInfo hkpVelocityConstraintMotorTypeInfo;

static const hkInternalClassMember hkpVelocityConstraintMotorClass_Members[] = {
    {"tau", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVelocityConstraintMotor, m_tau), 0},
    {"velocityTarget", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVelocityConstraintMotor, m_velocityTarget), 0},
    {"useVelocityTargetFromConstraintTargets", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpVelocityConstraintMotor, m_useVelocityTargetFromConstraintTargets), 0},
};

const hkClass hkpVelocityConstraintMotorClass(
    "hkpVelocityConstraintMotor",
    &hkpLimitedForceConstraintMotorClass,
    sizeof(hkpVelocityConstraintMotor),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpVelocityConstraintMotorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpVelocityConstraintMotor::staticClass() {
    return hkpVelocityConstraintMotorClass;
}

static void finishLoadedObjecthkpVelocityConstraintMotor(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpVelocityConstraintMotor(f);
}

static void cleanupLoadedObjecthkpVelocityConstraintMotor(void *p) {
    static_cast<hkpVelocityConstraintMotor *>(p)->~hkpVelocityConstraintMotor();
}

static const void *getVtablehkpVelocityConstraintMotor() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpVelocityConstraintMotor)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpVelocityConstraintMotor(f);
    return u.pointer;
}

const hkTypeInfo hkpVelocityConstraintMotorTypeInfo(
    "hkpVelocityConstraintMotor",
    "!hkpVelocityConstraintMotor",
    finishLoadedObjecthkpVelocityConstraintMotor,
    cleanupLoadedObjecthkpVelocityConstraintMotor,
    getVtablehkpVelocityConstraintMotor(),
    sizeof(hkpVelocityConstraintMotor));
