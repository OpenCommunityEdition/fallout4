#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/fixed/hkpfixedconstraintdata.h"

extern const hkClass hkpFixedConstraintDataAtomsClass;
extern const hkClass hkpFixedConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkpBallSocketConstraintAtomClass;
extern const hkClass hkp3dAngConstraintAtomClass;
extern const hkTypeInfo hkpFixedConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpFixedConstraintDataTypeInfo;

static const hkInternalClassMember hkpFixedConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpFixedConstraintData::Atoms, m_transforms), 0},
    {"setupStabilization", &hkpSetupStabilizationAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpFixedConstraintData::Atoms, m_setupStabilization), 0},
    {"ballSocket", &hkpBallSocketConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpFixedConstraintData::Atoms, m_ballSocket), 0},
    {"ang", &hkp3dAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpFixedConstraintData::Atoms, m_ang), 0},
};

const hkClass hkpFixedConstraintDataAtomsClass(
    "hkpFixedConstraintDataAtoms",
    0,
    sizeof(hkpFixedConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpFixedConstraintData_AtomsClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpFixedConstraintData::Atoms::staticClass() {
    return hkpFixedConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpFixedConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpFixedConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpFixedConstraintDataAtoms(void *p) {
    static_cast<hkpFixedConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpFixedConstraintDataAtomsTypeInfo(
    "hkpFixedConstraintDataAtoms",
    "!hkpFixedConstraintData::Atoms",
    finishLoadedObjecthkpFixedConstraintDataAtoms,
    cleanupLoadedObjecthkpFixedConstraintDataAtoms,
    0,
    sizeof(hkpFixedConstraintData::Atoms));

static const hkInternalClassMember hkpFixedConstraintDataClass_Members[] = {
    {"atoms", &hkpFixedConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpFixedConstraintData, m_atoms), 0},
};

const hkClass hkpFixedConstraintDataClass(
    "hkpFixedConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpFixedConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpFixedConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpFixedConstraintData::staticClass() {
    return hkpFixedConstraintDataClass;
}

static void finishLoadedObjecthkpFixedConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpFixedConstraintData(f);
}

static void cleanupLoadedObjecthkpFixedConstraintData(void *p) {
    static_cast<hkpFixedConstraintData *>(p)->~hkpFixedConstraintData();
}

static const void *getVtablehkpFixedConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpFixedConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpFixedConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpFixedConstraintDataTypeInfo(
    "hkpFixedConstraintData",
    "!hkpFixedConstraintData",
    finishLoadedObjecthkpFixedConstraintData,
    cleanupLoadedObjecthkpFixedConstraintData,
    getVtablehkpFixedConstraintData(),
    sizeof(hkpFixedConstraintData));
