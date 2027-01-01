#include "havok/behavior/custom/modifier/bsassignvariables/bsassignvariablesmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSAssignVariablesModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSAssignVariablesModifierTypeInfo;

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable1_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable1_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable1_Attributes = {BSAssignVariablesModifier_floatVariable1_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue1_hkDescription = {"The float value to set m_floatVariable1 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue1_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue1_Attributes = {BSAssignVariablesModifier_floatValue1_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable2_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable2_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable2_Attributes = {BSAssignVariablesModifier_floatVariable2_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue2_hkDescription = {"The float value to set m_floatVariable2 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue2_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue2_Attributes = {BSAssignVariablesModifier_floatValue2_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable3_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable3_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable3_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable3_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable3_Attributes = {BSAssignVariablesModifier_floatVariable3_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue3_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue3_hkDescription = {"The float value to set m_floatVariable3 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue3_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue3_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue3_Attributes = {BSAssignVariablesModifier_floatValue3_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable4_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable4_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable4_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable4_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable4_Attributes = {BSAssignVariablesModifier_floatVariable4_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue4_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue4_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue4_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue4_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue4_Attributes = {BSAssignVariablesModifier_floatValue4_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable5_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable5_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable5_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable5_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable5_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable5_Attributes = {BSAssignVariablesModifier_floatVariable5_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue5_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue5_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue5_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue5_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue5_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue5_Attributes = {BSAssignVariablesModifier_floatValue5_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable6_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable6_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable6_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable6_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable6_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable6_Attributes = {BSAssignVariablesModifier_floatVariable6_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue6_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue6_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue6_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue6_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue6_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue6_Attributes = {BSAssignVariablesModifier_floatValue6_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable7_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable7_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable7_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable7_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable7_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable7_Attributes = {BSAssignVariablesModifier_floatVariable7_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue7_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue7_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue7_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue7_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue7_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue7_Attributes = {BSAssignVariablesModifier_floatValue7_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable8_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable8_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable8_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable8_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable8_Attributes = {BSAssignVariablesModifier_floatVariable8_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue8_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue8_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue8_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue8_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue8_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue8_Attributes = {BSAssignVariablesModifier_floatValue8_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable9_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable9_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable9_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable9_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable9_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable9_Attributes = {BSAssignVariablesModifier_floatVariable9_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue9_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue9_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue9_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue9_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue9_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue9_Attributes = {BSAssignVariablesModifier_floatValue9_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable10_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable10_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable10_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable10_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable10_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable10_Attributes = {BSAssignVariablesModifier_floatVariable10_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue10_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue10_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue10_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue10_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue10_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue10_Attributes = {BSAssignVariablesModifier_floatValue10_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable11_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable11_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable11_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable11_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable11_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable11_Attributes = {BSAssignVariablesModifier_floatVariable11_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue11_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue11_hkDescription = {"The float value to set m_floatVariable1 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue11_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue11_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue11_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue11_Attributes = {BSAssignVariablesModifier_floatValue11_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable12_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable12_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable12_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable12_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable12_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable12_Attributes = {BSAssignVariablesModifier_floatVariable12_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue12_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue12_hkDescription = {"The float value to set m_floatVariable2 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue12_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue12_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue12_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue12_Attributes = {BSAssignVariablesModifier_floatValue12_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable13_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable13_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable13_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable13_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable13_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable13_Attributes = {BSAssignVariablesModifier_floatVariable13_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue13_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue13_hkDescription = {"The float value to set m_floatVariable3 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue13_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue13_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue13_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue13_Attributes = {BSAssignVariablesModifier_floatValue13_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable14_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable14_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable14_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable14_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable14_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable14_Attributes = {BSAssignVariablesModifier_floatVariable14_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue14_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue14_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue14_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue14_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue14_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue14_Attributes = {BSAssignVariablesModifier_floatValue14_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable15_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable15_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable15_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable15_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable15_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable15_Attributes = {BSAssignVariablesModifier_floatVariable15_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue15_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue15_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue15_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue15_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue15_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue15_Attributes = {BSAssignVariablesModifier_floatValue15_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable16_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable16_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable16_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable16_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable16_Attributes = {BSAssignVariablesModifier_floatVariable16_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue16_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue16_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue16_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue16_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue16_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue16_Attributes = {BSAssignVariablesModifier_floatValue16_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable17_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable17_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable17_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable17_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable17_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable17_Attributes = {BSAssignVariablesModifier_floatVariable17_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue17_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue17_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue17_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue17_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue17_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue17_Attributes = {BSAssignVariablesModifier_floatValue17_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable18_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable18_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable18_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable18_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable18_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable18_Attributes = {BSAssignVariablesModifier_floatVariable18_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue18_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue18_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue18_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue18_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue18_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue18_Attributes = {BSAssignVariablesModifier_floatValue18_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable19_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable19_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable19_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable19_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable19_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable19_Attributes = {BSAssignVariablesModifier_floatVariable19_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue19_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue19_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue19_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue19_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue19_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue19_Attributes = {BSAssignVariablesModifier_floatValue19_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatVariable20_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatVariable20_hkDescription = {"A float variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatVariable20_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatVariable20_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatVariable20_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatVariable20_Attributes = {BSAssignVariablesModifier_floatVariable20_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_floatValue20_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_floatValue20_hkDescription = {"The float value to set m_floatVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_floatValue20_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_floatValue20_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_floatValue20_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_floatValue20_Attributes = {BSAssignVariablesModifier_floatValue20_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intVariable1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_intVariable1_hkDescription = {"An integer variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intVariable1_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intVariable1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intVariable1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intVariable1_Attributes = {BSAssignVariablesModifier_intVariable1_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intValue1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_intValue1_hkDescription = {"The integer value to set m_intVariable1 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intValue1_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intValue1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intValue1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intValue1_Attributes = {BSAssignVariablesModifier_intValue1_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intVariable2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_intVariable2_hkDescription = {"An integer variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intVariable2_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intVariable2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intVariable2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intVariable2_Attributes = {BSAssignVariablesModifier_intVariable2_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intValue2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_intValue2_hkDescription = {"The integer value to set m_intVariable2 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intValue2_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intValue2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intValue2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intValue2_Attributes = {BSAssignVariablesModifier_intValue2_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intVariable3_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_intVariable3_hkDescription = {"An integer variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intVariable3_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intVariable3_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intVariable3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intVariable3_Attributes = {BSAssignVariablesModifier_intVariable3_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intValue3_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_intValue3_hkDescription = {"The integer value to set m_intVariable3 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intValue3_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intValue3_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intValue3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intValue3_Attributes = {BSAssignVariablesModifier_intValue3_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intVariable4_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSAssignVariablesModifier_intVariable4_hkDescription = {"An integer variable to set on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intVariable4_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intVariable4_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intVariable4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intVariable4_Attributes = {BSAssignVariablesModifier_intVariable4_AttributesList, 2};

static const hkbRoleAttribute BSAssignVariablesModifier_intValue4_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSAssignVariablesModifier_intValue4_hkDescription = {"The integer value to set m_intVariable4 to on activate."};
static const hkInternalCustomAttributes::Attribute BSAssignVariablesModifier_intValue4_AttributesList[] = {
    {"hkb.RoleAttribute", &BSAssignVariablesModifier_intValue4_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSAssignVariablesModifier_intValue4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSAssignVariablesModifier_intValue4_Attributes = {BSAssignVariablesModifier_intValue4_AttributesList, 2};

static const hkInternalClassMember BSAssignVariablesModifierClass_Members[] = {
    {"floatVariable1", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable1), &BSAssignVariablesModifier_floatVariable1_Attributes},
    {"floatValue1", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue1), &BSAssignVariablesModifier_floatValue1_Attributes},
    {"floatVariable2", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable2), &BSAssignVariablesModifier_floatVariable2_Attributes},
    {"floatValue2", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue2), &BSAssignVariablesModifier_floatValue2_Attributes},
    {"floatVariable3", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable3), &BSAssignVariablesModifier_floatVariable3_Attributes},
    {"floatValue3", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue3), &BSAssignVariablesModifier_floatValue3_Attributes},
    {"floatVariable4", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable4), &BSAssignVariablesModifier_floatVariable4_Attributes},
    {"floatValue4", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue4), &BSAssignVariablesModifier_floatValue4_Attributes},
    {"floatVariable5", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable5), &BSAssignVariablesModifier_floatVariable5_Attributes},
    {"floatValue5", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue5), &BSAssignVariablesModifier_floatValue5_Attributes},
    {"floatVariable6", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable6), &BSAssignVariablesModifier_floatVariable6_Attributes},
    {"floatValue6", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue6), &BSAssignVariablesModifier_floatValue6_Attributes},
    {"floatVariable7", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable7), &BSAssignVariablesModifier_floatVariable7_Attributes},
    {"floatValue7", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue7), &BSAssignVariablesModifier_floatValue7_Attributes},
    {"floatVariable8", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable8), &BSAssignVariablesModifier_floatVariable8_Attributes},
    {"floatValue8", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue8), &BSAssignVariablesModifier_floatValue8_Attributes},
    {"floatVariable9", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable9), &BSAssignVariablesModifier_floatVariable9_Attributes},
    {"floatValue9", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue9), &BSAssignVariablesModifier_floatValue9_Attributes},
    {"floatVariable10", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable10), &BSAssignVariablesModifier_floatVariable10_Attributes},
    {"floatValue10", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue10), &BSAssignVariablesModifier_floatValue10_Attributes},
    {"floatVariable11", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable11), &BSAssignVariablesModifier_floatVariable11_Attributes},
    {"floatValue11", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue11), &BSAssignVariablesModifier_floatValue11_Attributes},
    {"floatVariable12", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable12), &BSAssignVariablesModifier_floatVariable12_Attributes},
    {"floatValue12", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue12), &BSAssignVariablesModifier_floatValue12_Attributes},
    {"floatVariable13", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable13), &BSAssignVariablesModifier_floatVariable13_Attributes},
    {"floatValue13", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue13), &BSAssignVariablesModifier_floatValue13_Attributes},
    {"floatVariable14", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable14), &BSAssignVariablesModifier_floatVariable14_Attributes},
    {"floatValue14", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue14), &BSAssignVariablesModifier_floatValue14_Attributes},
    {"floatVariable15", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable15), &BSAssignVariablesModifier_floatVariable15_Attributes},
    {"floatValue15", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue15), &BSAssignVariablesModifier_floatValue15_Attributes},
    {"floatVariable16", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable16), &BSAssignVariablesModifier_floatVariable16_Attributes},
    {"floatValue16", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue16), &BSAssignVariablesModifier_floatValue16_Attributes},
    {"floatVariable17", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable17), &BSAssignVariablesModifier_floatVariable17_Attributes},
    {"floatValue17", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue17), &BSAssignVariablesModifier_floatValue17_Attributes},
    {"floatVariable18", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable18), &BSAssignVariablesModifier_floatVariable18_Attributes},
    {"floatValue18", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue18), &BSAssignVariablesModifier_floatValue18_Attributes},
    {"floatVariable19", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable19), &BSAssignVariablesModifier_floatVariable19_Attributes},
    {"floatValue19", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue19), &BSAssignVariablesModifier_floatValue19_Attributes},
    {"floatVariable20", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatVariable20), &BSAssignVariablesModifier_floatVariable20_Attributes},
    {"floatValue20", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_floatValue20), &BSAssignVariablesModifier_floatValue20_Attributes},
    {"intVariable1", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intVariable1), &BSAssignVariablesModifier_intVariable1_Attributes},
    {"intValue1", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intValue1), &BSAssignVariablesModifier_intValue1_Attributes},
    {"intVariable2", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intVariable2), &BSAssignVariablesModifier_intVariable2_Attributes},
    {"intValue2", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intValue2), &BSAssignVariablesModifier_intValue2_Attributes},
    {"intVariable3", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intVariable3), &BSAssignVariablesModifier_intVariable3_Attributes},
    {"intValue3", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intValue3), &BSAssignVariablesModifier_intValue3_Attributes},
    {"intVariable4", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intVariable4), &BSAssignVariablesModifier_intVariable4_Attributes},
    {"intValue4", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSAssignVariablesModifier, m_intValue4), &BSAssignVariablesModifier_intValue4_Attributes},
};

namespace {
struct BSAssignVariablesModifier_DefaultStruct {
    int s_defaultOffsets[48];
};
const BSAssignVariablesModifier_DefaultStruct BSAssignVariablesModifier_Default = {
    {
        -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2,
        -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2, -2
    },
};
}  // namespace

const hkClass BSAssignVariablesModifierClass(
    "BSAssignVariablesModifier",
    &hkbModifierClass,
    sizeof(BSAssignVariablesModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSAssignVariablesModifierClass_Members),
    48,
    &BSAssignVariablesModifier_Default,
    0,
    0,
    1);

const hkClass &BSAssignVariablesModifier::staticClass() {
    return BSAssignVariablesModifierClass;
}

static void finishLoadedObjectBSAssignVariablesModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSAssignVariablesModifier(f);
}

static void cleanupLoadedObjectBSAssignVariablesModifier(void *p) {
    static_cast<BSAssignVariablesModifier *>(p)->~BSAssignVariablesModifier();
}

static const void *getVtableBSAssignVariablesModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSAssignVariablesModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSAssignVariablesModifier(f);
    return u.pointer;
}

const hkTypeInfo BSAssignVariablesModifierTypeInfo(
    "BSAssignVariablesModifier",
    "!BSAssignVariablesModifier",
    finishLoadedObjectBSAssignVariablesModifier,
    cleanupLoadedObjectBSAssignVariablesModifier,
    getVtableBSAssignVariablesModifier(),
    sizeof(BSAssignVariablesModifier));
