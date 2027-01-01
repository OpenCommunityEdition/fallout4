#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/constraint/data/rackandpinion/hkprackandpinionconstraintdata.h"

extern const hkClass hkpRackAndPinionConstraintDataAtomsClass;
extern const hkClass hkpRackAndPinionConstraintDataClass;
extern const hkClass hkpSetLocalTransformsConstraintAtomClass;
extern const hkClass hkpRackAndPinionConstraintAtomClass;
extern const hkTypeInfo hkpRackAndPinionConstraintDataAtomsTypeInfo;
extern const hkClass hkpConstraintDataClass;
extern const hkTypeInfo hkpRackAndPinionConstraintDataTypeInfo;

static const hkInternalClassMember hkpRackAndPinionConstraintData_AtomsClass_Members[] = {
    {"transforms", &hkpSetLocalTransformsConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintData::Atoms, m_transforms), 0},
    {"rackAndPinion", &hkpRackAndPinionConstraintAtomClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkpRackAndPinionConstraintData::Atoms, m_rackAndPinion), 0},
};

const hkClass hkpRackAndPinionConstraintDataAtomsClass(
    "hkpRackAndPinionConstraintDataAtoms",
    0,
    sizeof(hkpRackAndPinionConstraintData::Atoms),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkpRackAndPinionConstraintData_AtomsClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkpRackAndPinionConstraintData::Atoms::staticClass() {
    return hkpRackAndPinionConstraintDataAtomsClass;
}

static void finishLoadedObjecthkpRackAndPinionConstraintDataAtoms(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRackAndPinionConstraintData::Atoms(f);
}

static void cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms(void *p) {
    static_cast<hkpRackAndPinionConstraintData::Atoms *>(p)->~Atoms();
}

const hkTypeInfo hkpRackAndPinionConstraintDataAtomsTypeInfo(
    "hkpRackAndPinionConstraintDataAtoms",
    "!hkpRackAndPinionConstraintData::Atoms",
    finishLoadedObjecthkpRackAndPinionConstraintDataAtoms,
    cleanupLoadedObjecthkpRackAndPinionConstraintDataAtoms,
    0,
    sizeof(hkpRackAndPinionConstraintData::Atoms));

static const hkInternalClassEnumItem hkpRackAndPinionConstraintDataTypeEnumItems[] = {
    {0, "TYPE_RACK_AND_PINION"},
    {1, "TYPE_SCREW"},
};

static const hkInternalClassEnum hkpRackAndPinionConstraintDataEnums[] = {
    {"Type", hkpRackAndPinionConstraintDataTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkpRackAndPinionConstraintDataTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkpRackAndPinionConstraintDataEnums[0]);

static const hkInternalClassMember hkpRackAndPinionConstraintDataClass_Members[] = {
    {"atoms", &hkpRackAndPinionConstraintDataAtomsClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hkpRackAndPinionConstraintData, m_atoms), 0},
};

const hkClass hkpRackAndPinionConstraintDataClass(
    "hkpRackAndPinionConstraintData",
    &hkpConstraintDataClass,
    sizeof(hkpRackAndPinionConstraintData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkpRackAndPinionConstraintDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkpRackAndPinionConstraintDataClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkpRackAndPinionConstraintData::staticClass() {
    return hkpRackAndPinionConstraintDataClass;
}

static void finishLoadedObjecthkpRackAndPinionConstraintData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkpRackAndPinionConstraintData(f);
}

static void cleanupLoadedObjecthkpRackAndPinionConstraintData(void *p) {
    static_cast<hkpRackAndPinionConstraintData *>(p)->~hkpRackAndPinionConstraintData();
}

static const void *getVtablehkpRackAndPinionConstraintData() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkpRackAndPinionConstraintData)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkpRackAndPinionConstraintData(f);
    return u.pointer;
}

const hkTypeInfo hkpRackAndPinionConstraintDataTypeInfo(
    "hkpRackAndPinionConstraintData",
    "!hkpRackAndPinionConstraintData",
    finishLoadedObjecthkpRackAndPinionConstraintData,
    cleanupLoadedObjecthkpRackAndPinionConstraintData,
    getVtablehkpRackAndPinionConstraintData(),
    sizeof(hkpRackAndPinionConstraintData));
