#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/ragdoll/hkpragdollconstraintdata.h"

extern const hkClass hkpRagdollConstraintDataAtomsClass;
extern const hkClass hkpRagdollConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkpRagdollMotorConstraintAtomClass;
extern const hkClass hkpAngFrictionConstraintAtomClass;
extern const hkClass hkpTwistLimitConstraintAtomClass;
extern const hkClass hkpConeLimitConstraintAtomClass;
extern const hkClass hkpBallSocketConstraintAtomClass;
extern const hkTypeInfo hkpRagdollConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpRagdollConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpRagdollConstraintDataAtomsAxisEnumItems[] = {
    {0, "AXIS_TWIST"},
    {1, "AXIS_PLANES"},
    {2, "AXIS_CROSS_PRODUCT"},
};

static const hkInternalClassEnum hkpRagdollConstraintDataAtomsEnums[] = {
    {"Axis", hkpRagdollConstraintDataAtomsAxisEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpRagdollConstraintDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpRagdollConstraintDataAtomsEnums[0]);

static const hkInternalClassMember hkpRagdollConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_transforms), 0},
    {"setupStabilization", &hkpSetupStabilizationAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_setupStabilization), 0},
    {"ragdollMotors", &hkpRagdollMotorConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_ragdollMotors), 0},
    {"angFriction", &hkpAngFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_angFriction), 0},
    {"twistLimit", &hkpTwistLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_twistLimit), 0},
    {"coneLimit", &hkpConeLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_coneLimit), 0},
    {"planesLimit", &hkpConeLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_planesLimit), 0},
    {"ballSocket", &hkpBallSocketConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollConstraintData::Atoms, m_ballSocket), 0},
};

const hkClass hkpRagdollConstraintDataAtomsClass(
    "hkpRagdollConstraintDataAtoms",
    0,
    sizeof(hkpRagdollConstraintData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpRagdollConstraintDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpRagdollConstraintData_AtomsClass_Members),
    8,
    0,
    0,
    0,
    1);

const hkClass &hkpRagdollConstraintData::Atoms::staticClass() {
    return hkpRagdollConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpRagdollConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRagdollConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpRagdollConstraintDataAtoms(void *p) {
    static_cast<hkpRagdollConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpRagdollConstraintDataAtomsTypeInfo(
    "hkpRagdollConstraintDataAtoms",
    "!hkpRagdollConstraintData::Atoms",
    finishLoadedObjecthkpRagdollConstraintDataAtoms,
    cleanupLoadedObjecthkpRagdollConstraintDataAtoms,
    0,
    sizeof(hkpRagdollConstraintData::Atoms));

static const hkInternalClassEnumItem hkpRagdollConstraintDataMotorIndexEnumItems[] = {
    {0, "MOTOR_TWIST"},
    {1, "MOTOR_PLANE"},
    {2, "MOTOR_CONE"},
};

static const hkInternalClassEnum hkpRagdollConstraintDataEnums[] = {
    {"MotorIndex", hkpRagdollConstraintDataMotorIndexEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpRagdollConstraintDataMotorIndexEnum = reinterpret_cast<const hkClassEnum *>(&hkpRagdollConstraintDataEnums[0]);

static const hkInternalClassMember hkpRagdollConstraintDataClass_Members[] = {
    {"atoms", &hkpRagdollConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpRagdollConstraintData, m_atoms), 0},
};

const hkClass hkpRagdollConstraintDataClass(
    "hkpRagdollConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpRagdollConstraintData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpRagdollConstraintDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpRagdollConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpRagdollConstraintData::staticClass() {
    return hkpRagdollConstraintDataClass;
}

static void cleanupLoadedObjecthkpRagdollConstraintData(void *p) {
    static_cast<hkpRagdollConstraintData *>(p)->~hkpRagdollConstraintData();
}

static const void *getVtablehkpRagdollConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpRagdollConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpRagdollConstraintData(f);
    return u.pointer;
}

static void finishLoadedObjecthkpRagdollConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRagdollConstraintData(f);
}

const hkTypeInfo hkpRagdollConstraintDataTypeInfo(
    "hkpRagdollConstraintData",
    "!hkpRagdollConstraintData",
    finishLoadedObjecthkpRagdollConstraintData,
    cleanupLoadedObjecthkpRagdollConstraintData,
    getVtablehkpRagdollConstraintData(),
    sizeof(hkpRagdollConstraintData));
