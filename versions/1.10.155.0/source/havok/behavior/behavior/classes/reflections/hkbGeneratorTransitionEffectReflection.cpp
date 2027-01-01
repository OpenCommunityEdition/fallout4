#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/behavior/transitioneffect/generator/hkbgeneratortransitioneffect.h"

extern const hkClass hkbGeneratorTransitionEffectClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbTransitionEffectClass;
extern const hkTypeInfo hkbGeneratorTransitionEffectTypeInfo;

static const hkInternalClassEnumItem hkbGeneratorTransitionEffectToGeneratorStateEnumItems[] = {
    {0, "STATE_INACTIVE"},
    {1, "STATE_READY_FOR_SET_LOCAL_TIME"},
    {2, "STATE_READY_FOR_APPLY_SELF_TRANSITION_MODE"},
    {3, "STATE_ACTIVE"},
};

static const hkInternalClassEnumItem hkbGeneratorTransitionEffectStageEnumItems[] = {
    {0, "STAGE_BLENDING_IN"},
    {1, "STAGE_PLAYING_TRANSITION_GENERATOR"},
    {2, "STAGE_BLENDING_OUT"},
};

static const hkInternalClassEnumItem hkbGeneratorTransitionEffectChildStateEnumItems[] = {
    {0, "CHILD_FROM_GENERATOR"},
    {1, "CHILD_TRANSITION_GENERATOR"},
    {2, "CHILD_TO_GENERATOR"},
    {3, "CHILD_NONE"},
};

static const hkInternalClassEnum hkbGeneratorTransitionEffectEnums[] = {
    {"ToGeneratorState", hkbGeneratorTransitionEffectToGeneratorStateEnumItems, 4, 0, 0},
    {"Stage", hkbGeneratorTransitionEffectStageEnumItems, 3, 0, 0},
    {"ChildState", hkbGeneratorTransitionEffectChildStateEnumItems, 4, 0, 0},
};

const hkClassEnum *hkbGeneratorTransitionEffectToGeneratorStateEnum = reinterpret_cast<const hkClassEnum *>(&hkbGeneratorTransitionEffectEnums[0]);
const hkClassEnum *hkbGeneratorTransitionEffectStageEnum = reinterpret_cast<const hkClassEnum *>(&hkbGeneratorTransitionEffectEnums[1]);
const hkClassEnum *hkbGeneratorTransitionEffectChildStateEnum = reinterpret_cast<const hkClassEnum *>(&hkbGeneratorTransitionEffectEnums[2]);

static const hkDescriptionAttribute hkbGeneratorTransitionEffect_transitionGenerator_hkDescription = {"The generator to use while transitioning."};
static const hkInternalCustomAttributes::Attribute hkbGeneratorTransitionEffect_transitionGenerator_AttributesList[] = {
    {"hk.Description", &hkbGeneratorTransitionEffect_transitionGenerator_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGeneratorTransitionEffect_transitionGenerator_Attributes = {hkbGeneratorTransitionEffect_transitionGenerator_AttributesList, 1};

static const hkbRoleAttribute hkbGeneratorTransitionEffect_blendInDuration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbGeneratorTransitionEffect_blendInDuration_hkDescription = {"The duration for which the from-generator blends with m_transitionGenerator."};
static const hkInternalCustomAttributes::Attribute hkbGeneratorTransitionEffect_blendInDuration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGeneratorTransitionEffect_blendInDuration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbGeneratorTransitionEffect_blendInDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGeneratorTransitionEffect_blendInDuration_Attributes = {hkbGeneratorTransitionEffect_blendInDuration_AttributesList, 2};

static const hkbRoleAttribute hkbGeneratorTransitionEffect_blendOutDuration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute hkbGeneratorTransitionEffect_blendOutDuration_hkDescription = {"The duration for which the m_transitionGenerator blends with the to-generator."};
static const hkInternalCustomAttributes::Attribute hkbGeneratorTransitionEffect_blendOutDuration_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGeneratorTransitionEffect_blendOutDuration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbGeneratorTransitionEffect_blendOutDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGeneratorTransitionEffect_blendOutDuration_Attributes = {hkbGeneratorTransitionEffect_blendOutDuration_AttributesList, 2};

static const hkDescriptionAttribute hkbGeneratorTransitionEffect_syncToGeneratorStartTime_hkDescription = {"When this is true the to-generator,if cyclic, is started m_blendOutDuration seconds before its end so that it reaches time zero when the transition ends."};
static const hkInternalCustomAttributes::Attribute hkbGeneratorTransitionEffect_syncToGeneratorStartTime_AttributesList[] = {
    {"hk.Description", &hkbGeneratorTransitionEffect_syncToGeneratorStartTime_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGeneratorTransitionEffect_syncToGeneratorStartTime_Attributes = {hkbGeneratorTransitionEffect_syncToGeneratorStartTime_AttributesList, 1};

const hkInternalClassMember hkbGeneratorTransitionEffect::Members[] = {
    {"transitionGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_transitionGenerator), &hkbGeneratorTransitionEffect_transitionGenerator_Attributes},
    {"blendInDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_blendInDuration), &hkbGeneratorTransitionEffect_blendInDuration_Attributes},
    {"blendOutDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_blendOutDuration), &hkbGeneratorTransitionEffect_blendOutDuration_Attributes},
    {"syncToGeneratorStartTime", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_syncToGeneratorStartTime), &hkbGeneratorTransitionEffect_syncToGeneratorStartTime_Attributes},
    {"childState", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_childState), 0},
    {"timeInTransition", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_timeInTransition), 0},
    {"duration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_duration), 0},
    {"effectiveBlendInDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_effectiveBlendInDuration), 0},
    {"effectiveBlendOutDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_effectiveBlendOutDuration), 0},
    {"toGeneratorState", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_toGeneratorState), 0},
    {"echoTransitionGenerator", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_echoTransitionGenerator), 0},
    {"toGeneratorSelfTransitionMode", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_toGeneratorSelfTransitionMode), 0},
    {"justActivated", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_justActivated), 0},
    {"updateActiveNodes", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_updateActiveNodes), 0},
    {"stage", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbGeneratorTransitionEffect, m_stage), 0},
};

namespace {
struct hkbGeneratorTransitionEffect_DefaultStruct {
    int s_defaultOffsets[15];
    signed char m_syncToGeneratorStartTime;
};
const hkbGeneratorTransitionEffect_DefaultStruct hkbGeneratorTransitionEffect_Default = {
    {
        -1, -2, -2, HK_OFFSET_OF(hkbGeneratorTransitionEffect_DefaultStruct, m_syncToGeneratorStartTime), -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1
    },
    1,
};
}  // namespace

const hkClass hkbGeneratorTransitionEffectClass(
    "hkbGeneratorTransitionEffect",
    &hkbTransitionEffectClass,
    sizeof(hkbGeneratorTransitionEffect),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbGeneratorTransitionEffectEnums),
    3,
    reinterpret_cast<const hkClassMember *>(hkbGeneratorTransitionEffect::Members),
    15,
    &hkbGeneratorTransitionEffect_Default,
    0,
    0,
    3);

const hkClass &hkbGeneratorTransitionEffect::staticClass() {
    return hkbGeneratorTransitionEffectClass;
}

static void finishLoadedObjecthkbGeneratorTransitionEffect(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGeneratorTransitionEffect(f);
}

static void cleanupLoadedObjecthkbGeneratorTransitionEffect(void *p) {
    static_cast<hkbGeneratorTransitionEffect *>(p)->~hkbGeneratorTransitionEffect();
}

static const void *getVtablehkbGeneratorTransitionEffect() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGeneratorTransitionEffect)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGeneratorTransitionEffect(f);
    return u.pointer;
}

const hkTypeInfo hkbGeneratorTransitionEffectTypeInfo(
    "hkbGeneratorTransitionEffect",
    "!hkbGeneratorTransitionEffect",
    finishLoadedObjecthkbGeneratorTransitionEffect,
    cleanupLoadedObjecthkbGeneratorTransitionEffect,
    getVtablehkbGeneratorTransitionEffect(),
    sizeof(hkbGeneratorTransitionEffect));
