#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/wheel/hkpwheelconstraintdata.h"

extern const hkClass hkpWheelConstraintDataAtomsClass;
extern const hkClass hkpWheelConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpLinLimitConstraintAtomClass;
extern const hkClass hkpLinSoftConstraintAtomClass;
extern const hkClass hkpLinConstraintAtomClass;
extern const hkClass hkpSetLocalRotationsConstraintAtomClass;
extern const hkClass hkp2dAngConstraintAtomClass;
extern const hkTypeInfo hkpWheelConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpWheelConstraintDataTypeInfo;

static const hkInternalClassEnumItem hkpWheelConstraintDataAtomsAxisEnumItems[] = {
    {0, "AXIS_SUSPENSION"},
    {1, "AXIS_PERP_SUSPENSION"},
    {0, "AXIS_AXLE"},
    {1, "AXIS_STEERING"},
};

static const hkInternalClassEnum hkpWheelConstraintDataAtomsEnums[] = {
    {"Axis", hkpWheelConstraintDataAtomsAxisEnumItems, 4, 0, 0},
};

const hkClassEnum *hkpWheelConstraintDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpWheelConstraintDataAtomsEnums[0]);

static const hkInternalClassMember hkpWheelConstraintData_AtomsClass_Members[] = {
    {"suspensionBase", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_suspensionBase), 0},
    {"lin0Limit", &hkpLinLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_lin0Limit), 0},
    {"lin0Soft", &hkpLinSoftConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_lin0Soft), 0},
    {"lin1", &hkpLinConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_lin1), 0},
    {"lin2", &hkpLinConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_lin2), 0},
    {"steeringBase", &hkpSetLocalRotationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_steeringBase), 0},
    {"2dAng", &hkp2dAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData::Atoms, m_2dAng), 0},
};

const hkClass hkpWheelConstraintDataAtomsClass(
    "hkpWheelConstraintDataAtoms",
    0,
    sizeof(hkpWheelConstraintData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpWheelConstraintDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpWheelConstraintData_AtomsClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelConstraintData::Atoms::staticClass() {
    return hkpWheelConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpWheelConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWheelConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpWheelConstraintDataAtoms(void *p) {
    static_cast<hkpWheelConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpWheelConstraintDataAtomsTypeInfo(
    "hkpWheelConstraintDataAtoms",
    "!hkpWheelConstraintData::Atoms",
    finishLoadedObjecthkpWheelConstraintDataAtoms,
    cleanupLoadedObjecthkpWheelConstraintDataAtoms,
    0,
    sizeof(hkpWheelConstraintData::Atoms));

static const hkInternalClassMember hkpWheelConstraintDataClass_Members[] = {
    {"atoms", &hkpWheelConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpWheelConstraintData, m_atoms), 0},
    {"initialAxleInB", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData, m_initialAxleInB), 0},
    {"initialSteeringAxisInB", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpWheelConstraintData, m_initialSteeringAxisInB), 0},
};

const hkClass hkpWheelConstraintDataClass(
    "hkpWheelConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpWheelConstraintData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpWheelConstraintDataClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpWheelConstraintData::staticClass() {
    return hkpWheelConstraintDataClass;
}

static void finishLoadedObjecthkpWheelConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpWheelConstraintData(f);
}

static void cleanupLoadedObjecthkpWheelConstraintData(void *p) {
    static_cast<hkpWheelConstraintData *>(p)->~hkpWheelConstraintData();
}

static const void *getVtablehkpWheelConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpWheelConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpWheelConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpWheelConstraintDataTypeInfo(
    "hkpWheelConstraintData",
    "!hkpWheelConstraintData",
    finishLoadedObjecthkpWheelConstraintData,
    cleanupLoadedObjecthkpWheelConstraintData,
    getVtablehkpWheelConstraintData(),
    sizeof(hkpWheelConstraintData));
