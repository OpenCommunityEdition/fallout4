#include "havok/behavior/custom/modifier/bsisactive/bsisactivemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSIsActiveModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSIsActiveModifierTypeInfo;

static const hkbRoleAttribute BSIsActiveModifier_bIsActive0_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSIsActiveModifier_bIsActive0_hkDescription = {"Bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bIsActive0_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bIsActive0_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bIsActive0_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bIsActive0_Attributes = {BSIsActiveModifier_bIsActive0_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bInvertActive0_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSIsActiveModifier_bInvertActive0_hkDescription = {"Bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bInvertActive0_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bInvertActive0_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bInvertActive0_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bInvertActive0_Attributes = {BSIsActiveModifier_bInvertActive0_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bIsActive1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSIsActiveModifier_bIsActive1_hkDescription = {"A second bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bIsActive1_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bIsActive1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bIsActive1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bIsActive1_Attributes = {BSIsActiveModifier_bIsActive1_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bInvertActive1_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSIsActiveModifier_bInvertActive1_hkDescription = {"Bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bInvertActive1_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bInvertActive1_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bInvertActive1_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bInvertActive1_Attributes = {BSIsActiveModifier_bInvertActive1_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bIsActive2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSIsActiveModifier_bIsActive2_hkDescription = {"A third bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bIsActive2_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bIsActive2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bIsActive2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bIsActive2_Attributes = {BSIsActiveModifier_bIsActive2_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bInvertActive2_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSIsActiveModifier_bInvertActive2_hkDescription = {"Bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bInvertActive2_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bInvertActive2_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bInvertActive2_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bInvertActive2_Attributes = {BSIsActiveModifier_bInvertActive2_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bIsActive3_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSIsActiveModifier_bIsActive3_hkDescription = {"A fourth bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bIsActive3_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bIsActive3_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bIsActive3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bIsActive3_Attributes = {BSIsActiveModifier_bIsActive3_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bInvertActive3_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSIsActiveModifier_bInvertActive3_hkDescription = {"Bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bInvertActive3_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bInvertActive3_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bInvertActive3_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bInvertActive3_Attributes = {BSIsActiveModifier_bInvertActive3_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bIsActive4_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSIsActiveModifier_bIsActive4_hkDescription = {"A fifth bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bIsActive4_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bIsActive4_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bIsActive4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bIsActive4_Attributes = {BSIsActiveModifier_bIsActive4_AttributesList, 2};

static const hkbRoleAttribute BSIsActiveModifier_bInvertActive4_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSIsActiveModifier_bInvertActive4_hkDescription = {"Bool to determine if this node is active."};
static const hkInternalCustomAttributes::Attribute BSIsActiveModifier_bInvertActive4_AttributesList[] = {
    {"hkb.RoleAttribute", &BSIsActiveModifier_bInvertActive4_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSIsActiveModifier_bInvertActive4_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSIsActiveModifier_bInvertActive4_Attributes = {BSIsActiveModifier_bInvertActive4_AttributesList, 2};

static const hkInternalClassMember BSIsActiveModifierClass_Members[] = {
    {"bIsActive0", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bIsActive0), &BSIsActiveModifier_bIsActive0_Attributes},
    {"bInvertActive0", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bInvertActive0), &BSIsActiveModifier_bInvertActive0_Attributes},
    {"bIsActive1", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bIsActive1), &BSIsActiveModifier_bIsActive1_Attributes},
    {"bInvertActive1", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bInvertActive1), &BSIsActiveModifier_bInvertActive1_Attributes},
    {"bIsActive2", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bIsActive2), &BSIsActiveModifier_bIsActive2_Attributes},
    {"bInvertActive2", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bInvertActive2), &BSIsActiveModifier_bInvertActive2_Attributes},
    {"bIsActive3", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bIsActive3), &BSIsActiveModifier_bIsActive3_Attributes},
    {"bInvertActive3", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bInvertActive3), &BSIsActiveModifier_bInvertActive3_Attributes},
    {"bIsActive4", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bIsActive4), &BSIsActiveModifier_bIsActive4_Attributes},
    {"bInvertActive4", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSIsActiveModifier, m_bInvertActive4), &BSIsActiveModifier_bInvertActive4_Attributes},
};

namespace {
struct BSIsActiveModifier_DefaultStruct {
    int s_defaultOffsets[10];
};
const BSIsActiveModifier_DefaultStruct BSIsActiveModifier_Default = {
    {-2, -2, -2, -2, -2, -2, -2, -2, -2, -2},
};
}  // namespace

const hkClass BSIsActiveModifierClass(
    "BSIsActiveModifier",
    &hkbModifierClass,
    sizeof(BSIsActiveModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSIsActiveModifierClass_Members),
    10,
    &BSIsActiveModifier_Default,
    0,
    0,
    1);

const hkClass &BSIsActiveModifier::staticClass() {
    return BSIsActiveModifierClass;
}

static void finishLoadedObjectBSIsActiveModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSIsActiveModifier(f);
}

static void cleanupLoadedObjectBSIsActiveModifier(void *p) {
    static_cast<BSIsActiveModifier *>(p)->~BSIsActiveModifier();
}

static const void *getVtableBSIsActiveModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSIsActiveModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSIsActiveModifier(f);
    return u.pointer;
}

const hkTypeInfo BSIsActiveModifierTypeInfo(
    "BSIsActiveModifier",
    "!BSIsActiveModifier",
    finishLoadedObjectBSIsActiveModifier,
    cleanupLoadedObjectBSIsActiveModifier,
    getVtableBSIsActiveModifier(),
    sizeof(BSIsActiveModifier));
