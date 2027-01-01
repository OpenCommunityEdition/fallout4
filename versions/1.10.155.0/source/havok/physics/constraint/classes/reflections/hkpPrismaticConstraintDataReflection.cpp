#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/prismatic/hkpprismaticconstraintdata.h"

extern const hkClass hkpPrismaticConstraintDataAtomsClass;
extern const hkClass hkpPrismaticConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpLinMotorConstraintAtomClass;
extern const hkClass hkpLinFrictionConstraintAtomClass;
extern const hkClass hkpAngConstraintAtomClass;
extern const hkClass hkpLinConstraintAtomClass;
extern const hkClass hkpLinLimitConstraintAtomClass;
extern const hkTypeInfo hkpPrismaticConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpPrismaticConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpPrismaticConstraintDataAtomsAxisEnumItems[] = {
    {0, "AXIS_SHAFT"},
    {1, "AXIS_PERP_TO_SHAFT"},
};

static const hkInternalClassEnum hkpPrismaticConstraintDataAtomsEnums[] = {
    {"Axis", hkpPrismaticConstraintDataAtomsAxisEnumItems, 2, 0, 0},
};

const hkClassEnum *hkpPrismaticConstraintDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpPrismaticConstraintDataAtomsEnums[0]);

static const hkInternalClassMember hkpPrismaticConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_transforms), 0},
    {"motor", &hkpLinMotorConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_motor), 0},
    {"friction", &hkpLinFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_friction), 0},
    {"ang", &hkpAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_ang), 0},
    {"lin0", &hkpLinConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_lin0), 0},
    {"lin1", &hkpLinConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_lin1), 0},
    {"linLimit", &hkpLinLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpPrismaticConstraintData::Atoms, m_linLimit), 0},
};

const hkClass hkpPrismaticConstraintDataAtomsClass(
    "hkpPrismaticConstraintDataAtoms",
    0,
    sizeof(hkpPrismaticConstraintData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpPrismaticConstraintDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpPrismaticConstraintData_AtomsClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hkpPrismaticConstraintData::Atoms::staticClass() {
    return hkpPrismaticConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpPrismaticConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPrismaticConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpPrismaticConstraintDataAtoms(void *p) {
    static_cast<hkpPrismaticConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpPrismaticConstraintDataAtomsTypeInfo(
    "hkpPrismaticConstraintDataAtoms",
    "!hkpPrismaticConstraintData::Atoms",
    finishLoadedObjecthkpPrismaticConstraintDataAtoms,
    cleanupLoadedObjecthkpPrismaticConstraintDataAtoms,
    0,
    sizeof(hkpPrismaticConstraintData::Atoms));

static const hkInternalClassMember hkpPrismaticConstraintDataClass_Members[] = {
    {"atoms", &hkpPrismaticConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpPrismaticConstraintData, m_atoms), 0},
};

const hkClass hkpPrismaticConstraintDataClass(
    "hkpPrismaticConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpPrismaticConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpPrismaticConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpPrismaticConstraintData::staticClass() {
    return hkpPrismaticConstraintDataClass;
}

static void finishLoadedObjecthkpPrismaticConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpPrismaticConstraintData(f);
}

static void cleanupLoadedObjecthkpPrismaticConstraintData(void *p) {
    static_cast<hkpPrismaticConstraintData *>(p)->~hkpPrismaticConstraintData();
}

static const void *getVtablehkpPrismaticConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpPrismaticConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpPrismaticConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpPrismaticConstraintDataTypeInfo(
    "hkpPrismaticConstraintData",
    "!hkpPrismaticConstraintData",
    finishLoadedObjecthkpPrismaticConstraintData,
    cleanupLoadedObjecthkpPrismaticConstraintData,
    getVtablehkpPrismaticConstraintData(),
    sizeof(hkpPrismaticConstraintData));
