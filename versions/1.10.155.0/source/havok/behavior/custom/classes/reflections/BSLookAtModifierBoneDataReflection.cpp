#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"

extern const hkClass BSLookAtModifierBoneDataClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClassEnum *BSLookAtModifierBoneDataAXIS_COLOREnum;
extern const hkClass hkRangeRealAttributeClass;
extern const hkTypeInfo BSLookAtModifierBoneDataTypeInfo;

static const hkInternalClassEnumItem BSLookAtModifierBoneDataAXIS_COLOREnumItems[] = {
    {0, "Red"},
    {1, "Green"},
    {2, "Blue"},
};

static const hkInternalClassEnum BSLookAtModifierBoneDataEnums[] = {
    {"AXIS_COLOR", BSLookAtModifierBoneDataAXIS_COLOREnumItems, 3, 0, 0},
};

const hkClassEnum *BSLookAtModifierBoneDataAXIS_COLOREnum = reinterpret_cast<const hkClassEnum *>(&BSLookAtModifierBoneDataEnums[0]);

static const hkbRoleAttribute BSLookAtModifierBoneData_index_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSLookAtModifierBoneData_index_hkDescription = {"The bone index."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_index_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifierBoneData_index_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_index_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_index_Attributes = {BSLookAtModifierBoneData_index_AttributesList, 2};

static const hkbRoleAttribute BSLookAtModifierBoneData_fwdAxisLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute BSLookAtModifierBoneData_fwdAxisLS_hkDescription = {"The forward axis of the bone, in local space of the bone."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_fwdAxisLS_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifierBoneData_fwdAxisLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_fwdAxisLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_fwdAxisLS_Attributes = {BSLookAtModifierBoneData_fwdAxisLS_AttributesList, 2};

static const hkbRoleAttribute BSLookAtModifierBoneData_upAxisLS_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NORMALIZED};
static const hkDescriptionAttribute BSLookAtModifierBoneData_upAxisLS_hkDescription = {"The up axis of the bone, in local space of the bone."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_upAxisLS_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLookAtModifierBoneData_upAxisLS_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_upAxisLS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_upAxisLS_Attributes = {BSLookAtModifierBoneData_upAxisLS_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifierBoneData_specifyAxesByColor_hkDescription = {"Whether or not to specify the axes according to the 3ds Max axis color.  If this is set Fwd Axis LS and Up Axis LS are ignored and the axes are derived from the value of Forward Axis Color and Up Axis Color."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_specifyAxesByColor_AttributesList[] = {
    {"hk.Description", &BSLookAtModifierBoneData_specifyAxesByColor_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_specifyAxesByColor_Attributes = {BSLookAtModifierBoneData_specifyAxesByColor_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifierBoneData_forwardAxisColor_hkDescription = {"The color of the forward axis in 3ds Max."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_forwardAxisColor_AttributesList[] = {
    {"hk.Description", &BSLookAtModifierBoneData_forwardAxisColor_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_forwardAxisColor_Attributes = {BSLookAtModifierBoneData_forwardAxisColor_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifierBoneData_upAxisColor_hkDescription = {"The color of the up axis in 3ds Max."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_upAxisColor_AttributesList[] = {
    {"hk.Description", &BSLookAtModifierBoneData_upAxisColor_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_upAxisColor_Attributes = {BSLookAtModifierBoneData_upAxisColor_AttributesList, 1};

static const hkRangeRealAttribute BSLookAtModifierBoneData_limitAngleDegrees_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_limitAngleDegrees_hkDescription = {"The range is limited by a cone having this angle, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_limitAngleDegrees_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_limitAngleDegrees_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_limitAngleDegrees_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_limitAngleDegrees_Attributes = {BSLookAtModifierBoneData_limitAngleDegrees_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_limitAngleDegreesLeft_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_limitAngleDegreesLeft_hkDescription = {"The left range is limited by a cone having this angle, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_limitAngleDegreesLeft_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_limitAngleDegreesLeft_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_limitAngleDegreesLeft_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_limitAngleDegreesLeft_Attributes = {BSLookAtModifierBoneData_limitAngleDegreesLeft_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_limitAngleDegreesRight_hkRangeReal(0.0f, 180.0f, 0.0f, 180.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_limitAngleDegreesRight_hkDescription = {"The right range is limited by a cone having this angle, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_limitAngleDegreesRight_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_limitAngleDegreesRight_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_limitAngleDegreesRight_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_limitAngleDegreesRight_Attributes = {BSLookAtModifierBoneData_limitAngleDegreesRight_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_limitAngleDegreesUp_hkRangeReal(0.0f, 90.0f, 0.0f, 90.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_limitAngleDegreesUp_hkDescription = {"The up range is limited by a cone having this angle, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_limitAngleDegreesUp_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_limitAngleDegreesUp_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_limitAngleDegreesUp_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_limitAngleDegreesUp_Attributes = {BSLookAtModifierBoneData_limitAngleDegreesUp_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_limitAngleDegreesDown_hkRangeReal(0.0f, 90.0f, 0.0f, 90.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_limitAngleDegreesDown_hkDescription = {"The down range is limited by a cone having this angle, in degrees, between its center and its side."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_limitAngleDegreesDown_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_limitAngleDegreesDown_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_limitAngleDegreesDown_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_limitAngleDegreesDown_Attributes = {BSLookAtModifierBoneData_limitAngleDegreesDown_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_onGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_onGain_hkDescription = {"Gain used as an acceleration when looking at a target."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_onGain_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_onGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_onGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_onGain_Attributes = {BSLookAtModifierBoneData_onGain_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_offGain_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_offGain_hkDescription = {"Gain used as an acceleration when ceasing to look at a target."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_offGain_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_offGain_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_offGain_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_offGain_Attributes = {BSLookAtModifierBoneData_offGain_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_onLeadIn_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_onLeadIn_hkDescription = {"Gain that can be used to provide a ramp up to the full m_onGain."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_onLeadIn_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_onLeadIn_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_onLeadIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_onLeadIn_Attributes = {BSLookAtModifierBoneData_onLeadIn_AttributesList, 2};

static const hkRangeRealAttribute BSLookAtModifierBoneData_offLeadIn_hkRangeReal(0.0f, 1.0f, 0.0f, 1.0f);
static const hkDescriptionAttribute BSLookAtModifierBoneData_offLeadIn_hkDescription = {"Gain that can be used to provide a ramp up to the full m_offGain."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_offLeadIn_AttributesList[] = {
    {"hk.RangeReal", &BSLookAtModifierBoneData_offLeadIn_hkRangeReal, &hkRangeRealAttributeClass},
    {"hk.Description", &BSLookAtModifierBoneData_offLeadIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_offLeadIn_Attributes = {BSLookAtModifierBoneData_offLeadIn_AttributesList, 2};

static const hkDescriptionAttribute BSLookAtModifierBoneData_rotateAboutAxes_hkDescription = {"Whether or not rotation should occur about the axes."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_rotateAboutAxes_AttributesList[] = {
    {"hk.Description", &BSLookAtModifierBoneData_rotateAboutAxes_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_rotateAboutAxes_Attributes = {BSLookAtModifierBoneData_rotateAboutAxes_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifierBoneData_enabled_hkDescription = {"Whether or not the bone is enabled."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_enabled_AttributesList[] = {
    {"hk.Description", &BSLookAtModifierBoneData_enabled_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_enabled_Attributes = {BSLookAtModifierBoneData_enabled_AttributesList, 1};

static const hkDescriptionAttribute BSLookAtModifierBoneData_drawDebugInfo_hkDescription = {"Whether or not to draw the debug info."};
static const hkInternalCustomAttributes::Attribute BSLookAtModifierBoneData_drawDebugInfo_AttributesList[] = {
    {"hk.Description", &BSLookAtModifierBoneData_drawDebugInfo_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLookAtModifierBoneData_drawDebugInfo_Attributes = {BSLookAtModifierBoneData_drawDebugInfo_AttributesList, 1};

static const hkInternalClassMember BSLookAtModifierBoneDataClass_Members[] = {
    {"index", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_index), &BSLookAtModifierBoneData_index_Attributes},
    {"fwdAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_fwdAxisLS), &BSLookAtModifierBoneData_fwdAxisLS_Attributes},
    {"upAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_upAxisLS), &BSLookAtModifierBoneData_upAxisLS_Attributes},
    {"specifyAxesByColor", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_specifyAxesByColor), &BSLookAtModifierBoneData_specifyAxesByColor_Attributes},
    {"forwardAxisColor", 0, BSLookAtModifierBoneDataAXIS_COLOREnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_forwardAxisColor), &BSLookAtModifierBoneData_forwardAxisColor_Attributes},
    {"upAxisColor", 0, BSLookAtModifierBoneDataAXIS_COLOREnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_INT8, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_upAxisColor), &BSLookAtModifierBoneData_upAxisColor_Attributes},
    {"limitAngleDegrees", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_limitAngleDegrees), &BSLookAtModifierBoneData_limitAngleDegrees_Attributes},
    {"limitAngleDegreesLeft", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_limitAngleDegreesLeft), &BSLookAtModifierBoneData_limitAngleDegreesLeft_Attributes},
    {"limitAngleDegreesRight", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_limitAngleDegreesRight), &BSLookAtModifierBoneData_limitAngleDegreesRight_Attributes},
    {"limitAngleDegreesUp", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_limitAngleDegreesUp), &BSLookAtModifierBoneData_limitAngleDegreesUp_Attributes},
    {"limitAngleDegreesDown", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_limitAngleDegreesDown), &BSLookAtModifierBoneData_limitAngleDegreesDown_Attributes},
    {"onGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_onGain), &BSLookAtModifierBoneData_onGain_Attributes},
    {"offGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_offGain), &BSLookAtModifierBoneData_offGain_Attributes},
    {"onLeadIn", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_onLeadIn), &BSLookAtModifierBoneData_onLeadIn_Attributes},
    {"offLeadIn", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_offLeadIn), &BSLookAtModifierBoneData_offLeadIn_Attributes},
    {"rotateAboutAxes", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_rotateAboutAxes), &BSLookAtModifierBoneData_rotateAboutAxes_Attributes},
    {"enabled", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_enabled), &BSLookAtModifierBoneData_enabled_Attributes},
    {"drawDebugInfo", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLookAtModifierBoneData, m_drawDebugInfo), &BSLookAtModifierBoneData_drawDebugInfo_Attributes},
    {"axisFwdLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_axisFwdLS), 0},
    {"axisUpLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_axisUpLS), 0},
    {"axisSideLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_axisSideLS), 0},
    {"currentFwdAxisLS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentFwdAxisLS), 0},
    {"currentRotMS", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentRotMS), 0},
    {"currentGain", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentGain), 0},
    {"defaultRefTransformMS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_defaultRefTransformMS), 0},
    {"defaultRefTransformLS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_defaultRefTransformLS), 0},
    {"defaultOffsetFwd", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_defaultOffsetFwd), 0},
    {"defaultOffsetVert", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_defaultOffsetVert), 0},
    {"customRefTransformMS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_customRefTransformMS), 0},
    {"customRefTransformLS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_customRefTransformLS), 0},
    {"customOffsetFwd", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_customOffsetFwd), 0},
    {"customOffsetVert", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_customOffsetVert), 0},
    {"currentRefTransformMS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentRefTransformMS), 0},
    {"currentRefTransformLS", 0, 0, hkClassMember::TYPE_QSTRANSFORM, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentRefTransformLS), 0},
    {"currentOffsetFwd", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentOffsetFwd), 0},
    {"currentOffsetVert", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLookAtModifierBoneData, m_currentOffsetVert), 0},
};

namespace {
struct BSLookAtModifierBoneData_DefaultStruct {
    int s_defaultOffsets[36];
    short m_index;
    float m_fwdAxisLS[4];
    float m_upAxisLS[4];
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    signed char m_rotateAboutAxes;
    signed char m_enabled;
};
const BSLookAtModifierBoneData_DefaultStruct BSLookAtModifierBoneData_Default = {
    {
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_index), HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct,
        m_fwdAxisLS), HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_upAxisLS), -2, -1, -1,
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_limitAngleDegrees),
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_limitAngleDegreesLeft),
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_limitAngleDegreesRight),
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_limitAngleDegreesUp),
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_limitAngleDegreesDown),
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_onGain), HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct,
        m_offGain), HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_onLeadIn),
        HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_offLeadIn), HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct,
        m_rotateAboutAxes), HK_OFFSET_OF(BSLookAtModifierBoneData_DefaultStruct, m_enabled), -2, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
    },
    -1,
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    180.0f,
    180.0f,
    180.0f,
    90.0f,
    90.0f,
    0.05f,
    0.05f,
    1.0f,
    1.0f,
    1,
    1,
};
}  // namespace

const hkClass BSLookAtModifierBoneDataClass(
    "BSLookAtModifierBoneData",
    0,
    sizeof(BSLookAtModifierBoneData),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(BSLookAtModifierBoneDataEnums),
    1,
    reinterpret_cast<const hkClassMember *>(BSLookAtModifierBoneDataClass_Members),
    36,
    &BSLookAtModifierBoneData_Default,
    0,
    0,
    2);

const hkClass &BSLookAtModifierBoneData::staticClass() {
    return BSLookAtModifierBoneDataClass;
}

static void finishLoadedObjectBSLookAtModifierBoneData(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSLookAtModifierBoneData(f);
}

static void cleanupLoadedObjectBSLookAtModifierBoneData(void *p) {
    static_cast<BSLookAtModifierBoneData *>(p)->~BSLookAtModifierBoneData();
}

const hkTypeInfo BSLookAtModifierBoneDataTypeInfo(
    "BSLookAtModifierBoneData",
    "!BSLookAtModifierBoneData",
    finishLoadedObjectBSLookAtModifierBoneData,
    cleanupLoadedObjectBSLookAtModifierBoneData,
    0,
    sizeof(BSLookAtModifierBoneData));
