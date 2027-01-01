#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/stiffspring/hkpstiffspringconstraintdata.h"

extern const hkClass hkpStiffSpringConstraintDataAtomsClass;
extern const hkClass hkpStiffSpringConstraintDataClass;
extern const hkClass hkpSetLocalTranslationsConstraintAtomClass;
extern const hkClass hkpSetupStabilizationAtomClass;
extern const hkClass hkpStiffSpringConstraintAtomClass;
extern const hkTypeInfo hkpStiffSpringConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpStiffSpringConstraintDataTypeInfo;

static const hkInternalClassMember hkpStiffSpringConstraintData_AtomsClass_Members[] = {
    {"pivots", &hkpSetLocalTranslationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStiffSpringConstraintData::Atoms, m_pivots), 0},
    {"setupStabilization", &hkpSetupStabilizationAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStiffSpringConstraintData::Atoms, m_setupStabilization), 0},
    {"spring", &hkpStiffSpringConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpStiffSpringConstraintData::Atoms, m_spring), 0},
};

const hkClass hkpStiffSpringConstraintDataAtomsClass(
    "hkpStiffSpringConstraintDataAtoms",
    0,
    sizeof(hkpStiffSpringConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStiffSpringConstraintData_AtomsClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkpStiffSpringConstraintData::Atoms::staticClass() {
    return hkpStiffSpringConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpStiffSpringConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStiffSpringConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms(void *p) {
    static_cast<hkpStiffSpringConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpStiffSpringConstraintDataAtomsTypeInfo(
    "hkpStiffSpringConstraintDataAtoms",
    "!hkpStiffSpringConstraintData::Atoms",
    finishLoadedObjecthkpStiffSpringConstraintDataAtoms,
    cleanupLoadedObjecthkpStiffSpringConstraintDataAtoms,
    0,
    sizeof(hkpStiffSpringConstraintData::Atoms));

static const hkInternalClassMember hkpStiffSpringConstraintDataClass_Members[] = {
    {"atoms", &hkpStiffSpringConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpStiffSpringConstraintData, m_atoms), 0},
};

const hkClass hkpStiffSpringConstraintDataClass(
    "hkpStiffSpringConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpStiffSpringConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpStiffSpringConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpStiffSpringConstraintData::staticClass() {
    return hkpStiffSpringConstraintDataClass;
}

static void finishLoadedObjecthkpStiffSpringConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpStiffSpringConstraintData(f);
}

static void cleanupLoadedObjecthkpStiffSpringConstraintData(void *p) {
    static_cast<hkpStiffSpringConstraintData *>(p)->~hkpStiffSpringConstraintData();
}

static const void *getVtablehkpStiffSpringConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpStiffSpringConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpStiffSpringConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpStiffSpringConstraintDataTypeInfo(
    "hkpStiffSpringConstraintData",
    "!hkpStiffSpringConstraintData",
    finishLoadedObjecthkpStiffSpringConstraintData,
    cleanupLoadedObjecthkpStiffSpringConstraintData,
    getVtablehkpStiffSpringConstraintData(),
    sizeof(hkpStiffSpringConstraintData));
