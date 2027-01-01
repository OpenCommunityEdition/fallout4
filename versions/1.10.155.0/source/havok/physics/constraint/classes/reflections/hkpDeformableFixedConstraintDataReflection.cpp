#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"

extern const hkClass hkpDeformableFixedConstraintDataAtomsClass;
extern const hkClass hkpDeformableFixedConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpDeformableLinConstraintAtomClass;
extern const hkClass hkpDeformableAngConstraintAtomClass;
extern const hkTypeInfo hkpDeformableFixedConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpDeformableFixedConstraintDataTypeInfo;

static const hkInternalClassMember hkpDeformableFixedConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableFixedConstraintData::Atoms, m_transforms), 0},
    {"lin", &hkpDeformableLinConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableFixedConstraintData::Atoms, m_lin), 0},
    {"ang", &hkpDeformableAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpDeformableFixedConstraintData::Atoms, m_ang), 0},
};

const hkClass hkpDeformableFixedConstraintDataAtomsClass(
    "hkpDeformableFixedConstraintDataAtoms",
    0,
    sizeof(hkpDeformableFixedConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpDeformableFixedConstraintData_AtomsClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpDeformableFixedConstraintData::Atoms::staticClass() {
    return hkpDeformableFixedConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpDeformableFixedConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpDeformableFixedConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpDeformableFixedConstraintDataAtoms(void *p) {
    static_cast<hkpDeformableFixedConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpDeformableFixedConstraintDataAtomsTypeInfo(
    "hkpDeformableFixedConstraintDataAtoms",
    "!hkpDeformableFixedConstraintData::Atoms",
    finishLoadedObjecthkpDeformableFixedConstraintDataAtoms,
    cleanupLoadedObjecthkpDeformableFixedConstraintDataAtoms,
    0,
    sizeof(hkpDeformableFixedConstraintData::Atoms));

static const hkInternalClassMember hkpDeformableFixedConstraintDataClass_Members[] = {
    {"atoms", &hkpDeformableFixedConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpDeformableFixedConstraintData, m_atoms), 0},
};

const hkClass hkpDeformableFixedConstraintDataClass(
    "hkpDeformableFixedConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpDeformableFixedConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpDeformableFixedConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpDeformableFixedConstraintData::staticClass() {
    return hkpDeformableFixedConstraintDataClass;
}

static void finishLoadedObjecthkpDeformableFixedConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpDeformableFixedConstraintData(f);
}

static void cleanupLoadedObjecthkpDeformableFixedConstraintData(void *p) {
    static_cast<hkpDeformableFixedConstraintData *>(p)->~hkpDeformableFixedConstraintData();
}

static const void *getVtablehkpDeformableFixedConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpDeformableFixedConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpDeformableFixedConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpDeformableFixedConstraintDataTypeInfo(
    "hkpDeformableFixedConstraintData",
    "!hkpDeformableFixedConstraintData",
    finishLoadedObjecthkpDeformableFixedConstraintData,
    cleanupLoadedObjecthkpDeformableFixedConstraintData,
    getVtablehkpDeformableFixedConstraintData(),
    sizeof(hkpDeformableFixedConstraintData));
