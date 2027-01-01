#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/hinge/hkphingeconstraintdata.h"

extern const hkClass hkpHingeConstraintDataAtomsClass;
extern const hkClass hkpHingeConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkp2dAngConstraintAtomClass;
extern const hkClass hkpBallSocketConstraintAtomClass;
extern const hkTypeInfo hkpHingeConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpHingeConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpHingeConstraintDataAtomsAxisEnumItems[] = {
    {0, "AXIS_AXLE"},
};

static const hkInternalClassEnum hkpHingeConstraintDataAtomsEnums[] = {
    {"Axis", hkpHingeConstraintDataAtomsAxisEnumItems, 1, 0, 0},
};

const hkClassEnum *hkpHingeConstraintDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpHingeConstraintDataAtomsEnums[0]);

static const hkInternalClassMember hkpHingeConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeConstraintData::Atoms, m_transforms), 0},
    {"setupStabilization", &hkpSetupStabilizationAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeConstraintData::Atoms, m_setupStabilization), 0},
    {"2dAng", &hkp2dAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeConstraintData::Atoms, m_2dAng), 0},
    {"ballSocket", &hkpBallSocketConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeConstraintData::Atoms, m_ballSocket), 0},
};

const hkClass hkpHingeConstraintDataAtomsClass(
    "hkpHingeConstraintDataAtoms",
    0,
    sizeof(hkpHingeConstraintData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpHingeConstraintDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpHingeConstraintData_AtomsClass_Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkpHingeConstraintData::Atoms::staticClass() {
    return hkpHingeConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpHingeConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpHingeConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpHingeConstraintDataAtoms(void *p) {
    static_cast<hkpHingeConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpHingeConstraintDataAtomsTypeInfo(
    "hkpHingeConstraintDataAtoms",
    "!hkpHingeConstraintData::Atoms",
    finishLoadedObjecthkpHingeConstraintDataAtoms,
    cleanupLoadedObjecthkpHingeConstraintDataAtoms,
    0,
    sizeof(hkpHingeConstraintData::Atoms));

static const hkInternalClassMember hkpHingeConstraintDataClass_Members[] = {
    {"atoms", &hkpHingeConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpHingeConstraintData, m_atoms), 0},
};

const hkClass hkpHingeConstraintDataClass(
    "hkpHingeConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpHingeConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpHingeConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpHingeConstraintData::staticClass() {
    return hkpHingeConstraintDataClass;
}

static void finishLoadedObjecthkpHingeConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpHingeConstraintData(f);
}

static void cleanupLoadedObjecthkpHingeConstraintData(void *p) {
    static_cast<hkpHingeConstraintData *>(p)->~hkpHingeConstraintData();
}

static const void *getVtablehkpHingeConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpHingeConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpHingeConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpHingeConstraintDataTypeInfo(
    "hkpHingeConstraintData",
    "!hkpHingeConstraintData",
    finishLoadedObjecthkpHingeConstraintData,
    cleanupLoadedObjecthkpHingeConstraintData,
    getVtablehkpHingeConstraintData(),
    sizeof(hkpHingeConstraintData));
