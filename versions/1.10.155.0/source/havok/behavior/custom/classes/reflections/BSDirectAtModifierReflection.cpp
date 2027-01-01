#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"

extern const hkClass BSDirectAtModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *BSDirectAtModifierTARGETEnum;
extern const hkClassEnum *BSDirectAtModifierCONTEXTEnum;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSDirectAtModifierTypeInfo;

static const hkInternalClassEnumItem BSDirectAtModifierTARGETEnumItems[] = {
    {0, "AppSupplied"},
    {1, "Camera"},
};

static const hkInternalClassEnumItem BSDirectAtModifierCONTEXTEnumItems[] = {
    {0, "None"},
    {1, "BlockAnticipate"},
    {2, "BowAttack"},
    {3, "GunAttack"},
    {4, "MagicAttack"},
};

static const hkInternalClassEnum BSDirectAtModifierEnums[] = {
    {"TARGET", BSDirectAtModifierTARGETEnumItems, 2, 0, 0},
    {"CONTEXT", BSDirectAtModifierCONTEXTEnumItems, 5, 0, 0},
};

const hkClassEnum *BSDirectAtModifierTARGETEnum = reinterpret_cast<const hkClassEnum *>(&BSDirectAtModifierEnums[0]);
const hkClassEnum *BSDirectAtModifierCONTEXTEnum = reinterpret_cast<const hkClassEnum *>(&BSDirectAtModifierEnums[1]);

static const hkDescriptionAttribute BSDirectAtModifier_directAtOn_hkDescription = {"Whether or not the direct at should be on."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_directAtOn_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_directAtOn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_directAtOn_Attributes = {BSDirectAtModifier_directAtOn_AttributesList, 1};

static const hkDescriptionAttribute BSDirectAtModifier_target_hkDescription = {"The target."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_target_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_target_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_target_Attributes = {BSDirectAtModifier_target_AttributesList, 1};

static const hkDescriptionAttribute BSDirectAtModifier_context_hkDescription = {"The context."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_context_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_context_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_context_Attributes = {BSDirectAtModifier_context_AttributesList, 1};

static const hkbRoleAttribute BSDirectAtModifier_sourceBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSDirectAtModifier_sourceBoneIndex_hkDescription = {"Index of the source bone for the calculations.  If set to -1 the root bone will be used."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_sourceBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_sourceBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_sourceBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_sourceBoneIndex_Attributes = {BSDirectAtModifier_sourceBoneIndex_AttributesList, 2};

static const hkDescriptionAttribute BSDirectAtModifier_offsetsCharacterRelative_hkDescription = {"Whether or not the angle offsets should be relative to the character."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_offsetsCharacterRelative_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_offsetsCharacterRelative_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_offsetsCharacterRelative_Attributes = {BSDirectAtModifier_offsetsCharacterRelative_AttributesList, 1};

static const hkbRoleAttribute BSDirectAtModifier_startBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSDirectAtModifier_startBoneIndex_hkDescription = {"Index of the first bone in the chain."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_startBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_startBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_startBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_startBoneIndex_Attributes = {BSDirectAtModifier_startBoneIndex_AttributesList, 2};

static const hkbRoleAttribute BSDirectAtModifier_endBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSDirectAtModifier_endBoneIndex_hkDescription = {"Index of the last bone in the chain."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_endBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_endBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_endBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_endBoneIndex_Attributes = {BSDirectAtModifier_endBoneIndex_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_limitHeadingDegreesCCW_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSDirectAtModifier_limitHeadingDegreesCCW_hkDescription = {"The heading is limited by a cone having this angle, in degrees, between its center and its side rotating counter clockwise."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_limitHeadingDegreesCCW_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_limitHeadingDegreesCCW_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_limitHeadingDegreesCCW_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_limitHeadingDegreesCCW_Attributes = {BSDirectAtModifier_limitHeadingDegreesCCW_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_limitHeadingDegreesCW_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSDirectAtModifier_limitHeadingDegreesCW_hkDescription = {"The heading is limited by a cone having this angle, in degrees, between its center and its side rotating counter clockwise."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_limitHeadingDegreesCW_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_limitHeadingDegreesCW_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_limitHeadingDegreesCW_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_limitHeadingDegreesCW_Attributes = {BSDirectAtModifier_limitHeadingDegreesCW_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_limitPitchDegreesUp_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSDirectAtModifier_limitPitchDegreesUp_hkDescription = {"The pitch is limited by a cone having this angle on its topside, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_limitPitchDegreesUp_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_limitPitchDegreesUp_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_limitPitchDegreesUp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_limitPitchDegreesUp_Attributes = {BSDirectAtModifier_limitPitchDegreesUp_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_limitPitchDegreesDown_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSDirectAtModifier_limitPitchDegreesDown_hkDescription = {"The pitch is limited by a cone having this angle on its bottom side, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_limitPitchDegreesDown_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_limitPitchDegreesDown_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_limitPitchDegreesDown_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_limitPitchDegreesDown_Attributes = {BSDirectAtModifier_limitPitchDegreesDown_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_onGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSDirectAtModifier_onGain_hkDescription = {"Gain used as an acceleration when directing the bone chain at a target."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_onGain_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_onGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_onGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_onGain_Attributes = {BSDirectAtModifier_onGain_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_offGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSDirectAtModifier_offGain_hkDescription = {"Gain used as an acceleration when no longer directing a bone chain at a target."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_offGain_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_offGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_offGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_offGain_Attributes = {BSDirectAtModifier_offGain_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_onLeadIn_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSDirectAtModifier_onLeadIn_hkDescription = {"Gain that can be used to provide a ramp up to the full on gain."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_onLeadIn_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_onLeadIn_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_onLeadIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_onLeadIn_Attributes = {BSDirectAtModifier_onLeadIn_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_offLeadIn_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSDirectAtModifier_offLeadIn_hkDescription = {"Gain that can be used to provide a ramp up to the full off gain."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_offLeadIn_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_offLeadIn_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_offLeadIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_offLeadIn_Attributes = {BSDirectAtModifier_offLeadIn_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_initialHeadingOffset_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSDirectAtModifier_initialHeadingOffset_hkDescription = {"An initial heading offset."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_initialHeadingOffset_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_initialHeadingOffset_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_initialHeadingOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_initialHeadingOffset_Attributes = {BSDirectAtModifier_initialHeadingOffset_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_initialPitchOffset_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSDirectAtModifier_initialPitchOffset_hkDescription = {"An initial pitch offset."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_initialPitchOffset_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_initialPitchOffset_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_initialPitchOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_initialPitchOffset_Attributes = {BSDirectAtModifier_initialPitchOffset_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_initialGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSDirectAtModifier_initialGain_hkDescription = {"An initial gain."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_initialGain_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_initialGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_initialGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_initialGain_Attributes = {BSDirectAtModifier_initialGain_AttributesList, 2};

static const hkDescriptionAttribute BSDirectAtModifier_allowSourceBonePoseCapture_hkDescription = {"Whether or not to allow capture of the source bone pose."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_allowSourceBonePoseCapture_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_allowSourceBonePoseCapture_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_allowSourceBonePoseCapture_Attributes = {BSDirectAtModifier_allowSourceBonePoseCapture_AttributesList, 1};

static const hkRangeRealAttribute BSDirectAtModifier_sourceBonePoseCaptureBlendGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSDirectAtModifier_sourceBonePoseCaptureBlendGain_hkDescription = {"The gain used when blending to or from a captured pose."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_sourceBonePoseCaptureBlendGain_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_sourceBonePoseCaptureBlendGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_sourceBonePoseCaptureBlendGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_sourceBonePoseCaptureBlendGain_Attributes = {BSDirectAtModifier_sourceBonePoseCaptureBlendGain_AttributesList, 2};

static const hkbRoleAttribute BSDirectAtModifier_useCurrentSourceBonePoseEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSDirectAtModifier_useCurrentSourceBonePoseEventId_hkDescription = {"Event that indicates that the modifier should use the current pose for the source bone."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_useCurrentSourceBonePoseEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_useCurrentSourceBonePoseEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_useCurrentSourceBonePoseEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_useCurrentSourceBonePoseEventId_Attributes = {BSDirectAtModifier_useCurrentSourceBonePoseEventId_AttributesList, 2};

static const hkDescriptionAttribute BSDirectAtModifier_counteractSourceBoneWorldSpaceDelta_hkDescription = {"Whether or not to counteract the world space rotation of the source bone."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_counteractSourceBoneWorldSpaceDelta_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_counteractSourceBoneWorldSpaceDelta_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_counteractSourceBoneWorldSpaceDelta_Attributes = {BSDirectAtModifier_counteractSourceBoneWorldSpaceDelta_AttributesList, 1};

static const hkbRoleAttribute BSDirectAtModifier_snapToTargetEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSDirectAtModifier_snapToTargetEventId_hkDescription = {"Event used to force the modifier to snap to the target pose."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_snapToTargetEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_snapToTargetEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_snapToTargetEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_snapToTargetEventId_Attributes = {BSDirectAtModifier_snapToTargetEventId_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_directAtCameraX_hkRangeReal(-99999.0f, 99999.0f, -99999.0f, 99999.0f);
static const hkDescriptionAttribute BSDirectAtModifier_directAtCameraX_hkDescription = {"The X coordinate of the camera position. This should be set to camerafromx."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_directAtCameraX_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_directAtCameraX_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_directAtCameraX_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_directAtCameraX_Attributes = {BSDirectAtModifier_directAtCameraX_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_directAtCameraY_hkRangeReal(-99999.0f, 99999.0f, -99999.0f, 99999.0f);
static const hkDescriptionAttribute BSDirectAtModifier_directAtCameraY_hkDescription = {"The Y coordinate of the camera position. This should be set to camerafromy."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_directAtCameraY_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_directAtCameraY_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_directAtCameraY_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_directAtCameraY_Attributes = {BSDirectAtModifier_directAtCameraY_AttributesList, 2};

static const hkRangeRealAttribute BSDirectAtModifier_directAtCameraZ_hkRangeReal(-99999.0f, 99999.0f, -99999.0f, 99999.0f);
static const hkDescriptionAttribute BSDirectAtModifier_directAtCameraZ_hkDescription = {"The Z coordinate of the camera position. This should be set to camerafromz."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_directAtCameraZ_AttributesList[] = {
    {"hk.RangeReal", &BSDirectAtModifier_directAtCameraZ_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSDirectAtModifier_directAtCameraZ_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_directAtCameraZ_Attributes = {BSDirectAtModifier_directAtCameraZ_AttributesList, 2};

static const hkDescriptionAttribute BSDirectAtModifier_drawDebugInfo_hkDescription = {"Whether or not to draw the debug info."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_drawDebugInfo_AttributesList[] = {
    {"hk.Description", &BSDirectAtModifier_drawDebugInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_drawDebugInfo_Attributes = {BSDirectAtModifier_drawDebugInfo_AttributesList, 1};

static const hkbRoleAttribute BSDirectAtModifier_active_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDirectAtModifier_active_hkDescription = {"Output indicating whether or not the modifier is active."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_active_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_active_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_active_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_active_Attributes = {BSDirectAtModifier_active_AttributesList, 2};

static const hkbRoleAttribute BSDirectAtModifier_currentHeadingOffset_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDirectAtModifier_currentHeadingOffset_hkDescription = {"Output of the current heading."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_currentHeadingOffset_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_currentHeadingOffset_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_currentHeadingOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_currentHeadingOffset_Attributes = {BSDirectAtModifier_currentHeadingOffset_AttributesList, 2};

static const hkbRoleAttribute BSDirectAtModifier_currentPitchOffset_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDirectAtModifier_currentPitchOffset_hkDescription = {"Output of the current pitch."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_currentPitchOffset_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_currentPitchOffset_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_currentPitchOffset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_currentPitchOffset_Attributes = {BSDirectAtModifier_currentPitchOffset_AttributesList, 2};

static const hkbRoleAttribute BSDirectAtModifier_currentGain_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDirectAtModifier_currentGain_hkDescription = {"Output of the current gain."};
static const hkInternalCustomAttributes::Attribute BSDirectAtModifier_currentGain_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDirectAtModifier_currentGain_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDirectAtModifier_currentGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDirectAtModifier_currentGain_Attributes = {BSDirectAtModifier_currentGain_AttributesList, 2};

const hkInternalClassMember BSDirectAtModifier::Members[] = {
    {"directAtOn", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_directAtOn), &BSDirectAtModifier_directAtOn_Attributes},
    {"target", 0, BSDirectAtModifierTARGETEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_target), &BSDirectAtModifier_target_Attributes},
    {"context", 0, BSDirectAtModifierCONTEXTEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_context), &BSDirectAtModifier_context_Attributes},
    {"sourceBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_sourceBoneIndex), &BSDirectAtModifier_sourceBoneIndex_Attributes},
    {"offsetsCharacterRelative", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_offsetsCharacterRelative), &BSDirectAtModifier_offsetsCharacterRelative_Attributes},
    {"startBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_startBoneIndex), &BSDirectAtModifier_startBoneIndex_Attributes},
    {"endBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_endBoneIndex), &BSDirectAtModifier_endBoneIndex_Attributes},
    {"limitHeadingDegreesCCW", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_limitHeadingDegreesCCW), &BSDirectAtModifier_limitHeadingDegreesCCW_Attributes},
    {"limitHeadingDegreesCW", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_limitHeadingDegreesCW), &BSDirectAtModifier_limitHeadingDegreesCW_Attributes},
    {"limitPitchDegreesUp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_limitPitchDegreesUp), &BSDirectAtModifier_limitPitchDegreesUp_Attributes},
    {"limitPitchDegreesDown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_limitPitchDegreesDown), &BSDirectAtModifier_limitPitchDegreesDown_Attributes},
    {"onGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_onGain), &BSDirectAtModifier_onGain_Attributes},
    {"offGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_offGain), &BSDirectAtModifier_offGain_Attributes},
    {"onLeadIn", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_onLeadIn), &BSDirectAtModifier_onLeadIn_Attributes},
    {"offLeadIn", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_offLeadIn), &BSDirectAtModifier_offLeadIn_Attributes},
    {"initialHeadingOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_initialHeadingOffset), &BSDirectAtModifier_initialHeadingOffset_Attributes},
    {"initialPitchOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_initialPitchOffset), &BSDirectAtModifier_initialPitchOffset_Attributes},
    {"initialGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_initialGain), &BSDirectAtModifier_initialGain_Attributes},
    {"allowSourceBonePoseCapture", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_allowSourceBonePoseCapture), &BSDirectAtModifier_allowSourceBonePoseCapture_Attributes},
    {"sourceBonePoseCaptureBlendGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_sourceBonePoseCaptureBlendGain), &BSDirectAtModifier_sourceBonePoseCaptureBlendGain_Attributes},
    {"useCurrentSourceBonePoseEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_useCurrentSourceBonePoseEventId), &BSDirectAtModifier_useCurrentSourceBonePoseEventId_Attributes},
    {"counteractSourceBoneWorldSpaceDelta", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_counteractSourceBoneWorldSpaceDelta), &BSDirectAtModifier_counteractSourceBoneWorldSpaceDelta_Attributes},
    {"snapToTargetEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_snapToTargetEventId), &BSDirectAtModifier_snapToTargetEventId_Attributes},
    {"directAtCameraX", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_directAtCameraX), &BSDirectAtModifier_directAtCameraX_Attributes},
    {"directAtCameraY", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_directAtCameraY), &BSDirectAtModifier_directAtCameraY_Attributes},
    {"directAtCameraZ", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_directAtCameraZ), &BSDirectAtModifier_directAtCameraZ_Attributes},
    {"drawDebugInfo", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_drawDebugInfo), &BSDirectAtModifier_drawDebugInfo_Attributes},
    {"active", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_active), &BSDirectAtModifier_active_Attributes},
    {"currentHeadingOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_currentHeadingOffset), &BSDirectAtModifier_currentHeadingOffset_Attributes},
    {"currentPitchOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_currentPitchOffset), &BSDirectAtModifier_currentPitchOffset_Attributes},
    {"currentGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDirectAtModifier, m_currentGain), &BSDirectAtModifier_currentGain_Attributes},
    {"firstModify", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_firstModify), 0},
    {"headingOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_headingOffset), 0},
    {"pitchOffset", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_pitchOffset), 0},
    {"buseSourceBonePoseCapture", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_buseSourceBonePoseCapture), 0},
    {"sourceBonePoseGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_sourceBonePoseGain), 0},
    {"sourceBonePoseCapture", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_sourceBonePoseCapture), 0},
    {"sourceBonePose", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_sourceBonePose), 0},
    {"sourceBoneDirWS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_sourceBoneDirWS), 0},
    {"snapToTarget", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_snapToTarget), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_timeStep), 0},
    {"directAtTarget", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_directAtTarget), 0},
    {"targetLocation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_targetLocation), 0},
    {"worldTransform", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_worldTransform), 0},
    {"boneChainIndices", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSDirectAtModifier, m_boneChainIndices), 0},
};

namespace {
struct BSDirectAtModifier_DefaultStruct {
    int s_defaultOffsets[45];
    signed char m_directAtOn;
    short m_sourceBoneIndex;
    signed char m_offsetsCharacterRelative;
    short m_startBoneIndex;
    short m_endBoneIndex;
    float m_limitHeadingDegreesCCW;
    float m_limitHeadingDegreesCW;
    float m_limitPitchDegreesUp;
    float m_limitPitchDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    signed char m_allowSourceBonePoseCapture;
    float m_sourceBonePoseCaptureBlendGain;
    int m_useCurrentSourceBonePoseEventId;
    int m_snapToTargetEventId;
};
const BSDirectAtModifier_DefaultStruct BSDirectAtModifier_Default = {
    {
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_directAtOn), -1, -1, HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct,
        m_sourceBoneIndex), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_offsetsCharacterRelative),
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_startBoneIndex), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct,
        m_endBoneIndex), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_limitHeadingDegreesCCW),
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_limitHeadingDegreesCW), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct,
        m_limitPitchDegreesUp), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_limitPitchDegreesDown),
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_onGain), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_offGain),
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_onLeadIn), HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_offLeadIn),
        -2, -2, -2, HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_allowSourceBonePoseCapture),
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_sourceBonePoseCaptureBlendGain),
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_useCurrentSourceBonePoseEventId), -2,
        HK_OFFSET_OF(BSDirectAtModifier_DefaultStruct, m_snapToTargetEventId), -2, -2, -2, -2, -2, -2, -2, -2, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1
    },
    1,
    -1,
    1,
    -1,
    -1,
    90.0f,
    90.0f,
    90.0f,
    90.0f,
    0.05f,
    0.05f,
    1.0f,
    1.0f,
    1,
    0.05f,
    -1,
    -1,
};
}  // namespace

const hkClass BSDirectAtModifierClass(
    "BSDirectAtModifier",
    &hkbModifierClass,
    sizeof(BSDirectAtModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(BSDirectAtModifierEnums),
    2,
    reinterpret_cast<const hkClassMember *>(BSDirectAtModifier::Members),
    45,
    &BSDirectAtModifier_Default,
    0,
    0,
    3);

const hkClass &BSDirectAtModifier::staticClass() {
    return BSDirectAtModifierClass;
}

static void finishLoadedObjectBSDirectAtModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSDirectAtModifier(f);
}

static void cleanupLoadedObjectBSDirectAtModifier(void *p) {
    static_cast<BSDirectAtModifier *>(p)->~BSDirectAtModifier();
}

static const void *getVtableBSDirectAtModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSDirectAtModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSDirectAtModifier(f);
    return u.pointer;
}

const hkTypeInfo BSDirectAtModifierTypeInfo(
    "BSDirectAtModifier",
    "!BSDirectAtModifier",
    finishLoadedObjectBSDirectAtModifier,
    cleanupLoadedObjectBSDirectAtModifier,
    getVtableBSDirectAtModifier(),
    sizeof(BSDirectAtModifier));
