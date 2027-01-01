#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"

extern const hkClass hknpMaterialClass;
extern const hkClass hknpRefMaterialClass;
extern const hkClass hknpMaterialDescriptorClass;
extern const hkClassEnum *hknpMaterialTriggerTypeEnum;
extern const hkClass hkUFloat8Class;
extern const hkClassEnum *hknpMaterialCombinePolicyEnum;
extern const hkClassEnum *hknpMaterialMassChangerCategoryEnum;
extern const hkClass hknpSurfaceVelocityClass;
extern const hkTypeInfo hknpMaterialTypeInfo;
extern const hkTypeInfo hknpMaterialDescriptorTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hknpRefMaterialTypeInfo;

static const hkInternalClassEnumItem hknpMaterialTriggerTypeEnumItems[] = {
    {0, "TRIGGER_TYPE_NONE"},
    {1, "TRIGGER_TYPE_BROAD_PHASE"},
    {2, "TRIGGER_TYPE_NARROW_PHASE"},
    {3, "TRIGGER_TYPE_CONTACT_SOLVER"},
};

static const hkInternalClassEnumItem hknpMaterialCombinePolicyEnumItems[] = {
    {0, "COMBINE_AVG"},
    {1, "COMBINE_MIN"},
    {2, "COMBINE_MAX"},
};

static const hkInternalClassEnumItem hknpMaterialMassChangerCategoryEnumItems[] = {
    {0, "MASS_CHANGER_IGNORE"},
    {1, "MASS_CHANGER_DEBRIS"},
    {2, "MASS_CHANGER_HEAVY"},
};

static const hkInternalClassEnum hknpMaterialEnums[] = {
    {"TriggerType", hknpMaterialTriggerTypeEnumItems, 4, 0, 0},
    {"CombinePolicy", hknpMaterialCombinePolicyEnumItems, 3, 0, 0},
    {"MassChangerCategory", hknpMaterialMassChangerCategoryEnumItems, 3, 0, 0},
};

const hkClassEnum *hknpMaterialTriggerTypeEnum = reinterpret_cast<const hkClassEnum *>(&hknpMaterialEnums[0]);
const hkClassEnum *hknpMaterialCombinePolicyEnum = reinterpret_cast<const hkClassEnum *>(&hknpMaterialEnums[1]);
const hkClassEnum *hknpMaterialMassChangerCategoryEnum = reinterpret_cast<const hkClassEnum *>(&hknpMaterialEnums[2]);

const hkInternalClassMember hknpMaterial::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(hknpMaterial, m_name), 0},
    {"isExclusive", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_isExclusive), 0},
    {"flags", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_flags), 0},
    {"triggerType", 0, hknpMaterialTriggerTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpMaterial, m_triggerType), 0},
    {"triggerManifoldTolerance", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_triggerManifoldTolerance), 0},
    {"dynamicFriction", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_dynamicFriction), 0},
    {"staticFriction", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_staticFriction), 0},
    {"restitution", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_restitution), 0},
    {"frictionCombinePolicy", 0, hknpMaterialCombinePolicyEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpMaterial, m_frictionCombinePolicy), 0},
    {"restitutionCombinePolicy", 0, hknpMaterialCombinePolicyEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpMaterial, m_restitutionCombinePolicy), 0},
    {"weldingTolerance", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_weldingTolerance), 0},
    {"maxContactImpulse", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_maxContactImpulse), 0},
    {"fractionOfClippedImpulseToApply", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_fractionOfClippedImpulseToApply), 0},
    {"massChangerCategory", 0, hknpMaterialMassChangerCategoryEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_UINT8, 0, 0, HK_OFFSET_OF(hknpMaterial, m_massChangerCategory), 0},
    {"massChangerHeavyObjectFactor", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_massChangerHeavyObjectFactor), 0},
    {"softContactForceFactor", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_softContactForceFactor), 0},
    {"softContactDampFactor", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_softContactDampFactor), 0},
    {"softContactSeperationVelocity", &hkUFloat8Class, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_softContactSeperationVelocity), 0},
    {"surfaceVelocity", &hknpSurfaceVelocityClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpMaterial, m_surfaceVelocity), 0},
    {"disablingCollisionsBetweenCvxCvxDynamicObjectsDistance", 0, 0, hkClassMember::TYPE_HALF, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance), 0},
    {"userData", 0, 0, hkClassMember::TYPE_UINT64, hkClassMember::TYPE_VOID, 0, hkClassMember::ALIGN_8, HK_OFFSET_OF(hknpMaterial, m_userData), 0},
    {"isShared", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterial, m_isShared), 0},
};

const hkClass hknpMaterialClass(
    "hknpMaterial",
    0,
    sizeof(hknpMaterial),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hknpMaterialEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hknpMaterial::Members),
    22,
    0,
    0,
    0,
    1);

const hkClass &hknpMaterial::staticClass() {
    return hknpMaterialClass;
}

static void finishLoadedObjecthknpMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMaterial(f);
}

static void cleanupLoadedObjecthknpMaterial(void *p) {
    static_cast<hknpMaterial *>(p)->~hknpMaterial();
}

const hkTypeInfo hknpMaterialTypeInfo(
    "hknpMaterial",
    "!hknpMaterial",
    finishLoadedObjecthknpMaterial,
    cleanupLoadedObjecthknpMaterial,
    0,
    sizeof(hknpMaterial));

static const hkInternalClassMember hknpMaterialDescriptorClass_Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterialDescriptor, m_name), 0},
    {"material", &hknpRefMaterialClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hknpMaterialDescriptor, m_material), 0},
    {"materialId", 0, 0, hkClassMember::TYPE_UINT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpMaterialDescriptor, m_materialId), 0},
};

const hkClass hknpMaterialDescriptorClass(
    "hknpMaterialDescriptor",
    0,
    sizeof(hknpMaterialDescriptor),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpMaterialDescriptorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hknpMaterialDescriptor::staticClass() {
    return hknpMaterialDescriptorClass;
}

static void finishLoadedObjecthknpMaterialDescriptor(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpMaterialDescriptor(f);
}

static void cleanupLoadedObjecthknpMaterialDescriptor(void *p) {
    static_cast<hknpMaterialDescriptor *>(p)->~hknpMaterialDescriptor();
}

const hkTypeInfo hknpMaterialDescriptorTypeInfo(
    "hknpMaterialDescriptor",
    "!hknpMaterialDescriptor",
    finishLoadedObjecthknpMaterialDescriptor,
    cleanupLoadedObjecthknpMaterialDescriptor,
    0,
    sizeof(hknpMaterialDescriptor));

static const hkInternalClassMember hknpRefMaterialClass_Members[] = {
    {"material", &hknpMaterialClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hknpRefMaterial, m_material), 0},
};

const hkClass hknpRefMaterialClass(
    "hknpRefMaterial",
    &hkReferencedObjectClass,
    sizeof(hknpRefMaterial),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hknpRefMaterialClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hknpRefMaterial::staticClass() {
    return hknpRefMaterialClass;
}

static void finishLoadedObjecthknpRefMaterial(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hknpRefMaterial(f);
}

static void cleanupLoadedObjecthknpRefMaterial(void *p) {
    static_cast<hknpRefMaterial *>(p)->~hknpRefMaterial();
}

static const void *getVtablehknpRefMaterial() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hknpRefMaterial)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hknpRefMaterial(f);
    return u.pointer;
}

const hkTypeInfo hknpRefMaterialTypeInfo(
    "hknpRefMaterial",
    "!hknpRefMaterial",
    finishLoadedObjecthknpRefMaterial,
    cleanupLoadedObjecthknpRefMaterial,
    getVtablehknpRefMaterial(),
    sizeof(hknpRefMaterial));
