#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/hingelimits/hkphingelimitsdata.h"

extern const hkClass hkpHingeLimitsDataAtomsClass;
extern const hkClass hkpHingeLimitsDataClass;
extern const hkClass hkpSetLocalRotationsConstraintAtomClass;
extern const hkClass hkpAngLimitConstraintAtomClass;
extern const hkClass hkp2dAngConstraintAtomClass;
extern const hkTypeInfo hkpHingeLimitsDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpHingeLimitsDataTypeInfo;

static const hkInternalClassEnumItem hkpHingeLimitsDataAtomsAxisEnumItems[] = {
    {0, "AXIS_AXLE"},
    {1, "AXIS_PERP_TO_AXLE_1"},
    {2, "AXIS_PERP_TO_AXLE_2"},
};

static const hkInternalClassEnum hkpHingeLimitsDataAtomsEnums[] = {
    {"Axis", hkpHingeLimitsDataAtomsAxisEnumItems, 3, 0, 0},
};

const hkClassEnum *hkpHingeLimitsDataAtomsAxisEnum = reinterpret_cast<const hkClassEnum *>(&hkpHingeLimitsDataAtomsEnums[0]);

static const hkInternalClassMember hkpHingeLimitsData_AtomsClass_Members[] = {
    {"rotations", &hkpSetLocalRotationsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeLimitsData::Atoms, m_rotations), 0},
    {"angLimit", &hkpAngLimitConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeLimitsData::Atoms, m_angLimit), 0},
    {"2dAng", &hkp2dAngConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpHingeLimitsData::Atoms, m_2dAng), 0},
};

const hkClass hkpHingeLimitsDataAtomsClass(
    "hkpHingeLimitsDataAtoms",
    0,
    sizeof(hkpHingeLimitsData::Atoms),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpHingeLimitsDataAtomsEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpHingeLimitsData_AtomsClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkpHingeLimitsData::Atoms::staticClass() {
    return hkpHingeLimitsDataAtomsClass;
}

static void finishLoadedObjecthkpHingeLimitsDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpHingeLimitsData::Atoms(f);
}

static void cleanupLoadedObjecthkpHingeLimitsDataAtoms(void *p) {
    static_cast<hkpHingeLimitsData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpHingeLimitsDataAtomsTypeInfo(
    "hkpHingeLimitsDataAtoms",
    "!hkpHingeLimitsData::Atoms",
    finishLoadedObjecthkpHingeLimitsDataAtoms,
    cleanupLoadedObjecthkpHingeLimitsDataAtoms,
    0,
    sizeof(hkpHingeLimitsData::Atoms));

static const hkInternalClassMember hkpHingeLimitsDataClass_Members[] = {
    {"atoms", &hkpHingeLimitsDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpHingeLimitsData, m_atoms), 0},
};

const hkClass hkpHingeLimitsDataClass(
    "hkpHingeLimitsData",
    &hkpConstraintDataClass,
    sizeof(hkpHingeLimitsData),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpHingeLimitsDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpHingeLimitsData::staticClass() {
    return hkpHingeLimitsDataClass;
}

static void finishLoadedObjecthkpHingeLimitsData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpHingeLimitsData(f);
}

static void cleanupLoadedObjecthkpHingeLimitsData(void *p) {
    static_cast<hkpHingeLimitsData *>(p)->~hkpHingeLimitsData();
}

static const void *getVtablehkpHingeLimitsData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpHingeLimitsData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpHingeLimitsData(f);
    return u.pointer;
}

const hkTypeInfo hkpHingeLimitsDataTypeInfo(
    "hkpHingeLimitsData",
    "!hkpHingeLimitsData",
    finishLoadedObjecthkpHingeLimitsData,
    cleanupLoadedObjecthkpHingeLimitsData,
    getVtablehkpHingeLimitsData(),
    sizeof(hkpHingeLimitsData));
