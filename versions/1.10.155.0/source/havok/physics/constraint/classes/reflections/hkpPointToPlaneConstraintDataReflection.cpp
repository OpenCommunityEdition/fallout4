#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/pointtoplane/hkppointtoplaneconstraintdata.h"

extern const hkClass hkpPointToPlaneConstraintDataAtomsClass;
extern const hkClass hkpPointToPlaneConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpLinConstraintAtomClass;
extern const hkTypeInfo hkpPointToPlaneConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpPointToPlaneConstraintDataTypeInfo;

static const hkInternalClassMember hkpPointToPlaneConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPointToPlaneConstraintData::Atoms, m_transforms), 0},
    {"lin", &hkpLinConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPointToPlaneConstraintData::Atoms, m_lin), 0},
};

const hkClass hkpPointToPlaneConstraintDataAtomsClass(
    "hkpPointToPlaneConstraintDataAtoms",
    0,
    sizeof(hkpPointToPlaneConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPointToPlaneConstraintData_AtomsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpPointToPlaneConstraintData::Atoms::staticClass() {
    return hkpPointToPlaneConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpPointToPlaneConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPointToPlaneConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms(void *p) {
    static_cast<hkpPointToPlaneConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpPointToPlaneConstraintDataAtomsTypeInfo(
    "hkpPointToPlaneConstraintDataAtoms",
    "!hkpPointToPlaneConstraintData::Atoms",
    finishLoadedObjecthkpPointToPlaneConstraintDataAtoms,
    cleanupLoadedObjecthkpPointToPlaneConstraintDataAtoms,
    0,
    sizeof(hkpPointToPlaneConstraintData::Atoms));

static const hkInternalClassMember hkpPointToPlaneConstraintDataClass_Members[] = {
    {"atoms", &hkpPointToPlaneConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpPointToPlaneConstraintData, m_atoms), 0},
};

const hkClass hkpPointToPlaneConstraintDataClass(
    "hkpPointToPlaneConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpPointToPlaneConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPointToPlaneConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpPointToPlaneConstraintData::staticClass() {
    return hkpPointToPlaneConstraintDataClass;
}

static void finishLoadedObjecthkpPointToPlaneConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPointToPlaneConstraintData(f);
}

static void cleanupLoadedObjecthkpPointToPlaneConstraintData(void *p) {
    static_cast<hkpPointToPlaneConstraintData *>(p)->~hkpPointToPlaneConstraintData();
}

static const void *getVtablehkpPointToPlaneConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPointToPlaneConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPointToPlaneConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpPointToPlaneConstraintDataTypeInfo(
    "hkpPointToPlaneConstraintData",
    "!hkpPointToPlaneConstraintData",
    finishLoadedObjecthkpPointToPlaneConstraintData,
    cleanupLoadedObjecthkpPointToPlaneConstraintData,
    getVtablehkpPointToPlaneConstraintData(),
    sizeof(hkpPointToPlaneConstraintData));
