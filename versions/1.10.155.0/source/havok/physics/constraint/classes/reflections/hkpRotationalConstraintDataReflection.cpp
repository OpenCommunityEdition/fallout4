#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/rotational/hkprotationalconstraintdata.h"

extern const hkClass hkpRotationalConstraintDataAtomsClass;
extern const hkClass hkpRotationalConstraintDataClass;
extern const hkClass hkpSetLocalRotationsConstraintAtomClass;
extern const hkClass hkpAngConstraintAtomClass;
extern const hkTypeInfo hkpRotationalConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpRotationalConstraintDataTypeInfo;

static const hkInternalClassMember hkpRotationalConstraintData_AtomsClass_Members[] = {
    {"rotations", &hkpSetLocalRotationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRotationalConstraintData::Atoms, m_rotations), 0},
    {"ang", &hkpAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRotationalConstraintData::Atoms, m_ang), 0},
};

const hkClass hkpRotationalConstraintDataAtomsClass(
    "hkpRotationalConstraintDataAtoms",
    0,
    sizeof(hkpRotationalConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpRotationalConstraintData_AtomsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpRotationalConstraintData::Atoms::staticClass() {
    return hkpRotationalConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpRotationalConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRotationalConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpRotationalConstraintDataAtoms(void *p) {
    static_cast<hkpRotationalConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpRotationalConstraintDataAtomsTypeInfo(
    "hkpRotationalConstraintDataAtoms",
    "!hkpRotationalConstraintData::Atoms",
    finishLoadedObjecthkpRotationalConstraintDataAtoms,
    cleanupLoadedObjecthkpRotationalConstraintDataAtoms,
    0,
    sizeof(hkpRotationalConstraintData::Atoms));

static const hkInternalClassMember hkpRotationalConstraintDataClass_Members[] = {
    {"atoms", &hkpRotationalConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpRotationalConstraintData, m_atoms), 0},
};

const hkClass hkpRotationalConstraintDataClass(
    "hkpRotationalConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpRotationalConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpRotationalConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpRotationalConstraintData::staticClass() {
    return hkpRotationalConstraintDataClass;
}

static void finishLoadedObjecthkpRotationalConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRotationalConstraintData(f);
}

static void cleanupLoadedObjecthkpRotationalConstraintData(void *p) {
    static_cast<hkpRotationalConstraintData *>(p)->~hkpRotationalConstraintData();
}

static const void *getVtablehkpRotationalConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpRotationalConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpRotationalConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpRotationalConstraintDataTypeInfo(
    "hkpRotationalConstraintData",
    "!hkpRotationalConstraintData",
    finishLoadedObjecthkpRotationalConstraintData,
    cleanupLoadedObjecthkpRotationalConstraintData,
    getVtablehkpRotationalConstraintData(),
    sizeof(hkpRotationalConstraintData));
