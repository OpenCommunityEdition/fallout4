#include "havok/behavior/behavior/modifier/getup/hkbgetupmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbGetUpModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbGetUpModifierTypeInfo;

static const hkDescriptionAttribute hkbGetUpModifier_groundNormal_hkDescription = {"The character's up-vector is aligned with this vector until m_alignWithGroundTime elapses or m_alignWithWorldEventId is received, after which it is aligned with the world up-vector."};
static const hkInternalCustomAttributes::Attribute hkbGetUpModifier_groundNormal_AttributesList[] = {
    {"hk.Description", &hkbGetUpModifier_groundNormal_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetUpModifier_groundNormal_Attributes = {hkbGetUpModifier_groundNormal_AttributesList, 1};

static const hkbRoleAttribute hkbGetUpModifier_duration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbGetUpModifier_duration_hkRangeReal(0.0f, 100.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbGetUpModifier_duration_hkDescription = {"The time during which to get up."};
static const hkInternalCustomAttributes::Attribute hkbGetUpModifier_duration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetUpModifier_duration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbGetUpModifier_duration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbGetUpModifier_duration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetUpModifier_duration_Attributes = {hkbGetUpModifier_duration_AttributesList, 3};

static const hkbRoleAttribute hkbGetUpModifier_alignWithGroundDuration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbGetUpModifier_alignWithGroundDuration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbGetUpModifier_alignWithGroundDuration_hkDescription = {"Duration for which the character's up-vector is aligned with m_groundNormal, after which it is aligned with the world up-vector."};
static const hkInternalCustomAttributes::Attribute hkbGetUpModifier_alignWithGroundDuration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetUpModifier_alignWithGroundDuration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbGetUpModifier_alignWithGroundDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbGetUpModifier_alignWithGroundDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetUpModifier_alignWithGroundDuration_Attributes = {hkbGetUpModifier_alignWithGroundDuration_AttributesList, 3};

static const hkbRoleAttribute hkbGetUpModifier_rootBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbGetUpModifier_rootBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbGetUpModifier_rootBoneIndex_hkDescription = {"The root bone used for pose matching.  Pose matching uses three bone from the ragdoll skeleton which are assumed to be representative of the pose.  The L-shaped skeleton between these three bones is matched to determine similar poses."};
static const hkInternalCustomAttributes::Attribute hkbGetUpModifier_rootBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetUpModifier_rootBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbGetUpModifier_rootBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbGetUpModifier_rootBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetUpModifier_rootBoneIndex_Attributes = {hkbGetUpModifier_rootBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbGetUpModifier_otherBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbGetUpModifier_otherBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Other Bone Index 1", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbGetUpModifier_otherBoneIndex_hkDescription = {"A second bone used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbGetUpModifier_otherBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetUpModifier_otherBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbGetUpModifier_otherBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbGetUpModifier_otherBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetUpModifier_otherBoneIndex_Attributes = {hkbGetUpModifier_otherBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbGetUpModifier_anotherBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbGetUpModifier_anotherBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Other Bone Index 2", "Pose Matching Bones", "", false, false, false};
static const hkDescriptionAttribute hkbGetUpModifier_anotherBoneIndex_hkDescription = {"A third bone used for pose matching."};
static const hkInternalCustomAttributes::Attribute hkbGetUpModifier_anotherBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetUpModifier_anotherBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbGetUpModifier_anotherBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbGetUpModifier_anotherBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetUpModifier_anotherBoneIndex_Attributes = {hkbGetUpModifier_anotherBoneIndex_AttributesList, 3};

const hkInternalClassMember hkbGetUpModifier::Members[] = {
    {"groundNormal", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifier, m_groundNormal), &hkbGetUpModifier_groundNormal_Attributes},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifier, m_duration), &hkbGetUpModifier_duration_Attributes},
    {"alignWithGroundDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifier, m_alignWithGroundDuration), &hkbGetUpModifier_alignWithGroundDuration_Attributes},
    {"rootBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifier, m_rootBoneIndex), &hkbGetUpModifier_rootBoneIndex_Attributes},
    {"otherBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifier, m_otherBoneIndex), &hkbGetUpModifier_otherBoneIndex_Attributes},
    {"anotherBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetUpModifier, m_anotherBoneIndex), &hkbGetUpModifier_anotherBoneIndex_Attributes},
    {"timeSinceBegin", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGetUpModifier, m_timeSinceBegin), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGetUpModifier, m_timeStep), 0},
    {"initNextModify", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGetUpModifier, m_initNextModify), 0},
};

namespace {
struct hkbGetUpModifier_DefaultStruct {
    int s_defaultOffsets[9];
    float m_groundNormal[4];
    float m_duration;
    short m_rootBoneIndex;
    short m_otherBoneIndex;
    short m_anotherBoneIndex;
};
const hkbGetUpModifier_DefaultStruct hkbGetUpModifier_Default = {
    {
        HK_OFFSET_OF(hkbGetUpModifier_DefaultStruct, m_groundNormal), HK_OFFSET_OF(hkbGetUpModifier_DefaultStruct, m_duration), -2,
        HK_OFFSET_OF(hkbGetUpModifier_DefaultStruct, m_rootBoneIndex), HK_OFFSET_OF(hkbGetUpModifier_DefaultStruct,
        m_otherBoneIndex), HK_OFFSET_OF(hkbGetUpModifier_DefaultStruct, m_anotherBoneIndex), -1, -1, -1
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    1.0f,
    -1,
    -1,
    -1,
};
}  // namespace

const hkClass hkbGetUpModifierClass(
    "hkbGetUpModifier",
    &hkbModifierClass,
    sizeof(hkbGetUpModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGetUpModifier::Members),
    9,
    &hkbGetUpModifier_Default,
    0,
    0,
    2);

const hkClass &hkbGetUpModifier::staticClass() {
    return hkbGetUpModifierClass;
}

static void finishLoadedObjecthkbGetUpModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGetUpModifier(f);
}

static void cleanupLoadedObjecthkbGetUpModifier(void *p) {
    static_cast<hkbGetUpModifier *>(p)->~hkbGetUpModifier();
}

static const void *getVtablehkbGetUpModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGetUpModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGetUpModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbGetUpModifierTypeInfo(
    "hkbGetUpModifier",
    "!hkbGetUpModifier",
    finishLoadedObjecthkbGetUpModifier,
    cleanupLoadedObjecthkbGetUpModifier,
    getVtablehkbGetUpModifier(),
    sizeof(hkbGetUpModifier));
