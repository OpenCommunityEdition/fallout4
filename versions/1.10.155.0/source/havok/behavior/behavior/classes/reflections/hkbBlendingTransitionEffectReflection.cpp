#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/transitioneffect/blending/hkbblendingtransitioneffect.h"

extern const hkClass hkbBlendingTransitionEffectClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbBlendingTransitionEffectFlagBitsEnum;
extern const hkClassEnum *hkbBlendingTransitionEffectEndModeEnum;
extern const hkClassEnum *hkbBlendCurveUtilsBlendCurveEnum;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkbTransitionEffectClass;
extern const hkTypeInfo hkbBlendingTransitionEffectTypeInfo;

static const hkInternalClassEnumItem hkbBlendingTransitionEffectFlagBitsEnumItems[] = {
    {0, "FLAG_NONE"},
    {1, "FLAG_IGNORE_FROM_WORLD_FROM_MODEL"},
    {2, "FLAG_SYNC"},
    {4, "FLAG_IGNORE_TO_WORLD_FROM_MODEL"},
    {8, "FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION"},
};

static const hkInternalClassEnumItem hkbBlendingTransitionEffectEndModeEnumItems[] = {
    {0, "END_MODE_NONE"},
    {1, "END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR"},
    {2, "END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR"},
};

static const hkInternalClassEnum hkbBlendingTransitionEffectEnums[] = {
    {"FlagBits", hkbBlendingTransitionEffectFlagBitsEnumItems, 5, 0, 0},
    {"EndMode", hkbBlendingTransitionEffectEndModeEnumItems, 3, 0, 0},
};

const hkClassEnum *hkbBlendingTransitionEffectFlagBitsEnum = reinterpret_cast<const hkClassEnum *>(&hkbBlendingTransitionEffectEnums[0]);
const hkClassEnum *hkbBlendingTransitionEffectEndModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbBlendingTransitionEffectEnums[1]);

static const hkbRoleAttribute hkbBlendingTransitionEffect_duration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute hkbBlendingTransitionEffect_duration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute hkbBlendingTransitionEffect_duration_hkDescription = {"The duration of the transition."};
static const hkInternalCustomAttributes::Attribute hkbBlendingTransitionEffect_duration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlendingTransitionEffect_duration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &hkbBlendingTransitionEffect_duration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbBlendingTransitionEffect_duration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBlendingTransitionEffect_duration_Attributes = {hkbBlendingTransitionEffect_duration_AttributesList, 3};

static const hkRangeRealAttribute hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_hkDescription = {"The start time of the to-generator when the transition begins, expressed as a fraction of its duration."};
static const hkInternalCustomAttributes::Attribute hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_AttributesList[] = {
    {"hk.RangeReal", &hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_Attributes = {hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_AttributesList, 2};

static const hkDescriptionAttribute hkbBlendingTransitionEffect_flags_hkDescription = {"Flags for specialized behavior."};
static const hkInternalCustomAttributes::Attribute hkbBlendingTransitionEffect_flags_AttributesList[] = {
    {"hk.Description", &hkbBlendingTransitionEffect_flags_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBlendingTransitionEffect_flags_Attributes = {hkbBlendingTransitionEffect_flags_AttributesList, 1};

static const hkDescriptionAttribute hkbBlendingTransitionEffect_endMode_hkDescription = {"The treatment of the end of the from-generator."};
static const hkInternalCustomAttributes::Attribute hkbBlendingTransitionEffect_endMode_AttributesList[] = {
    {"hk.Description", &hkbBlendingTransitionEffect_endMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBlendingTransitionEffect_endMode_Attributes = {hkbBlendingTransitionEffect_endMode_AttributesList, 1};

static const hkDescriptionAttribute hkbBlendingTransitionEffect_blendCurve_hkDescription = {"Which blend curve to use."};
static const hkInternalCustomAttributes::Attribute hkbBlendingTransitionEffect_blendCurve_AttributesList[] = {
    {"hk.Description", &hkbBlendingTransitionEffect_blendCurve_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBlendingTransitionEffect_blendCurve_Attributes = {hkbBlendingTransitionEffect_blendCurve_AttributesList, 1};

static const hkbRoleAttribute hkbBlendingTransitionEffect_alignmentBone_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbBlendingTransitionEffect_alignmentBone_hkUi = {true, true, hkUiAttribute::NONE, "Alignment Bone Index", "Alignment Bone", "", false, false, false};
static const hkDescriptionAttribute hkbBlendingTransitionEffect_alignmentBone_hkDescription = {"The bone to align during the blend."};
static const hkInternalCustomAttributes::Attribute hkbBlendingTransitionEffect_alignmentBone_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbBlendingTransitionEffect_alignmentBone_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbBlendingTransitionEffect_alignmentBone_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbBlendingTransitionEffect_alignmentBone_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbBlendingTransitionEffect_alignmentBone_Attributes = {hkbBlendingTransitionEffect_alignmentBone_AttributesList, 3};

const hkInternalClassMember hkbBlendingTransitionEffect::Members[] = {
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_duration), &hkbBlendingTransitionEffect_duration_Attributes},
    {"toGeneratorStartTimeFraction", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_toGeneratorStartTimeFraction), &hkbBlendingTransitionEffect_toGeneratorStartTimeFraction_Attributes},
    {"flags", 0, hkbBlendingTransitionEffectFlagBitsEnum, hkClassMember::TYPE_FLAGS, hkClassMember::TYPE_UINT16, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_flags), &hkbBlendingTransitionEffect_flags_Attributes},
    {"endMode", 0, hkbBlendingTransitionEffectEndModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_endMode), &hkbBlendingTransitionEffect_endMode_Attributes},
    {"blendCurve", 0, hkbBlendCurveUtilsBlendCurveEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_blendCurve), &hkbBlendingTransitionEffect_blendCurve_Attributes},
    {"alignmentBone", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_alignmentBone), &hkbBlendingTransitionEffect_alignmentBone_Attributes},
    {"fromPos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_fromPos), 0},
    {"fromRot", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_fromRot), 0},
    {"toPos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_toPos), 0},
    {"toRot", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_toRot), 0},
    {"lastPos", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_lastPos), 0},
    {"lastRot", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_lastRot), 0},
    {"characterPoseAtBeginningOfTransition", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_characterPoseAtBeginningOfTransition), 0},
    {"timeRemaining", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_timeRemaining), 0},
    {"timeInTransition", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_timeInTransition), 0},
    {"toGeneratorSelfTranstitionMode", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_toGeneratorSelfTranstitionMode), 0},
    {"initializeCharacterPose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_initializeCharacterPose), 0},
    {"alignThisFrame", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_alignThisFrame), 0},
    {"alignmentFinished", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbBlendingTransitionEffect, m_alignmentFinished), 0},
};

namespace {
struct hkbBlendingTransitionEffect_DefaultStruct {
    int s_defaultOffsets[19];
    unsigned short m_flags;
    signed char m_endMode;
    signed char m_blendCurve;
    short m_alignmentBone;
};
const hkbBlendingTransitionEffect_DefaultStruct hkbBlendingTransitionEffect_Default = {
    {
        -2, -2, HK_OFFSET_OF(hkbBlendingTransitionEffect_DefaultStruct, m_flags),
        HK_OFFSET_OF(hkbBlendingTransitionEffect_DefaultStruct, m_endMode), HK_OFFSET_OF(hkbBlendingTransitionEffect_DefaultStruct,
        m_blendCurve), HK_OFFSET_OF(hkbBlendingTransitionEffect_DefaultStruct, m_alignmentBone), -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1
    },
    0,
    0,
    0,
    -1,
};
}  // namespace

const hkClass hkbBlendingTransitionEffectClass(
    "hkbBlendingTransitionEffect",
    &hkbTransitionEffectClass,
    sizeof(hkbBlendingTransitionEffect),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbBlendingTransitionEffectEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbBlendingTransitionEffect::Members),
    19,
    &hkbBlendingTransitionEffect_Default,
    0,
    0,
    2);

const hkClass &hkbBlendingTransitionEffect::staticClass() {
    return hkbBlendingTransitionEffectClass;
}

static void finishLoadedObjecthkbBlendingTransitionEffect(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbBlendingTransitionEffect(f);
}

static void cleanupLoadedObjecthkbBlendingTransitionEffect(void *p) {
    static_cast<hkbBlendingTransitionEffect *>(p)->~hkbBlendingTransitionEffect();
}

static const void *getVtablehkbBlendingTransitionEffect() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbBlendingTransitionEffect)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbBlendingTransitionEffect(f);
    return u.pointer;
}

const hkTypeInfo hkbBlendingTransitionEffectTypeInfo(
    "hkbBlendingTransitionEffect",
    "!hkbBlendingTransitionEffect",
    finishLoadedObjecthkbBlendingTransitionEffect,
    cleanupLoadedObjecthkbBlendingTransitionEffect,
    getVtablehkbBlendingTransitionEffect(),
    sizeof(hkbBlendingTransitionEffect));
