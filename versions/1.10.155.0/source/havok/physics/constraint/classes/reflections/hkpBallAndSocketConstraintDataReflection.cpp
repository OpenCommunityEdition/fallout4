#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/ballandsocket/hkpballandsocketconstraintdata.h"

extern const hkClass hkpBallAndSocketConstraintDataAtomsClass;
extern const hkClass hkpBallAndSocketConstraintDataClass;
extern const hkClass hkpSetLocalTranslationsConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkpBallSocketConstraintAtomClass;
extern const hkTypeInfo hkpBallAndSocketConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpBallAndSocketConstraintDataTypeInfo;

static const hkInternalClassMember hkpBallAndSocketConstraintData_AtomsClass_Members[] = {
    {"pivots", &hkpSetLocalTranslationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallAndSocketConstraintData::Atoms, m_pivots), 0},
    {"setupStabilization", &hkpSetupStabilizationAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallAndSocketConstraintData::Atoms, m_setupStabilization), 0},
    {"ballSocket", &hkpBallSocketConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpBallAndSocketConstraintData::Atoms, m_ballSocket), 0},
};

const hkClass hkpBallAndSocketConstraintDataAtomsClass(
    "hkpBallAndSocketConstraintDataAtoms",
    0,
    sizeof(hkpBallAndSocketConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBallAndSocketConstraintData_AtomsClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpBallAndSocketConstraintData::Atoms::staticClass() {
    return hkpBallAndSocketConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpBallAndSocketConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBallAndSocketConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms(void *p) {
    static_cast<hkpBallAndSocketConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpBallAndSocketConstraintDataAtomsTypeInfo(
    "hkpBallAndSocketConstraintDataAtoms",
    "!hkpBallAndSocketConstraintData::Atoms",
    finishLoadedObjecthkpBallAndSocketConstraintDataAtoms,
    cleanupLoadedObjecthkpBallAndSocketConstraintDataAtoms,
    0,
    sizeof(hkpBallAndSocketConstraintData::Atoms));

static const hkInternalClassMember hkpBallAndSocketConstraintDataClass_Members[] = {
    {"atoms", &hkpBallAndSocketConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpBallAndSocketConstraintData, m_atoms), 0},
};

const hkClass hkpBallAndSocketConstraintDataClass(
    "hkpBallAndSocketConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpBallAndSocketConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpBallAndSocketConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpBallAndSocketConstraintData::staticClass() {
    return hkpBallAndSocketConstraintDataClass;
}

static void finishLoadedObjecthkpBallAndSocketConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpBallAndSocketConstraintData(f);
}

static void cleanupLoadedObjecthkpBallAndSocketConstraintData(void *p) {
    static_cast<hkpBallAndSocketConstraintData *>(p)->~hkpBallAndSocketConstraintData();
}

static const void *getVtablehkpBallAndSocketConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpBallAndSocketConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpBallAndSocketConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpBallAndSocketConstraintDataTypeInfo(
    "hkpBallAndSocketConstraintData",
    "!hkpBallAndSocketConstraintData",
    finishLoadedObjecthkpBallAndSocketConstraintData,
    cleanupLoadedObjecthkpBallAndSocketConstraintData,
    getVtablehkpBallAndSocketConstraintData(),
    sizeof(hkpBallAndSocketConstraintData));
