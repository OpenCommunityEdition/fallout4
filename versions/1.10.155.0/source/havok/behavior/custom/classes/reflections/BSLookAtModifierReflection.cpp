#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"

extern const hkClass BSLookAtModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *BSLookAtModifierTARGETEnum;
extern const hkClassEnum *BSLookAtModifierCHARACTER_TYPEEnum;
extern const hkClass BSLookAtModifierBoneDataClass;
extern const hkClass hkRangeRealAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSLookAtModifierTypeInfo;

static const hkInternalClassEnumItem BSLookAtModifierTARGETEnumItems[] = {
    {0, "Default"},
    {1, "AppSupplied"},
    {2, "Camera"},
};

static const hkInternalClassEnumItem BSLookAtModifierCHARACTER_TYPEEnumItems[] = {
    {0, "Generic"},
    {1, "Biped"},
};

static const hkInternalClassEnum BSLookAtModifierEnums[] = {
    {"TARGET", BSLookAtModifierTARGETEnumItems, 3, 0, 0},
    {"CHARACTER_TYPE", BSLookAtModifierCHARACTER_TYPEEnumItems, 2, 0, 0},
};

const hkClassEnum *BSLookAtModifierTARGETEnum = reinterpret_cast<const hkClassEnum *>(&BSLookAtModifierEnums[0]);
const hkClassEnum *BSLookAtModifierCHARACTER_TYPEEnum = reinterpret_cast<const hkClassEnum *>(&BSLookAtModifierEnums[1]);

static const hkDescriptionAttribute BSLookAtModifier_additive_hkDescription = {"Whether or not to apply an additive modification."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_additive_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_additive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_additive_Attributes = {BSLookAtModifier_additive_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_clampAdditive_hkDescription = {"Whether or not to apply a clamp to additive modification."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_clampAdditive_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_clampAdditive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_clampAdditive_Attributes = {BSLookAtModifier_clampAdditive_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_target_hkDescription = {"The target."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_target_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_target_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_target_Attributes = {BSLookAtModifier_target_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_HeadTrackingOn1_hkDescription = {"ANDed with HeadTrackingOn2 to determine whether or not to look at target. This is ignored if m_target is AppSupplied or Camera."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_HeadTrackingOn1_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_HeadTrackingOn1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_HeadTrackingOn1_Attributes = {BSLookAtModifier_HeadTrackingOn1_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_HeadTrackingOn2_hkDescription = {"ANDed with HeadTrackingOn1 to determine whether or not to look at target. This is ignored if m_target is AppSupplied or Camera."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_HeadTrackingOn2_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_HeadTrackingOn2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_HeadTrackingOn2_Attributes = {BSLookAtModifier_HeadTrackingOn2_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_characterType_hkDescription = {"The character type."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_characterType_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_characterType_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_characterType_Attributes = {BSLookAtModifier_characterType_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_rootBone_hkDescription = {"The root bone of the look chain. Modification is not applied to this bone but it is referenced for calculations."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_rootBone_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_rootBone_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_rootBone_Attributes = {BSLookAtModifier_rootBone_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_bones_hkDescription = {"The properties of each bone in the look chain."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_bones_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_bones_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_bones_Attributes = {BSLookAtModifier_bones_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_eyeBones_hkDescription = {"The properties of each eye bone in the look chain."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_eyeBones_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_eyeBones_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_eyeBones_Attributes = {BSLookAtModifier_eyeBones_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifier_useIndividualLimitAngles_hkDescription = {"Whether or not to use individual limit angles"};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_useIndividualLimitAngles_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_useIndividualLimitAngles_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_useIndividualLimitAngles_Attributes = {BSLookAtModifier_useIndividualLimitAngles_AttributesList, 1};

static const hkRangeRealAttribute BSLookAtModifier_limitAngleThresholdDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSLookAtModifier_limitAngleThresholdDegrees_hkDescription = {"Angle offset, from m_limitAngleDegrees, at which the modifier should no longer be active."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_limitAngleThresholdDegrees_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_limitAngleThresholdDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_limitAngleThresholdDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_limitAngleThresholdDegrees_Attributes = {BSLookAtModifier_limitAngleThresholdDegrees_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifier_continueLookOutsideOfLimit_hkDescription = {"Whether or not to continue the look when the target is outside of the limit."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_continueLookOutsideOfLimit_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_continueLookOutsideOfLimit_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_continueLookOutsideOfLimit_Attributes = {BSLookAtModifier_continueLookOutsideOfLimit_AttributesList, 1};

static const hkRangeRealAttribute BSLookAtModifier_onGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifier_onGain_hkDescription = {"Gain used as an acceleration when looking at a target."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_onGain_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_onGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_onGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_onGain_Attributes = {BSLookAtModifier_onGain_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifier_offGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifier_offGain_hkDescription = {"Gain used as an acceleration when ceasing to look at a target."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_offGain_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_offGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_offGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_offGain_Attributes = {BSLookAtModifier_offGain_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifier_onLeadIn_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifier_onLeadIn_hkDescription = {"Gain that can be used to provide a ramp up to the full m_onGain."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_onLeadIn_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_onLeadIn_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_onLeadIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_onLeadIn_Attributes = {BSLookAtModifier_onLeadIn_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifier_offLeadIn_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifier_offLeadIn_hkDescription = {"Gain that can be used to provide a ramp up to the full m_offGain."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_offLeadIn_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_offLeadIn_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_offLeadIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_offLeadIn_Attributes = {BSLookAtModifier_offLeadIn_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifier_useBoneGains_hkDescription = {"Whether or not to use the individual bone gains."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_useBoneGains_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_useBoneGains_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_useBoneGains_Attributes = {BSLookAtModifier_useBoneGains_AttributesList, 1};

static const hkRangeRealAttribute BSLookAtModifier_refPoseBlendGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifier_refPoseBlendGain_hkDescription = {"The gain used when blending to a reference pose."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_refPoseBlendGain_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_refPoseBlendGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_refPoseBlendGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_refPoseBlendGain_Attributes = {BSLookAtModifier_refPoseBlendGain_AttributesList, 2};

static const hkbRoleAttribute BSLookAtModifier_restoreDefaultRefPosEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSLookAtModifier_restoreDefaultRefPosEventId_hkDescription = {"Event used to restore the reference pose, used for additive modification, to the default."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_restoreDefaultRefPosEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifier_restoreDefaultRefPosEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifier_restoreDefaultRefPosEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_restoreDefaultRefPosEventId_Attributes = {BSLookAtModifier_restoreDefaultRefPosEventId_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifier_targetLocation_hkDescription = {"The target location in the world coordinates. This is ignored if m_target is AppSupplied or Camera."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_targetLocation_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_targetLocation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_targetLocation_Attributes = {BSLookAtModifier_targetLocation_AttributesList, 1};

static const hkbRoleAttribute BSLookAtModifier_targetOutsideLimits_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSLookAtModifier_targetOutsideLimits_hkDescription = {"Whether or not the target is outside of the limits."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_targetOutsideLimits_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifier_targetOutsideLimits_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifier_targetOutsideLimits_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_targetOutsideLimits_Attributes = {BSLookAtModifier_targetOutsideLimits_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifier_targetOutOfLimitEvent_hkDescription = {"The event that is raised when the target location is out of the look limit."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_targetOutOfLimitEvent_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_targetOutOfLimitEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_targetOutOfLimitEvent_Attributes = {BSLookAtModifier_targetOutOfLimitEvent_AttributesList, 1};

static const hkbRoleAttribute BSLookAtModifier_snapToTargetEventId_hkbRoleAttribute = {hkbRoleAttribute::ROLE_EVENT_ID, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSLookAtModifier_snapToTargetEventId_hkDescription = {"Event used to force the modifier to snap to the target pose."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_snapToTargetEventId_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifier_snapToTargetEventId_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifier_snapToTargetEventId_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_snapToTargetEventId_Attributes = {BSLookAtModifier_snapToTargetEventId_AttributesList, 2};

static const hkbRoleAttribute BSLookAtModifier_lookActive_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSLookAtModifier_lookActive_hkDescription = {"Whether or not the target is being actively looked at."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_lookActive_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifier_lookActive_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifier_lookActive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_lookActive_Attributes = {BSLookAtModifier_lookActive_AttributesList, 2};

static const hkbRoleAttribute BSLookAtModifier_modificationActive_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSLookAtModifier_modificationActive_hkDescription = {"Whether or not modification is active."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_modificationActive_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifier_modificationActive_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifier_modificationActive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_modificationActive_Attributes = {BSLookAtModifier_modificationActive_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifier_lookAtCameraX_hkRangeReal(-99999.0f, 99999.0f, -99999.0f, 99999.0f);
static const hkDescriptionAttribute BSLookAtModifier_lookAtCameraX_hkDescription = {"The X coordinate of the camera position. This should be set to camerafromx.."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_lookAtCameraX_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_lookAtCameraX_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_lookAtCameraX_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_lookAtCameraX_Attributes = {BSLookAtModifier_lookAtCameraX_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifier_lookAtCameraY_hkRangeReal(-99999.0f, 99999.0f, -99999.0f, 99999.0f);
static const hkDescriptionAttribute BSLookAtModifier_lookAtCameraY_hkDescription = {"The Y coordinate of the camera position. This should be set to camerafromy."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_lookAtCameraY_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_lookAtCameraY_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_lookAtCameraY_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_lookAtCameraY_Attributes = {BSLookAtModifier_lookAtCameraY_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifier_lookAtCameraZ_hkRangeReal(-99999.0f, 99999.0f, -99999.0f, 99999.0f);
static const hkDescriptionAttribute BSLookAtModifier_lookAtCameraZ_hkDescription = {"The Z coordinate of the camera position. This should be set to camerafromz."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_lookAtCameraZ_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifier_lookAtCameraZ_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifier_lookAtCameraZ_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_lookAtCameraZ_Attributes = {BSLookAtModifier_lookAtCameraZ_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifier_drawDebugInfo_hkDescription = {"Whether or not to draw the debug info."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifier_drawDebugInfo_AttributesList[] = {
    {"hk.Description", &BSLookAtModifier_drawDebugInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifier_drawDebugInfo_Attributes = {BSLookAtModifier_drawDebugInfo_AttributesList, 1};

static const hkInternalClassMember BSLookAtModifierClass_Members[] = {
    {"additive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_additive), &BSLookAtModifier_additive_Attributes},
    {"clampAdditive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_clampAdditive), &BSLookAtModifier_clampAdditive_Attributes},
    {"target", 0, BSLookAtModifierTARGETEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_target), &BSLookAtModifier_target_Attributes},
    {"HeadTrackingOn1", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_HeadTrackingOn1), &BSLookAtModifier_HeadTrackingOn1_Attributes},
    {"HeadTrackingOn2", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_HeadTrackingOn2), &BSLookAtModifier_HeadTrackingOn2_Attributes},
    {"characterType", 0, BSLookAtModifierCHARACTER_TYPEEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_characterType), &BSLookAtModifier_characterType_Attributes},
    {"rootBone", &BSLookAtModifierBoneDataClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_rootBone), &BSLookAtModifier_rootBone_Attributes},
    {"bones", &BSLookAtModifierBoneDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_bones), &BSLookAtModifier_bones_Attributes},
    {"eyeBones", &BSLookAtModifierBoneDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_eyeBones), &BSLookAtModifier_eyeBones_Attributes},
    {"useIndividualLimitAngles", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_useIndividualLimitAngles), &BSLookAtModifier_useIndividualLimitAngles_Attributes},
    {"limitAngleThresholdDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_limitAngleThresholdDegrees), &BSLookAtModifier_limitAngleThresholdDegrees_Attributes},
    {"continueLookOutsideOfLimit", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_continueLookOutsideOfLimit), &BSLookAtModifier_continueLookOutsideOfLimit_Attributes},
    {"onGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_onGain), &BSLookAtModifier_onGain_Attributes},
    {"offGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_offGain), &BSLookAtModifier_offGain_Attributes},
    {"onLeadIn", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_onLeadIn), &BSLookAtModifier_onLeadIn_Attributes},
    {"offLeadIn", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_offLeadIn), &BSLookAtModifier_offLeadIn_Attributes},
    {"useBoneGains", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_useBoneGains), &BSLookAtModifier_useBoneGains_Attributes},
    {"refPoseBlendGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_refPoseBlendGain), &BSLookAtModifier_refPoseBlendGain_Attributes},
    {"restoreDefaultRefPosEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_restoreDefaultRefPosEventId), &BSLookAtModifier_restoreDefaultRefPosEventId_Attributes},
    {"targetLocation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_targetLocation), &BSLookAtModifier_targetLocation_Attributes},
    {"targetOutsideLimits", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_targetOutsideLimits), &BSLookAtModifier_targetOutsideLimits_Attributes},
    {"targetOutOfLimitEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_targetOutOfLimitEvent), &BSLookAtModifier_targetOutOfLimitEvent_Attributes},
    {"snapToTargetEventId", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_snapToTargetEventId), &BSLookAtModifier_snapToTargetEventId_Attributes},
    {"lookActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_lookActive), &BSLookAtModifier_lookActive_Attributes},
    {"modificationActive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_modificationActive), &BSLookAtModifier_modificationActive_Attributes},
    {"lookAtCameraX", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_lookAtCameraX), &BSLookAtModifier_lookAtCameraX_Attributes},
    {"lookAtCameraY", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_lookAtCameraY), &BSLookAtModifier_lookAtCameraY_Attributes},
    {"lookAtCameraZ", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_lookAtCameraZ), &BSLookAtModifier_lookAtCameraZ_Attributes},
    {"drawDebugInfo", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifier, m_drawDebugInfo), &BSLookAtModifier_drawDebugInfo_Attributes},
    {"prevLookAtTarget", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_prevLookAtTarget), 0},
    {"targetOutsideLimitsPrev", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_targetOutsideLimitsPrev), 0},
    {"buseCustomRefPose", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_buseCustomRefPose), 0},
    {"refPoseGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_refPoseGain), 0},
    {"snapToTarget", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_snapToTarget), 0},
    {"timeStep", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_timeStep), 0},
    {"curLookAtTarget", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_curLookAtTarget), 0},
    {"curTargetLocation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_curTargetLocation), 0},
    {"ballBonesValid", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifier, m_ballBonesValid), 0},
};

namespace {
struct BSLookAtModifier_DefaultStruct {
    int s_defaultOffsets[38];
    signed char m_HeadTrackingOn1;
    signed char m_HeadTrackingOn2;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    signed char m_useBoneGains;
    float m_refPoseBlendGain;
    int m_restoreDefaultRefPosEventId;
    float m_targetLocation[4];
    int m_snapToTargetEventId;
};
const BSLookAtModifier_DefaultStruct BSLookAtModifier_Default = {
    {
        -2, -2, -1, HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_HeadTrackingOn1), HK_OFFSET_OF(BSLookAtModifier_DefaultStruct,
        m_HeadTrackingOn2), -1, -1, -1, -1, -2, -2, -2, HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_onGain),
        HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_offGain), HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_onLeadIn),
        HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_offLeadIn), HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_useBoneGains),
        HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_refPoseBlendGain), HK_OFFSET_OF(BSLookAtModifier_DefaultStruct,
        m_restoreDefaultRefPosEventId), HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_targetLocation), -2, -1,
        HK_OFFSET_OF(BSLookAtModifier_DefaultStruct, m_snapToTargetEventId), -2, -2, -2, -2, -2, -2, -1, -1, -1, -1, -1, -1, -1,
        -1, -1
    },
    1,
    1,
    0.05f,
    0.05f,
    1.0f,
    1.0f,
    1,
    0.05f,
    -1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    -1,
};
}  // namespace

const hkClass BSLookAtModifierClass(
    "BSLookAtModifier",
    &hkbModifierClass,
    sizeof(BSLookAtModifier),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(BSLookAtModifierEnums),
    2,
    reinterpret_cast<const hkClassMember *>(BSLookAtModifierClass_Members),
    38,
    &BSLookAtModifier_Default,
    0,
    0,
    5);

const hkClass &BSLookAtModifier::staticClass() {
    return BSLookAtModifierClass;
}

static void finishLoadedObjectBSLookAtModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSLookAtModifier(f);
}

static void cleanupLoadedObjectBSLookAtModifier(void *p) {
    static_cast<BSLookAtModifier *>(p)->~BSLookAtModifier();
}

static const void *getVtableBSLookAtModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSLookAtModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSLookAtModifier(f);
    return u.pointer;
}

const hkTypeInfo BSLookAtModifierTypeInfo(
    "BSLookAtModifier",
    "!BSLookAtModifier",
    finishLoadedObjectBSLookAtModifier,
    cleanupLoadedObjectBSLookAtModifier,
    getVtableBSLookAtModifier(),
    sizeof(BSLookAtModifier));
