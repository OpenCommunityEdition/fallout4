#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/pulley/hkppulleyconstraintdata.h"

extern const hkClass hkpPulleyConstraintDataAtomsClass;
extern const hkClass hkpPulleyConstraintDataClass;
extern const hkClass hkpSetLocalTranslationsConstraintAtomClass;
extern const hkClass hkpPulleyConstraintAtomClass;
extern const hkTypeInfo hkpPulleyConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpPulleyConstraintDataTypeInfo;

static const hkInternalClassMember hkpPulleyConstraintData_AtomsClass_Members[] = {
    {"translations", &hkpSetLocalTranslationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPulleyConstraintData::Atoms, m_translations), 0},
    {"pulley", &hkpPulleyConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPulleyConstraintData::Atoms, m_pulley), 0},
};

const hkClass hkpPulleyConstraintDataAtomsClass(
    "hkpPulleyConstraintDataAtoms",
    0,
    sizeof(hkpPulleyConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPulleyConstraintData_AtomsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpPulleyConstraintData::Atoms::staticClass() {
    return hkpPulleyConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpPulleyConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPulleyConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpPulleyConstraintDataAtoms(void *p) {
    static_cast<hkpPulleyConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpPulleyConstraintDataAtomsTypeInfo(
    "hkpPulleyConstraintDataAtoms",
    "!hkpPulleyConstraintData::Atoms",
    finishLoadedObjecthkpPulleyConstraintDataAtoms,
    cleanupLoadedObjecthkpPulleyConstraintDataAtoms,
    0,
    sizeof(hkpPulleyConstraintData::Atoms));

static const hkInternalClassMember hkpPulleyConstraintDataClass_Members[] = {
    {"atoms", &hkpPulleyConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpPulleyConstraintData, m_atoms), 0},
};

const hkClass hkpPulleyConstraintDataClass(
    "hkpPulleyConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpPulleyConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPulleyConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpPulleyConstraintData::staticClass() {
    return hkpPulleyConstraintDataClass;
}

static void finishLoadedObjecthkpPulleyConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPulleyConstraintData(f);
}

static void cleanupLoadedObjecthkpPulleyConstraintData(void *p) {
    static_cast<hkpPulleyConstraintData *>(p)->~hkpPulleyConstraintData();
}

static const void *getVtablehkpPulleyConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPulleyConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPulleyConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpPulleyConstraintDataTypeInfo(
    "hkpPulleyConstraintData",
    "!hkpPulleyConstraintData",
    finishLoadedObjecthkpPulleyConstraintData,
    cleanupLoadedObjecthkpPulleyConstraintData,
    getVtablehkpPulleyConstraintData(),
    sizeof(hkpPulleyConstraintData));
