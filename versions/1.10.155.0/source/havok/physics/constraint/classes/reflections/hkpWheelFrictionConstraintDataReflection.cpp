#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/wheelfriction/hkpwheelfrictionconstraintdata.h"

extern const hkClass hkpWheelFrictionConstraintDataRuntimeClass;
extern const hkClass hkpWheelFrictionConstraintDataAtomsClass;
extern const hkClass hkpWheelFrictionConstraintDataClass;
extern const hkTypeInfo hkpWheelFrictionConstraintDataRuntimeTypeInfo;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpWheelFrictionConstraintAtomClass;
extern const hkTypeInfo hkpWheelFrictionConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpWheelFrictionConstraintDataTypeInfo;

const hkClass hkpWheelFrictionConstraintDataRuntimeClass(
    "hkpWheelFrictionConstraintDataRuntime",
    0,
    sizeof(hkpWheelFrictionConstraintData::Runtime),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelFrictionConstraintData::Runtime::staticClass() {
    return hkpWheelFrictionConstraintDataRuntimeClass;
}

static void cleanupLoadedObjecthkpWheelFrictionConstraintDataRuntime(void *p) {
    static_cast<hkpWheelFrictionConstraintData::Runtime *>(p)->~Runtime();
}

const hkTypeInfo hkpWheelFrictionConstraintDataRuntimeTypeInfo(
    "hkpWheelFrictionConstraintDataRuntime",
    "!hkpWheelFrictionConstraintData::Runtime",
    0,
    cleanupLoadedObjecthkpWheelFrictionConstraintDataRuntime,
    0,
    sizeof(hkpWheelFrictionConstraintData::Runtime));

static const hkInternalClassMember hkpWheelFrictionConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintData::Atoms, m_transforms), 0},
    {"friction", &hkpWheelFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelFrictionConstraintData::Atoms, m_friction), 0},
};

const hkClass hkpWheelFrictionConstraintDataAtomsClass(
    "hkpWheelFrictionConstraintDataAtoms",
    0,
    sizeof(hkpWheelFrictionConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpWheelFrictionConstraintData_AtomsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelFrictionConstraintData::Atoms::staticClass() {
    return hkpWheelFrictionConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpWheelFrictionConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWheelFrictionConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpWheelFrictionConstraintDataAtoms(void *p) {
    static_cast<hkpWheelFrictionConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpWheelFrictionConstraintDataAtomsTypeInfo(
    "hkpWheelFrictionConstraintDataAtoms",
    "!hkpWheelFrictionConstraintData::Atoms",
    finishLoadedObjecthkpWheelFrictionConstraintDataAtoms,
    cleanupLoadedObjecthkpWheelFrictionConstraintDataAtoms,
    0,
    sizeof(hkpWheelFrictionConstraintData::Atoms));

static const hkInternalClassMember hkpWheelFrictionConstraintDataClass_Members[] = {
    {"atoms", &hkpWheelFrictionConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpWheelFrictionConstraintData, m_atoms), 0},
};

const hkClass hkpWheelFrictionConstraintDataClass(
    "hkpWheelFrictionConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpWheelFrictionConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpWheelFrictionConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelFrictionConstraintData::staticClass() {
    return hkpWheelFrictionConstraintDataClass;
}

static void finishLoadedObjecthkpWheelFrictionConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWheelFrictionConstraintData(f);
}

static void cleanupLoadedObjecthkpWheelFrictionConstraintData(void *p) {
    static_cast<hkpWheelFrictionConstraintData *>(p)->~hkpWheelFrictionConstraintData();
}

static const void *getVtablehkpWheelFrictionConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpWheelFrictionConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpWheelFrictionConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpWheelFrictionConstraintDataTypeInfo(
    "hkpWheelFrictionConstraintData",
    "!hkpWheelFrictionConstraintData",
    finishLoadedObjecthkpWheelFrictionConstraintData,
    cleanupLoadedObjecthkpWheelFrictionConstraintData,
    getVtablehkpWheelFrictionConstraintData(),
    sizeof(hkpWheelFrictionConstraintData));
