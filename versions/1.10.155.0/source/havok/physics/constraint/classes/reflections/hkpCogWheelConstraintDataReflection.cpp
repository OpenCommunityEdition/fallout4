#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h"

extern const hkClass hkpCogWheelConstraintDataAtomsClass;
extern const hkClass hkpCogWheelConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpCogWheelConstraintAtomClass;
extern const hkTypeInfo hkpCogWheelConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpCogWheelConstraintDataTypeInfo;

static const hkInternalClassMember hkpCogWheelConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintData::Atoms, m_transforms), 0},
    {"cogWheels", &hkpCogWheelConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpCogWheelConstraintData::Atoms, m_cogWheels), 0},
};

const hkClass hkpCogWheelConstraintDataAtomsClass(
    "hkpCogWheelConstraintDataAtoms",
    0,
    sizeof(hkpCogWheelConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpCogWheelConstraintData_AtomsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpCogWheelConstraintData::Atoms::staticClass() {
    return hkpCogWheelConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpCogWheelConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpCogWheelConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpCogWheelConstraintDataAtoms(void *p) {
    static_cast<hkpCogWheelConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpCogWheelConstraintDataAtomsTypeInfo(
    "hkpCogWheelConstraintDataAtoms",
    "!hkpCogWheelConstraintData::Atoms",
    finishLoadedObjecthkpCogWheelConstraintDataAtoms,
    cleanupLoadedObjecthkpCogWheelConstraintDataAtoms,
    0,
    sizeof(hkpCogWheelConstraintData::Atoms));

static const hkInternalClassMember hkpCogWheelConstraintDataClass_Members[] = {
    {"atoms", &hkpCogWheelConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpCogWheelConstraintData, m_atoms), 0},
};

const hkClass hkpCogWheelConstraintDataClass(
    "hkpCogWheelConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpCogWheelConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpCogWheelConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpCogWheelConstraintData::staticClass() {
    return hkpCogWheelConstraintDataClass;
}

static void finishLoadedObjecthkpCogWheelConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpCogWheelConstraintData(f);
}

static void cleanupLoadedObjecthkpCogWheelConstraintData(void *p) {
    static_cast<hkpCogWheelConstraintData *>(p)->~hkpCogWheelConstraintData();
}

static const void *getVtablehkpCogWheelConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpCogWheelConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpCogWheelConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpCogWheelConstraintDataTypeInfo(
    "hkpCogWheelConstraintData",
    "!hkpCogWheelConstraintData",
    finishLoadedObjecthkpCogWheelConstraintData,
    cleanupLoadedObjecthkpCogWheelConstraintData,
    getVtablehkpCogWheelConstraintData(),
    sizeof(hkpCogWheelConstraintData));
