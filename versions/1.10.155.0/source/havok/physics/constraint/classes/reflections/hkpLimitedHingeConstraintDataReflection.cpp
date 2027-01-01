#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/limitedhinge/hkplimitedhingeconstraintdata.h"

extern const hkClass hkpLimitedHingeConstraintDataAtomsClass;
extern const hkClass hkpLimitedHingeConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkpAngMotorConstraintAtomClass;
extern const hkClass hkpAngFrictionConstraintAtomClass;
extern const hkClass hkpAngLimitConstraintAtomClass;
extern const hkClass hkp2dAngConstraintAtomClass;
extern const hkClass hkpBallSocketConstraintAtomClass;
extern const hkTypeInfo hkpLimitedHingeConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpLimitedHingeConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpLimitedHingeConstraintDataAtomsAxisEnumItems[] = {
    {0, "AXIS_AXLE"},
    {1, "AXIS_PERP_TO_AXLE_1"},
    {2, "AXIS_PERP_TO_AXLE_2"},
};

static const hkInternalClassEnum hkpLimitedHingeConstraintDataAtomsEnums[] = {
    {"Axis", hkpLimitedHingeConstraintDataAtomsAxisEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpLimitedHingeConstraintDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpLimitedHingeConstraintDataAtomsEnums[0]);

static const hkInternalClassMember hkpLimitedHingeConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_transforms), 0},
    {"setupStabilization", &hkpSetupStabilizationAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_setupStabilization), 0},
    {"angMotor", &hkpAngMotorConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_angMotor), 0},
    {"angFriction", &hkpAngFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_angFriction), 0},
    {"angLimit", &hkpAngLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_angLimit), 0},
    {"2dAng", &hkp2dAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_2dAng), 0},
    {"ballSocket", &hkpBallSocketConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLimitedHingeConstraintData::Atoms, m_ballSocket), 0},
};

const hkClass hkpLimitedHingeConstraintDataAtomsClass(
    "hkpLimitedHingeConstraintDataAtoms",
    0,
    sizeof(hkpLimitedHingeConstraintData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpLimitedHingeConstraintDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpLimitedHingeConstraintData_AtomsClass_Members),
    7,
    0,
    0,
    0,
    1);

const hkClass &hkpLimitedHingeConstraintData::Atoms::staticClass() {
    return hkpLimitedHingeConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpLimitedHingeConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLimitedHingeConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms(void *p) {
    static_cast<hkpLimitedHingeConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpLimitedHingeConstraintDataAtomsTypeInfo(
    "hkpLimitedHingeConstraintDataAtoms",
    "!hkpLimitedHingeConstraintData::Atoms",
    finishLoadedObjecthkpLimitedHingeConstraintDataAtoms,
    cleanupLoadedObjecthkpLimitedHingeConstraintDataAtoms,
    0,
    sizeof(hkpLimitedHingeConstraintData::Atoms));

static const hkInternalClassMember hkpLimitedHingeConstraintDataClass_Members[] = {
    {"atoms", &hkpLimitedHingeConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpLimitedHingeConstraintData, m_atoms), 0},
};

const hkClass hkpLimitedHingeConstraintDataClass(
    "hkpLimitedHingeConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpLimitedHingeConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpLimitedHingeConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpLimitedHingeConstraintData::staticClass() {
    return hkpLimitedHingeConstraintDataClass;
}

static void finishLoadedObjecthkpLimitedHingeConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLimitedHingeConstraintData(f);
}

static void cleanupLoadedObjecthkpLimitedHingeConstraintData(void *p) {
    static_cast<hkpLimitedHingeConstraintData *>(p)->~hkpLimitedHingeConstraintData();
}

static const void *getVtablehkpLimitedHingeConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpLimitedHingeConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpLimitedHingeConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpLimitedHingeConstraintDataTypeInfo(
    "hkpLimitedHingeConstraintData",
    "!hkpLimitedHingeConstraintData",
    finishLoadedObjecthkpLimitedHingeConstraintData,
    cleanupLoadedObjecthkpLimitedHingeConstraintData,
    getVtablehkpLimitedHingeConstraintData(),
    sizeof(hkpLimitedHingeConstraintData));
