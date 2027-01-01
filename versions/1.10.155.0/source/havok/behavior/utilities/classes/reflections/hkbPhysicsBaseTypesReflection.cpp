#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"

extern const hkClass hkbConstraintSetupClass;
extern const hkClass hkbRagdollControllerSetupClass;
extern const hkClass hkbShapeSetupClass;
extern const hkClass hkbRigidBodySetupClass;
extern const hkClass hkbCharacterControllerSetupClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkbCharacterControllerSetupTypeInfo;
extern const hkClassEnum *hkbConstraintSetupTypeEnum;
extern const hkTypeInfo hkbConstraintSetupTypeInfo;
extern const hkClassEnum *hkbRagdollControllerSetupTypeEnum;
extern const hkTypeInfo hkbRagdollControllerSetupTypeInfo;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbRigidBodySetupTypeEnum;
extern const hkTypeInfo hkbRigidBodySetupTypeInfo;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClassEnum *hkbShapeSetupTypeEnum;
extern const hkTypeInfo hkbShapeSetupTypeInfo;

static const hkInternalClassMember hkbCharacterControllerSetupClass_Members[] = {
    {"rigidBodySetup", &hkbRigidBodySetupClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCharacterControllerSetup, m_rigidBodySetup), 0},
    {"controllerCinfo", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbCharacterControllerSetup, m_controllerCinfo), 0},
};

const hkClass hkbCharacterControllerSetupClass(
    "hkbCharacterControllerSetup",
    0,
    sizeof(hkbCharacterControllerSetup),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCharacterControllerSetupClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkbCharacterControllerSetup::staticClass() {
    return hkbCharacterControllerSetupClass;
}

static void finishLoadedObjecthkbCharacterControllerSetup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCharacterControllerSetup(f);
}

static void cleanupLoadedObjecthkbCharacterControllerSetup(void *p) {
    static_cast<hkbCharacterControllerSetup *>(p)->~hkbCharacterControllerSetup();
}

const hkTypeInfo hkbCharacterControllerSetupTypeInfo(
    "hkbCharacterControllerSetup",
    "!hkbCharacterControllerSetup",
    finishLoadedObjecthkbCharacterControllerSetup,
    cleanupLoadedObjecthkbCharacterControllerSetup,
    0,
    sizeof(hkbCharacterControllerSetup));

static const hkInternalClassEnumItem hkbConstraintSetupTypeEnumItems[] = {
    {0, "BALL_AND_SOCKET"},
    {1, "RAGDOLL"},
};

static const hkInternalClassEnum hkbConstraintSetupEnums[] = {
    {"Type", hkbConstraintSetupTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbConstraintSetupTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbConstraintSetupEnums[0]);

static const hkInternalClassMember hkbConstraintSetupClass_Members[] = {
    {"type", 0, hkbConstraintSetupTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbConstraintSetup, m_type), 0},
};

const hkClass hkbConstraintSetupClass(
    "hkbConstraintSetup",
    0,
    sizeof(hkbConstraintSetup),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbConstraintSetupEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbConstraintSetupClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbConstraintSetup::staticClass() {
    return hkbConstraintSetupClass;
}

static void cleanupLoadedObjecthkbConstraintSetup(void *p) {
    static_cast<hkbConstraintSetup *>(p)->~hkbConstraintSetup();
}

const hkTypeInfo hkbConstraintSetupTypeInfo(
    "hkbConstraintSetup",
    "!hkbConstraintSetup",
    0,
    cleanupLoadedObjecthkbConstraintSetup,
    0,
    sizeof(hkbConstraintSetup));

static const hkInternalClassEnumItem hkbRagdollControllerSetupTypeEnumItems[] = {
    {1, "POWERED"},
    {2, "RIGID_BODY"},
};

static const hkInternalClassEnum hkbRagdollControllerSetupEnums[] = {
    {"Type", hkbRagdollControllerSetupTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbRagdollControllerSetupTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbRagdollControllerSetupEnums[0]);

static const hkInternalClassMember hkbRagdollControllerSetupClass_Members[] = {
    {"type", 0, hkbRagdollControllerSetupTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbRagdollControllerSetup, m_type), 0},
};

const hkClass hkbRagdollControllerSetupClass(
    "hkbRagdollControllerSetup",
    0,
    sizeof(hkbRagdollControllerSetup),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbRagdollControllerSetupEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbRagdollControllerSetupClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbRagdollControllerSetup::staticClass() {
    return hkbRagdollControllerSetupClass;
}

static void cleanupLoadedObjecthkbRagdollControllerSetup(void *p) {
    static_cast<hkbRagdollControllerSetup *>(p)->~hkbRagdollControllerSetup();
}

const hkTypeInfo hkbRagdollControllerSetupTypeInfo(
    "hkbRagdollControllerSetup",
    "!hkbRagdollControllerSetup",
    0,
    cleanupLoadedObjecthkbRagdollControllerSetup,
    0,
    sizeof(hkbRagdollControllerSetup));

static const hkInternalClassEnumItem hkbRigidBodySetupTypeEnumItems[] = {
    {-1, "INVALID"},
    {0, "KEYFRAMED"},
    {1, "DYNAMIC"},
    {2, "FIXED"},
};

static const hkInternalClassEnum hkbRigidBodySetupEnums[] = {
    {"Type", hkbRigidBodySetupTypeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkbRigidBodySetupTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbRigidBodySetupEnums[0]);

static const hkDescriptionAttribute hkbRigidBodySetup_collisionFilterInfo_hkDescription = {"The collision filter info associated with the character controller."};
static const hkInternalCustomAttributes::Attribute hkbRigidBodySetup_collisionFilterInfo_AttributesList[] = {
    {"hk.Description", &hkbRigidBodySetup_collisionFilterInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbRigidBodySetup_collisionFilterInfo_Attributes = {hkbRigidBodySetup_collisionFilterInfo_AttributesList, 1};

static const hkInternalClassMember hkbRigidBodySetupClass_Members[] = {
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRigidBodySetup, m_collisionFilterInfo), &hkbRigidBodySetup_collisionFilterInfo_Attributes},
    {"type", 0, hkbRigidBodySetupTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbRigidBodySetup, m_type), 0},
    {"shapeSetup", &hkbShapeSetupClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbRigidBodySetup, m_shapeSetup), 0},
};

namespace {
struct hkbRigidBodySetup_DefaultStruct {
    int s_defaultOffsets[3];
    unsigned int m_collisionFilterInfo;
};
const hkbRigidBodySetup_DefaultStruct hkbRigidBodySetup_Default = {
    {HK_OFFSET_OF(hkbRigidBodySetup_DefaultStruct, m_collisionFilterInfo), -1, -1},
    1,
};
}  // namespace

const hkClass hkbRigidBodySetupClass(
    "hkbRigidBodySetup",
    0,
    sizeof(hkbRigidBodySetup),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbRigidBodySetupEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbRigidBodySetupClass_Members),
    3,
    &hkbRigidBodySetup_Default,
    0,
    0,
    0);

const hkClass &hkbRigidBodySetup::staticClass() {
    return hkbRigidBodySetupClass;
}

static void finishLoadedObjecthkbRigidBodySetup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbRigidBodySetup(f);
}

static void cleanupLoadedObjecthkbRigidBodySetup(void *p) {
    static_cast<hkbRigidBodySetup *>(p)->~hkbRigidBodySetup();
}

const hkTypeInfo hkbRigidBodySetupTypeInfo(
    "hkbRigidBodySetup",
    "!hkbRigidBodySetup",
    finishLoadedObjecthkbRigidBodySetup,
    cleanupLoadedObjecthkbRigidBodySetup,
    0,
    sizeof(hkbRigidBodySetup));

static const hkInternalClassEnumItem hkbShapeSetupTypeEnumItems[] = {
    {0, "CAPSULE"},
    {1, "FILE"},
};

static const hkInternalClassEnum hkbShapeSetupEnums[] = {
    {"Type", hkbShapeSetupTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkbShapeSetupTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkbShapeSetupEnums[0]);

static const hkRangeRealAttribute hkbShapeSetup_capsuleHeight_hkRangeReal(0.1f, 10.0f, 0.1f, 10.0f);
static const hkDescriptionAttribute hkbShapeSetup_capsuleHeight_hkDescription = {"The height of the capsule shape associated with the character controller."};
static const hkInternalCustomAttributes::Attribute hkbShapeSetup_capsuleHeight_AttributesList[] = {
    {"hk.RangeReal", &hkbShapeSetup_capsuleHeight_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbShapeSetup_capsuleHeight_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbShapeSetup_capsuleHeight_Attributes = {hkbShapeSetup_capsuleHeight_AttributesList, 2};

static const hkRangeRealAttribute hkbShapeSetup_capsuleRadius_hkRangeReal(0.1f, 10.0f, 0.1f, 10.0f);
static const hkDescriptionAttribute hkbShapeSetup_capsuleRadius_hkDescription = {"The radius of the capsule shape associated with the character controller."};
static const hkInternalCustomAttributes::Attribute hkbShapeSetup_capsuleRadius_AttributesList[] = {
    {"hk.RangeReal", &hkbShapeSetup_capsuleRadius_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbShapeSetup_capsuleRadius_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbShapeSetup_capsuleRadius_Attributes = {hkbShapeSetup_capsuleRadius_AttributesList, 2};

static const hkInternalClassMember hkbShapeSetupClass_Members[] = {
    {"capsuleHeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbShapeSetup, m_capsuleHeight), &hkbShapeSetup_capsuleHeight_Attributes},
    {"capsuleRadius", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbShapeSetup, m_capsuleRadius), &hkbShapeSetup_capsuleRadius_Attributes},
    {"fileName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbShapeSetup, m_fileName), 0},
    {"type", 0, hkbShapeSetupTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbShapeSetup, m_type), 0},
};

namespace {
struct hkbShapeSetup_DefaultStruct {
    int s_defaultOffsets[4];
    float m_capsuleHeight;
    float m_capsuleRadius;
};
const hkbShapeSetup_DefaultStruct hkbShapeSetup_Default = {
    {HK_OFFSET_OF(hkbShapeSetup_DefaultStruct, m_capsuleHeight), HK_OFFSET_OF(hkbShapeSetup_DefaultStruct, m_capsuleRadius), -1, -1},
    1.7f,
    0.4f,
};
}  // namespace

const hkClass hkbShapeSetupClass(
    "hkbShapeSetup",
    0,
    sizeof(hkbShapeSetup),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbShapeSetupEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkbShapeSetupClass_Members),
    4,
    &hkbShapeSetup_Default,
    0,
    0,
    0);

const hkClass &hkbShapeSetup::staticClass() {
    return hkbShapeSetupClass;
}

static void finishLoadedObjecthkbShapeSetup(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbShapeSetup(f);
}

static void cleanupLoadedObjecthkbShapeSetup(void *p) {
    static_cast<hkbShapeSetup *>(p)->~hkbShapeSetup();
}

const hkTypeInfo hkbShapeSetupTypeInfo(
    "hkbShapeSetup",
    "!hkbShapeSetup",
    finishLoadedObjecthkbShapeSetup,
    cleanupLoadedObjecthkbShapeSetup,
    0,
    sizeof(hkbShapeSetup));
