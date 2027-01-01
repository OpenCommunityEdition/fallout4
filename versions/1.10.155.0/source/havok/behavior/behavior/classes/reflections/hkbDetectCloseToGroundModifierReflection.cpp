#include "havok/behavior/behavior/modifier/detectclosetoground/hkbdetectclosetogroundmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbDetectCloseToGroundModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbDetectCloseToGroundModifierTypeInfo;

static const hkDescriptionAttribute hkbDetectCloseToGroundModifier_closeToGroundEvent_hkDescription = {"Event to send when the bone is below the m_closeToGroundHeight."};
static const hkInternalCustomAttributes::Attribute hkbDetectCloseToGroundModifier_closeToGroundEvent_AttributesList[] = {
    {"hk.Description", &hkbDetectCloseToGroundModifier_closeToGroundEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDetectCloseToGroundModifier_closeToGroundEvent_Attributes = {hkbDetectCloseToGroundModifier_closeToGroundEvent_AttributesList, 1};

static const hkRangeRealAttribute hkbDetectCloseToGroundModifier_closeToGroundHeight_hkRangeReal(0.0f, 100.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbDetectCloseToGroundModifier_closeToGroundHeight_hkDescription = {"If the specified bone is below this height it is considered to be close to the ground."};
static const hkInternalCustomAttributes::Attribute hkbDetectCloseToGroundModifier_closeToGroundHeight_AttributesList[] = {
    {"hk.RangeReal", &hkbDetectCloseToGroundModifier_closeToGroundHeight_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDetectCloseToGroundModifier_closeToGroundHeight_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDetectCloseToGroundModifier_closeToGroundHeight_Attributes = {hkbDetectCloseToGroundModifier_closeToGroundHeight_AttributesList, 2};

static const hkRangeRealAttribute hkbDetectCloseToGroundModifier_raycastDistanceDown_hkRangeReal(0.0f, 100.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbDetectCloseToGroundModifier_raycastDistanceDown_hkDescription = {"When ray casting from the bone towards the ground, the distance below the bone where the ray ends."};
static const hkInternalCustomAttributes::Attribute hkbDetectCloseToGroundModifier_raycastDistanceDown_AttributesList[] = {
    {"hk.RangeReal", &hkbDetectCloseToGroundModifier_raycastDistanceDown_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbDetectCloseToGroundModifier_raycastDistanceDown_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDetectCloseToGroundModifier_raycastDistanceDown_Attributes = {hkbDetectCloseToGroundModifier_raycastDistanceDown_AttributesList, 2};

static const hkDescriptionAttribute hkbDetectCloseToGroundModifier_collisionFilterInfo_hkDescription = {"The collision filter info to use when raycasting the ground.  Normally, you should set this to a layer that collides with your ground terrain."};
static const hkInternalCustomAttributes::Attribute hkbDetectCloseToGroundModifier_collisionFilterInfo_AttributesList[] = {
    {"hk.Description", &hkbDetectCloseToGroundModifier_collisionFilterInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDetectCloseToGroundModifier_collisionFilterInfo_Attributes = {hkbDetectCloseToGroundModifier_collisionFilterInfo_AttributesList, 1};

static const hkbRoleAttribute hkbDetectCloseToGroundModifier_boneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbDetectCloseToGroundModifier_boneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Raycast Bone Index", "Ragdoll Raycast Bone", "", false, false, false};
static const hkDescriptionAttribute hkbDetectCloseToGroundModifier_boneIndex_hkDescription = {"The bone used to cast ray for determining the ground height."};
static const hkInternalCustomAttributes::Attribute hkbDetectCloseToGroundModifier_boneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDetectCloseToGroundModifier_boneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbDetectCloseToGroundModifier_boneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbDetectCloseToGroundModifier_boneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDetectCloseToGroundModifier_boneIndex_Attributes = {hkbDetectCloseToGroundModifier_boneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbDetectCloseToGroundModifier_animBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbDetectCloseToGroundModifier_animBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Raycast Bone Index", "Animation Raycast Bone", "", false, false, false};
static const hkDescriptionAttribute hkbDetectCloseToGroundModifier_animBoneIndex_hkDescription = {"The bone used to cast ray for determining the ground height."};
static const hkInternalCustomAttributes::Attribute hkbDetectCloseToGroundModifier_animBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbDetectCloseToGroundModifier_animBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbDetectCloseToGroundModifier_animBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbDetectCloseToGroundModifier_animBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbDetectCloseToGroundModifier_animBoneIndex_Attributes = {hkbDetectCloseToGroundModifier_animBoneIndex_AttributesList, 3};

const hkInternalClassMember hkbDetectCloseToGroundModifier::Members[] = {
    {"closeToGroundEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_closeToGroundEvent), &hkbDetectCloseToGroundModifier_closeToGroundEvent_Attributes},
    {"closeToGroundHeight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_closeToGroundHeight), &hkbDetectCloseToGroundModifier_closeToGroundHeight_Attributes},
    {"raycastDistanceDown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_raycastDistanceDown), &hkbDetectCloseToGroundModifier_raycastDistanceDown_Attributes},
    {"collisionFilterInfo", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_collisionFilterInfo), &hkbDetectCloseToGroundModifier_collisionFilterInfo_Attributes},
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_boneIndex), &hkbDetectCloseToGroundModifier_boneIndex_Attributes},
    {"animBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_animBoneIndex), &hkbDetectCloseToGroundModifier_animBoneIndex_Attributes},
    {"isCloseToGround", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbDetectCloseToGroundModifier, m_isCloseToGround), 0},
};

namespace {
struct hkbDetectCloseToGroundModifier_DefaultStruct {
    int s_defaultOffsets[7];
    float m_closeToGroundHeight;
    float m_raycastDistanceDown;
    unsigned int m_collisionFilterInfo;
    short m_boneIndex;
    short m_animBoneIndex;
};
const hkbDetectCloseToGroundModifier_DefaultStruct hkbDetectCloseToGroundModifier_Default = {
    {
        -1, HK_OFFSET_OF(hkbDetectCloseToGroundModifier_DefaultStruct, m_closeToGroundHeight),
        HK_OFFSET_OF(hkbDetectCloseToGroundModifier_DefaultStruct, m_raycastDistanceDown),
        HK_OFFSET_OF(hkbDetectCloseToGroundModifier_DefaultStruct, m_collisionFilterInfo),
        HK_OFFSET_OF(hkbDetectCloseToGroundModifier_DefaultStruct, m_boneIndex),
        HK_OFFSET_OF(hkbDetectCloseToGroundModifier_DefaultStruct, m_animBoneIndex), -1
    },
    0.5f,
    0.8f,
    3,
    -1,
    -1,
};
}  // namespace

const hkClass hkbDetectCloseToGroundModifierClass(
    "hkbDetectCloseToGroundModifier",
    &hkbModifierClass,
    sizeof(hkbDetectCloseToGroundModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbDetectCloseToGroundModifier::Members),
    7,
    &hkbDetectCloseToGroundModifier_Default,
    0,
    0,
    2);

const hkClass &hkbDetectCloseToGroundModifier::staticClass() {
    return hkbDetectCloseToGroundModifierClass;
}

static void finishLoadedObjecthkbDetectCloseToGroundModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbDetectCloseToGroundModifier(f);
}

static void cleanupLoadedObjecthkbDetectCloseToGroundModifier(void *p) {
    static_cast<hkbDetectCloseToGroundModifier *>(p)->~hkbDetectCloseToGroundModifier();
}

static const void *getVtablehkbDetectCloseToGroundModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbDetectCloseToGroundModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbDetectCloseToGroundModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbDetectCloseToGroundModifierTypeInfo(
    "hkbDetectCloseToGroundModifier",
    "!hkbDetectCloseToGroundModifier",
    finishLoadedObjecthkbDetectCloseToGroundModifier,
    cleanupLoadedObjecthkbDetectCloseToGroundModifier,
    getVtablehkbDetectCloseToGroundModifier(),
    sizeof(hkbDetectCloseToGroundModifier));
