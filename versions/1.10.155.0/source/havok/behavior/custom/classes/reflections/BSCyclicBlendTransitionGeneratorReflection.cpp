#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/generator/bscyclicblendtransition/bscyclicblendtransitiongenerator.h"

extern const hkClass BSCyclicBlendTransitionGeneratorClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClassEnum *hkbBlendCurveUtilsBlendCurveEnum;

static const hkInternalClassEnumItem BSCyclicBlendTransitionGeneratorCurrentBlendModeEnumItems[] = {
    {-1, "MODE_INACTIVE"},
    {0, "MODE_DEFAULT"},
    {1, "MODE_FROZEN"},
    {2, "MODE_BLENDING"},
    {3, "MODE_WAITINGFORBLENDING"},
    {4, "MODE_LOCKED"},
    {5, "MODE_LOCKED_WAITINGFORBLENDING"},
};

static const hkInternalClassEnum BSCyclicBlendTransitionGeneratorEnums[] = {
    {"CurrentBlendMode", BSCyclicBlendTransitionGeneratorCurrentBlendModeEnumItems, 7, 0, 0},
};

const hkClassEnum *BSCyclicBlendTransitionGeneratorCurrentBlendModeEnum = reinterpret_cast<const hkClassEnum *>(&BSCyclicBlendTransitionGeneratorEnums[0]);

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_pBlenderGenerator_hkDescription = {"The blender generator to create transitions for."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_pBlenderGenerator_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_pBlenderGenerator_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_pBlenderGenerator_Attributes = {BSCyclicBlendTransitionGenerator_pBlenderGenerator_AttributesList, 1};

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_EventToFreezeBlendValue_hkDescription = {"This event will make the blend parameter used stay static until this node is deactivated or the cross blend is started."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_EventToFreezeBlendValue_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_EventToFreezeBlendValue_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_EventToFreezeBlendValue_Attributes = {BSCyclicBlendTransitionGenerator_EventToFreezeBlendValue_AttributesList, 1};

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_EventToCrossBlend_hkDescription = {"This event will make cause a cross blend for m_fTransitionDuration happen between the froze blender and the live updating one."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_EventToCrossBlend_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_EventToCrossBlend_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_EventToCrossBlend_Attributes = {BSCyclicBlendTransitionGenerator_EventToCrossBlend_AttributesList, 1};

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_TransitionOutEvent_hkDescription = {"This event will freeze the node from processing any other events until the transition-in event."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_TransitionOutEvent_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_TransitionOutEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_TransitionOutEvent_Attributes = {BSCyclicBlendTransitionGenerator_TransitionOutEvent_AttributesList, 1};

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_TransitionInEvent_hkDescription = {"This event will re-enable the node from accepting events and cross-blend the node."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_TransitionInEvent_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_TransitionInEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_TransitionInEvent_Attributes = {BSCyclicBlendTransitionGenerator_TransitionInEvent_AttributesList, 1};

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_fBlendParameter_hkDescription = {"The blend paramter to pass into the cyclic blend generator.  DO NOT SET A VARIABLE ON THE REFERENCED BLENDER GENERATOR OR THIS WILL NOT FUNCTION PROPERLY!"};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_fBlendParameter_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_fBlendParameter_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_fBlendParameter_Attributes = {BSCyclicBlendTransitionGenerator_fBlendParameter_AttributesList, 1};

static const hkbRoleAttribute BSCyclicBlendTransitionGenerator_fTransitionDuration_hkbRoleAttribute = {hkbRoleAttribute::ROLE_TIME, hkbRoleAttribute::FLAG_NONE};
static const hkRangeRealAttribute BSCyclicBlendTransitionGenerator_fTransitionDuration_hkRangeReal(0.0f, 1000.0f, 0.0f, 10.0f);
static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_fTransitionDuration_hkDescription = {"The amount of time to blend the poses from the frozen value of the blend parameter and the live one."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_fTransitionDuration_AttributesList[] = {
    {"hkb.RoleAttribute", &BSCyclicBlendTransitionGenerator_fTransitionDuration_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.RangeReal", &BSCyclicBlendTransitionGenerator_fTransitionDuration_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSCyclicBlendTransitionGenerator_fTransitionDuration_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_fTransitionDuration_Attributes = {BSCyclicBlendTransitionGenerator_fTransitionDuration_AttributesList, 3};

static const hkDescriptionAttribute BSCyclicBlendTransitionGenerator_eBlendCurve_hkDescription = {"Which blend curve to use."};
static const hkInternalCustomAttributes::Attribute BSCyclicBlendTransitionGenerator_eBlendCurve_AttributesList[] = {
    {"hk.Description", &BSCyclicBlendTransitionGenerator_eBlendCurve_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSCyclicBlendTransitionGenerator_eBlendCurve_Attributes = {BSCyclicBlendTransitionGenerator_eBlendCurve_AttributesList, 1};

const hkInternalClassMember BSCyclicBlendTransitionGenerator::Members[] = {
    {"pBlenderGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::ALIGN_16, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_pBlenderGenerator), &BSCyclicBlendTransitionGenerator_pBlenderGenerator_Attributes},
    {"EventToFreezeBlendValue", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_EventToFreezeBlendValue), &BSCyclicBlendTransitionGenerator_EventToFreezeBlendValue_Attributes},
    {"EventToCrossBlend", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_EventToCrossBlend), &BSCyclicBlendTransitionGenerator_EventToCrossBlend_Attributes},
    {"TransitionOutEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_TransitionOutEvent), &BSCyclicBlendTransitionGenerator_TransitionOutEvent_Attributes},
    {"TransitionInEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_TransitionInEvent), &BSCyclicBlendTransitionGenerator_TransitionInEvent_Attributes},
    {"fBlendParameter", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_fBlendParameter), &BSCyclicBlendTransitionGenerator_fBlendParameter_Attributes},
    {"fTransitionDuration", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_fTransitionDuration), &BSCyclicBlendTransitionGenerator_fTransitionDuration_Attributes},
    {"eBlendCurve", 0, hkbBlendCurveUtilsBlendCurveEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_eBlendCurve), &BSCyclicBlendTransitionGenerator_eBlendCurve_Attributes},
    {"pTransitionBlenderGeneratorsA", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_pTransitionBlenderGeneratorsA), 0},
    {"sortedChildren", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_sortedChildren), 0},
    {"pTempOutput", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_pTempOutput), 0},
    {"currentMode", 0, 0, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSCyclicBlendTransitionGenerator, m_currentMode), 0},
};

const hkClass &BSCyclicBlendTransitionGenerator::staticClass() {
    return BSCyclicBlendTransitionGeneratorClass;
}
