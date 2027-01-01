#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"

extern const hkClass hkbTransitionEffectClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *hkbTransitionEffectSelfTransitionModeEnum;
extern const hkClassEnum *hkbTransitionEffectEventModeEnum;
extern const hkClass hkbGeneratorClass;

static const hkInternalClassEnumItem hkbTransitionEffectSelfTransitionModeEnumItems[] = {
    {0, "SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC"},
    {1, "SELF_TRANSITION_MODE_CONTINUE"},
    {2, "SELF_TRANSITION_MODE_RESET"},
    {3, "SELF_TRANSITION_MODE_BLEND"},
};

static const hkInternalClassEnumItem hkbTransitionEffectEventModeEnumItems[] = {
    {0, "EVENT_MODE_DEFAULT"},
    {1, "EVENT_MODE_PROCESS_ALL"},
    {2, "EVENT_MODE_IGNORE_FROM_GENERATOR"},
    {3, "EVENT_MODE_IGNORE_TO_GENERATOR"},
};

static const hkInternalClassEnum hkbTransitionEffectEnums[] = {
    {"SelfTransitionMode", hkbTransitionEffectSelfTransitionModeEnumItems, 4, 0, 0},
    {"EventMode", hkbTransitionEffectEventModeEnumItems, 4, 0, 0},
};

const hkClassEnum *hkbTransitionEffectSelfTransitionModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbTransitionEffectEnums[0]);
const hkClassEnum *hkbTransitionEffectEventModeEnum = reinterpret_cast<const hkClassEnum *>(&hkbTransitionEffectEnums[1]);

static const hkDescriptionAttribute hkbTransitionEffect_selfTransitionMode_hkDescription = {"What to do if the to-generator is already active when the transition activates it."};
static const hkInternalCustomAttributes::Attribute hkbTransitionEffect_selfTransitionMode_AttributesList[] = {
    {"hk.Description", &hkbTransitionEffect_selfTransitionMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransitionEffect_selfTransitionMode_Attributes = {hkbTransitionEffect_selfTransitionMode_AttributesList, 1};

static const hkDescriptionAttribute hkbTransitionEffect_eventMode_hkDescription = {"How to process the events of the from-generator and to-generator."};
static const hkInternalCustomAttributes::Attribute hkbTransitionEffect_eventMode_AttributesList[] = {
    {"hk.Description", &hkbTransitionEffect_eventMode_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransitionEffect_eventMode_Attributes = {hkbTransitionEffect_eventMode_AttributesList, 1};

const hkInternalClassMember hkbTransitionEffect::Members[] = {
    {"selfTransitionMode", 0, hkbTransitionEffectSelfTransitionModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbTransitionEffect, m_selfTransitionMode), &hkbTransitionEffect_selfTransitionMode_Attributes},
    {"eventMode", 0, hkbTransitionEffectEventModeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(hkbTransitionEffect, m_eventMode), &hkbTransitionEffect_eventMode_Attributes},
    {"defaultEventMode", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTransitionEffect, m_defaultEventMode), 0},
    {"patchedBindingInfo", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTransitionEffect, m_patchedBindingInfo), 0},
    {"fromGenerator", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTransitionEffect, m_fromGenerator), 0},
    {"toGenerator", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbTransitionEffect, m_toGenerator), 0},
};

namespace {
struct hkbTransitionEffect_DefaultStruct {
    int s_defaultOffsets[6];
    signed char m_selfTransitionMode;
    signed char m_eventMode;
};
const hkbTransitionEffect_DefaultStruct hkbTransitionEffect_Default = {
    {
        HK_OFFSET_OF(hkbTransitionEffect_DefaultStruct, m_selfTransitionMode), HK_OFFSET_OF(hkbTransitionEffect_DefaultStruct,
        m_eventMode), -1, -1, -1, -1
    },
    3,
    0,
};
}  // namespace

const hkClass hkbTransitionEffectClass(
    "hkbTransitionEffect",
    &hkbGeneratorClass,
    sizeof(hkbTransitionEffect),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkbTransitionEffectEnums),
    2,
    reinterpret_cast<const hkClassMember *>(hkbTransitionEffect::Members),
    6,
    &hkbTransitionEffect_Default,
    0,
    0,
    0);

const hkClass &hkbTransitionEffect::staticClass() {
    return hkbTransitionEffectClass;
}
