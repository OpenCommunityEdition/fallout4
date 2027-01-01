#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/generator/bsboneswitch/bsboneswitchgenerator.h"

extern const hkClass BSBoneSwitchGeneratorClass;
extern const hkClass hkbGeneratorClass;
extern const hkClass BSBoneSwitchGeneratorBoneDataClass;
extern hkbRoleAttribute BSBoneSwitchGenerator_pDefaultGenerator_hkbRoleAttribute;
extern const hkClass hkbRoleAttributeClass;
extern hkDescriptionAttribute BSBoneSwitchGenerator_pDefaultGenerator_hkDescription;
extern const hkClass hkDescriptionAttributeClass;
extern hkbRoleAttribute BSBoneSwitchGenerator_ChildrenA_hkbRoleAttribute;

const hkInternalCustomAttributes::Attribute BSBoneSwitchGenerator_pDefaultGenerator_AttributesList[] = {
    { "hkb.RoleAttribute", &BSBoneSwitchGenerator_pDefaultGenerator_hkbRoleAttribute, &hkbRoleAttributeClass },
    { "hk.Description", &BSBoneSwitchGenerator_pDefaultGenerator_hkDescription, &hkDescriptionAttributeClass },
};

const hkInternalCustomAttributes BSBoneSwitchGenerator_pDefaultGenerator_Attributes =
    { BSBoneSwitchGenerator_pDefaultGenerator_AttributesList, 2 };

const hkInternalCustomAttributes::Attribute BSBoneSwitchGenerator_ChildrenA_AttributesList[] = {
    { "hkb.RoleAttribute", &BSBoneSwitchGenerator_ChildrenA_hkbRoleAttribute, &hkbRoleAttributeClass },
};

const hkInternalCustomAttributes BSBoneSwitchGenerator_ChildrenA_Attributes = { BSBoneSwitchGenerator_ChildrenA_AttributesList, 1 };

const hkInternalClassMember BSBoneSwitchGeneratorClass_Members[] = {
    { "pDefaultGenerator", &hkbGeneratorClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::ALIGN_16, 144,
        &BSBoneSwitchGenerator_pDefaultGenerator_Attributes },
    { "ChildrenA", &BSBoneSwitchGeneratorBoneDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0,
        hkClassMember::FLAGS_NONE, 152, &BSBoneSwitchGenerator_ChildrenA_Attributes },
};

const hkClass BSBoneSwitchGeneratorClass("BSBoneSwitchGenerator", &hkbGeneratorClass, sizeof(BSBoneSwitchGenerator), 0, 0, 0, 0,
    reinterpret_cast<const hkClassMember *>(BSBoneSwitchGeneratorClass_Members), 2, 0, 0, 0, 1);

const hkClass &BSBoneSwitchGenerator::staticClass() {
    return BSBoneSwitchGeneratorClass;
}
