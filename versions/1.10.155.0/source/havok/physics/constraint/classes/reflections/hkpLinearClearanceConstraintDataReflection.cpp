#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/clearance/hkplinearclearanceconstraintdata.h"

extern const hkClass hkpLinearClearanceConstraintDataAtomsClass;
extern const hkClass hkpLinearClearanceConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpLinMotorConstraintAtomClass;
extern const hkClass hkpLinFrictionConstraintAtomClass;
extern const hkClass hkpAngConstraintAtomClass;
extern const hkClass hkpLinLimitConstraintAtomClass;
extern const hkTypeInfo hkpLinearClearanceConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpLinearClearanceConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpLinearClearanceConstraintDataAtomsAxisEnumItems[] = {
    {0, "AXIS_SHAFT"},
    {1, "AXIS_PERP_TO_SHAFT"},
};

static const hkInternalClassEnum hkpLinearClearanceConstraintDataAtomsEnums[] = {
    {"Axis", hkpLinearClearanceConstraintDataAtomsAxisEnumItems, 2, 0, 0},
};

const hkClassEnum *hkpLinearClearanceConstraintDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpLinearClearanceConstraintDataAtomsEnums[0]);

static const hkInternalClassMember hkpLinearClearanceConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_transforms), 0},
    {"motor", &hkpLinMotorConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_motor), 0},
    {"friction0", &hkpLinFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_friction0), 0},
    {"friction1", &hkpLinFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_friction1), 0},
    {"friction2", &hkpLinFrictionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_friction2), 0},
    {"ang", &hkpAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_ang), 0},
    {"linLimit0", &hkpLinLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_linLimit0), 0},
    {"linLimit1", &hkpLinLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_linLimit1), 0},
    {"linLimit2", &hkpLinLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpLinearClearanceConstraintData::Atoms, m_linLimit2), 0},
};

const hkClass hkpLinearClearanceConstraintDataAtomsClass(
    "hkpLinearClearanceConstraintDataAtoms",
    0,
    sizeof(hkpLinearClearanceConstraintData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpLinearClearanceConstraintDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpLinearClearanceConstraintData_AtomsClass_Members),
    9,
    0,
    0,
    0,
    0);

const hkClass &hkpLinearClearanceConstraintData::Atoms::staticClass() {
    return hkpLinearClearanceConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpLinearClearanceConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinearClearanceConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms(void *p) {
    static_cast<hkpLinearClearanceConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpLinearClearanceConstraintDataAtomsTypeInfo(
    "hkpLinearClearanceConstraintDataAtoms",
    "!hkpLinearClearanceConstraintData::Atoms",
    finishLoadedObjecthkpLinearClearanceConstraintDataAtoms,
    cleanupLoadedObjecthkpLinearClearanceConstraintDataAtoms,
    0,
    sizeof(hkpLinearClearanceConstraintData::Atoms));

static const hkInternalClassEnumItem hkpLinearClearanceConstraintDataTypeEnumItems[] = {
    {0, "PRISMATIC"},
    {1, "HINGE"},
    {2, "BALL_SOCKET"},
};

static const hkInternalClassEnum hkpLinearClearanceConstraintDataEnums[] = {
    {"Type", hkpLinearClearanceConstraintDataTypeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpLinearClearanceConstraintDataTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpLinearClearanceConstraintDataEnums[0]);

static const hkInternalClassMember hkpLinearClearanceConstraintDataClass_Members[] = {
    {"atoms", &hkpLinearClearanceConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpLinearClearanceConstraintData, m_atoms), 0},
};

const hkClass hkpLinearClearanceConstraintDataClass(
    "hkpLinearClearanceConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpLinearClearanceConstraintData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpLinearClearanceConstraintDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpLinearClearanceConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpLinearClearanceConstraintData::staticClass() {
    return hkpLinearClearanceConstraintDataClass;
}

static void finishLoadedObjecthkpLinearClearanceConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpLinearClearanceConstraintData(f);
}

static void cleanupLoadedObjecthkpLinearClearanceConstraintData(void *p) {
    static_cast<hkpLinearClearanceConstraintData *>(p)->~hkpLinearClearanceConstraintData();
}

static const void *getVtablehkpLinearClearanceConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpLinearClearanceConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpLinearClearanceConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpLinearClearanceConstraintDataTypeInfo(
    "hkpLinearClearanceConstraintData",
    "!hkpLinearClearanceConstraintData",
    finishLoadedObjecthkpLinearClearanceConstraintData,
    cleanupLoadedObjecthkpLinearClearanceConstraintData,
    getVtablehkpLinearClearanceConstraintData(),
    sizeof(hkpLinearClearanceConstraintData));
