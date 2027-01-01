#include "havok/behavior/behavior/modifier/footik/hkbfootikcontrolsmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbFootIkControlsModifierClass;
extern const hkClass hkbFootIkControlsModifierLegClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkTypeInfo hkbFootIkControlsModifierLegTypeInfo;
extern const hkClass hkbFootIkControlDataClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbFootIkControlsModifierTypeInfo;

static const hkbRoleAttribute hkbFootIkControlsModifierLeg_groundPosition_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifierLeg_groundPosition_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlsModifierLeg_groundPosition_hkbRoleAttribute, &hkbRoleAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifierLeg_groundPosition_Attributes = {hkbFootIkControlsModifierLeg_groundPosition_AttributesList, 1};

static const hkDescriptionAttribute hkbFootIkControlsModifierLeg_ungroundedEvent_hkDescription = {"This event is sent if any of the foot raycasts do not find a hit."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifierLeg_ungroundedEvent_AttributesList[] = {
    {"hk.Description", &hkbFootIkControlsModifierLeg_ungroundedEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifierLeg_ungroundedEvent_Attributes = {hkbFootIkControlsModifierLeg_ungroundedEvent_AttributesList, 1};

static const hkbRoleAttribute hkbFootIkControlsModifierLeg_verticalError_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkControlsModifierLeg_verticalError_hkDescription = {"The distance between the input foot height and the ground."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifierLeg_verticalError_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlsModifierLeg_verticalError_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkControlsModifierLeg_verticalError_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifierLeg_verticalError_Attributes = {hkbFootIkControlsModifierLeg_verticalError_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkControlsModifierLeg_hitSomething_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkControlsModifierLeg_hitSomething_hkDescription = {"Whether or not the ground was hit by the raycast."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifierLeg_hitSomething_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlsModifierLeg_hitSomething_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkControlsModifierLeg_hitSomething_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifierLeg_hitSomething_Attributes = {hkbFootIkControlsModifierLeg_hitSomething_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkControlsModifierLeg_isPlantedMS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkControlsModifierLeg_isPlantedMS_hkDescription = {"Whether or not the foot is planted in model space in the incoming animation. If the height of the ankle goes below m_footPlantedAnkleHeightMS the foot is considered planted."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifierLeg_isPlantedMS_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlsModifierLeg_isPlantedMS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkControlsModifierLeg_isPlantedMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifierLeg_isPlantedMS_Attributes = {hkbFootIkControlsModifierLeg_isPlantedMS_AttributesList, 2};

static const hkDescriptionAttribute hkbFootIkControlsModifierLeg_enabled_hkDescription = {"Whether this leg is enabled.  If enabled, foot IK will be applied to this leg, otherwise foot IK will have no effect for this leg."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifierLeg_enabled_AttributesList[] = {
    {"hk.Description", &hkbFootIkControlsModifierLeg_enabled_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifierLeg_enabled_Attributes = {hkbFootIkControlsModifierLeg_enabled_AttributesList, 1};

static const hkInternalClassMember hkbFootIkControlsModifier_LegClass_Members[] = {
    {"groundPosition", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier::Leg, m_groundPosition), &hkbFootIkControlsModifierLeg_groundPosition_Attributes},
    {"ungroundedEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier::Leg, m_ungroundedEvent), &hkbFootIkControlsModifierLeg_ungroundedEvent_Attributes},
    {"verticalError", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier::Leg, m_verticalError), &hkbFootIkControlsModifierLeg_verticalError_Attributes},
    {"hitSomething", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier::Leg, m_hitSomething), &hkbFootIkControlsModifierLeg_hitSomething_Attributes},
    {"isPlantedMS", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier::Leg, m_isPlantedMS), &hkbFootIkControlsModifierLeg_isPlantedMS_Attributes},
    {"enabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier::Leg, m_enabled), &hkbFootIkControlsModifierLeg_enabled_Attributes},
};

namespace {
struct hkbFootIkControlsModifierLeg_DefaultStruct {
    int s_defaultOffsets[6];
    signed char m_enabled;
};
const hkbFootIkControlsModifierLeg_DefaultStruct hkbFootIkControlsModifierLeg_Default = {
    {-1, -1, -2, -2, -2, HK_OFFSET_OF(hkbFootIkControlsModifierLeg_DefaultStruct, m_enabled)},
    1,
};
}  // namespace

const hkClass hkbFootIkControlsModifierLegClass(
    "hkbFootIkControlsModifierLeg",
    0,
    sizeof(hkbFootIkControlsModifier::Leg),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkControlsModifier_LegClass_Members),
    6,
    &hkbFootIkControlsModifierLeg_Default,
    0,
    0,
    1);

const hkClass &hkbFootIkControlsModifier::Leg::staticClass() {
    return hkbFootIkControlsModifierLegClass;
}

static void finishLoadedObjecthkbFootIkControlsModifierLeg(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkControlsModifier::Leg(f);
}

static void cleanupLoadedObjecthkbFootIkControlsModifierLeg(void *p) {
    static_cast<hkbFootIkControlsModifier::Leg *>(p)->~Leg();
}

const hkTypeInfo hkbFootIkControlsModifierLegTypeInfo(
    "hkbFootIkControlsModifierLeg",
    "!hkbFootIkControlsModifier::Leg",
    finishLoadedObjecthkbFootIkControlsModifierLeg,
    cleanupLoadedObjecthkbFootIkControlsModifierLeg,
    0,
    sizeof(hkbFootIkControlsModifier::Leg));

static const hkDescriptionAttribute hkbFootIkControlsModifier_legs_hkDescription = {"The output properties of each leg of the character."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifier_legs_AttributesList[] = {
    {"hk.Description", &hkbFootIkControlsModifier_legs_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifier_legs_Attributes = {hkbFootIkControlsModifier_legs_AttributesList, 1};

static const hkbRoleAttribute hkbFootIkControlsModifier_errorOutTranslation_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkControlsModifier_errorOutTranslation_hkDescription = {"This is the world space vector applied to the character world from model transform as a result of FootIK error."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifier_errorOutTranslation_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlsModifier_errorOutTranslation_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkControlsModifier_errorOutTranslation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifier_errorOutTranslation_Attributes = {hkbFootIkControlsModifier_errorOutTranslation_AttributesList, 2};

static const hkbRoleAttribute hkbFootIkControlsModifier_alignWithGroundRotation_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbFootIkControlsModifier_alignWithGroundRotation_hkDescription = {"The current orientation applied by the FootIK modifier to the world from model. You should bind this to a variable."};
static const hkInternalCustomAttributes::Attribute hkbFootIkControlsModifier_alignWithGroundRotation_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbFootIkControlsModifier_alignWithGroundRotation_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbFootIkControlsModifier_alignWithGroundRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbFootIkControlsModifier_alignWithGroundRotation_Attributes = {hkbFootIkControlsModifier_alignWithGroundRotation_AttributesList, 2};

static const hkInternalClassMember hkbFootIkControlsModifierClass_Members[] = {
    {"controlData", &hkbFootIkControlDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier, m_controlData), 0},
    {"legs", &hkbFootIkControlsModifierLegClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier, m_legs), &hkbFootIkControlsModifier_legs_Attributes},
    {"errorOutTranslation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier, m_errorOutTranslation), &hkbFootIkControlsModifier_errorOutTranslation_Attributes},
    {"alignWithGroundRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbFootIkControlsModifier, m_alignWithGroundRotation), &hkbFootIkControlsModifier_alignWithGroundRotation_Attributes},
};

namespace {
struct hkbFootIkControlsModifier_DefaultStruct {
    int s_defaultOffsets[4];
    float m_errorOutTranslation[4];
    float m_alignWithGroundRotation[4];
};
const hkbFootIkControlsModifier_DefaultStruct hkbFootIkControlsModifier_Default = {
    {
        -1, -1, HK_OFFSET_OF(hkbFootIkControlsModifier_DefaultStruct, m_errorOutTranslation),
        HK_OFFSET_OF(hkbFootIkControlsModifier_DefaultStruct, m_alignWithGroundRotation)
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
}  // namespace

const hkClass hkbFootIkControlsModifierClass(
    "hkbFootIkControlsModifier",
    &hkbModifierClass,
    sizeof(hkbFootIkControlsModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbFootIkControlsModifierClass_Members),
    4,
    &hkbFootIkControlsModifier_Default,
    0,
    0,
    1);

const hkClass &hkbFootIkControlsModifier::staticClass() {
    return hkbFootIkControlsModifierClass;
}

static void finishLoadedObjecthkbFootIkControlsModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbFootIkControlsModifier(f);
}

static void cleanupLoadedObjecthkbFootIkControlsModifier(void *p) {
    static_cast<hkbFootIkControlsModifier *>(p)->~hkbFootIkControlsModifier();
}

static const void *getVtablehkbFootIkControlsModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbFootIkControlsModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbFootIkControlsModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbFootIkControlsModifierTypeInfo(
    "hkbFootIkControlsModifier",
    "!hkbFootIkControlsModifier",
    finishLoadedObjecthkbFootIkControlsModifier,
    cleanupLoadedObjecthkbFootIkControlsModifier,
    getVtablehkbFootIkControlsModifier(),
    sizeof(hkbFootIkControlsModifier));
