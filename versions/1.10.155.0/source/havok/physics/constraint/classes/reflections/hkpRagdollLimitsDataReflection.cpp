#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/ragdolllimits/hkpragdolllimitsdata.h"

extern const hkClass hkpRagdollLimitsDataAtomsClass;
extern const hkClass hkpRagdollLimitsDataClass;
extern const hkClass hkpSetLocalRotationsConstraintAtomClass;
extern const hkClass hkpTwistLimitConstraintAtomClass;
extern const hkClass hkpConeLimitConstraintAtomClass;
extern const hkTypeInfo hkpRagdollLimitsDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpRagdollLimitsDataTypeInfo;

static const hkInternalClassEnumItem hkpRagdollLimitsDataAtomsAxisEnumItems[] = {
    {0, "AXIS_TWIST"},
    {1, "AXIS_PLANES"},
    {2, "AXIS_CROSS_PRODUCT"},
};

static const hkInternalClassEnum hkpRagdollLimitsDataAtomsEnums[] = {
    {"Axis", hkpRagdollLimitsDataAtomsAxisEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpRagdollLimitsDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpRagdollLimitsDataAtomsEnums[0]);

static const hkInternalClassMember hkpRagdollLimitsData_AtomsClass_Members[] = {
    {"rotations", &hkpSetLocalRotationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollLimitsData::Atoms, m_rotations), 0},
    {"twistLimit", &hkpTwistLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollLimitsData::Atoms, m_twistLimit), 0},
    {"coneLimit", &hkpConeLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollLimitsData::Atoms, m_coneLimit), 0},
    {"planesLimit", &hkpConeLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRagdollLimitsData::Atoms, m_planesLimit), 0},
};

const hkClass hkpRagdollLimitsDataAtomsClass(
    "hkpRagdollLimitsDataAtoms",
    0,
    sizeof(hkpRagdollLimitsData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpRagdollLimitsDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpRagdollLimitsData_AtomsClass_Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkpRagdollLimitsData::Atoms::staticClass() {
    return hkpRagdollLimitsDataAtomsClass;
}

static void finishLoadedObjecthkpRagdollLimitsDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRagdollLimitsData::Atoms(f);
}

static void cleanupLoadedObjecthkpRagdollLimitsDataAtoms(void *p) {
    static_cast<hkpRagdollLimitsData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpRagdollLimitsDataAtomsTypeInfo(
    "hkpRagdollLimitsDataAtoms",
    "!hkpRagdollLimitsData::Atoms",
    finishLoadedObjecthkpRagdollLimitsDataAtoms,
    cleanupLoadedObjecthkpRagdollLimitsDataAtoms,
    0,
    sizeof(hkpRagdollLimitsData::Atoms));

static const hkInternalClassMember hkpRagdollLimitsDataClass_Members[] = {
    {"atoms", &hkpRagdollLimitsDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpRagdollLimitsData, m_atoms), 0},
};

const hkClass hkpRagdollLimitsDataClass(
    "hkpRagdollLimitsData",
    &hkpConstraintDataClass,
    sizeof(hkpRagdollLimitsData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpRagdollLimitsDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpRagdollLimitsData::staticClass() {
    return hkpRagdollLimitsDataClass;
}

static void cleanupLoadedObjecthkpRagdollLimitsData(void *p) {
    static_cast<hkpRagdollLimitsData *>(p)->~hkpRagdollLimitsData();
}

static const void *getVtablehkpRagdollLimitsData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpRagdollLimitsData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpRagdollLimitsData(f);
    return u.pointer;
}

static void finishLoadedObjecthkpRagdollLimitsData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRagdollLimitsData(f);
}

const hkTypeInfo hkpRagdollLimitsDataTypeInfo(
    "hkpRagdollLimitsData",
    "!hkpRagdollLimitsData",
    finishLoadedObjecthkpRagdollLimitsData,
    cleanupLoadedObjecthkpRagdollLimitsData,
    getVtablehkpRagdollLimitsData(),
    sizeof(hkpRagdollLimitsData));
