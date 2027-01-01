#include "havok/behavior/custom/modifier/bsdecomposevector/bsdecomposevectormodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSDecomposeVectorModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSDecomposeVectorModifierTypeInfo;

static const hkDescriptionAttribute BSDecomposeVectorModifier_vector_hkDescription = {"The vector being decomposed."};
static const hkInternalCustomAttributes::Attribute BSDecomposeVectorModifier_vector_AttributesList[] = {
    {"hk.Description", &BSDecomposeVectorModifier_vector_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDecomposeVectorModifier_vector_Attributes = {BSDecomposeVectorModifier_vector_AttributesList, 1};

static const hkbRoleAttribute BSDecomposeVectorModifier_x_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDecomposeVectorModifier_x_hkDescription = {"The x component of the vector being decomposed."};
static const hkInternalCustomAttributes::Attribute BSDecomposeVectorModifier_x_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDecomposeVectorModifier_x_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDecomposeVectorModifier_x_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDecomposeVectorModifier_x_Attributes = {BSDecomposeVectorModifier_x_AttributesList, 2};

static const hkbRoleAttribute BSDecomposeVectorModifier_y_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDecomposeVectorModifier_y_hkDescription = {"The y component of the vector being decomposed."};
static const hkInternalCustomAttributes::Attribute BSDecomposeVectorModifier_y_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDecomposeVectorModifier_y_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDecomposeVectorModifier_y_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDecomposeVectorModifier_y_Attributes = {BSDecomposeVectorModifier_y_AttributesList, 2};

static const hkbRoleAttribute BSDecomposeVectorModifier_z_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDecomposeVectorModifier_z_hkDescription = {"The z component of the vector being decomposed."};
static const hkInternalCustomAttributes::Attribute BSDecomposeVectorModifier_z_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDecomposeVectorModifier_z_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDecomposeVectorModifier_z_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDecomposeVectorModifier_z_Attributes = {BSDecomposeVectorModifier_z_AttributesList, 2};

static const hkbRoleAttribute BSDecomposeVectorModifier_w_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSDecomposeVectorModifier_w_hkDescription = {"The w component of the vector being decomposed."};
static const hkInternalCustomAttributes::Attribute BSDecomposeVectorModifier_w_AttributesList[] = {
    {"hkb.RoleAttribute", &BSDecomposeVectorModifier_w_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSDecomposeVectorModifier_w_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSDecomposeVectorModifier_w_Attributes = {BSDecomposeVectorModifier_w_AttributesList, 2};

static const hkInternalClassMember BSDecomposeVectorModifierClass_Members[] = {
    {"vector", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDecomposeVectorModifier, m_vector), &BSDecomposeVectorModifier_vector_Attributes},
    {"x", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDecomposeVectorModifier, m_x), &BSDecomposeVectorModifier_x_Attributes},
    {"y", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDecomposeVectorModifier, m_y), &BSDecomposeVectorModifier_y_Attributes},
    {"z", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDecomposeVectorModifier, m_z), &BSDecomposeVectorModifier_z_Attributes},
    {"w", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSDecomposeVectorModifier, m_w), &BSDecomposeVectorModifier_w_Attributes},
};

namespace {
struct BSDecomposeVectorModifier_DefaultStruct {
    int s_defaultOffsets[5];
    float m_vector[4];
};
const BSDecomposeVectorModifier_DefaultStruct BSDecomposeVectorModifier_Default = {
    {HK_OFFSET_OF(BSDecomposeVectorModifier_DefaultStruct, m_vector), -2, -2, -2, -2},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass BSDecomposeVectorModifierClass(
    "BSDecomposeVectorModifier",
    &hkbModifierClass,
    sizeof(BSDecomposeVectorModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSDecomposeVectorModifierClass_Members),
    5,
    &BSDecomposeVectorModifier_Default,
    0,
    0,
    0);

const hkClass &BSDecomposeVectorModifier::staticClass() {
    return BSDecomposeVectorModifierClass;
}

static void finishLoadedObjectBSDecomposeVectorModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSDecomposeVectorModifier(f);
}

static void cleanupLoadedObjectBSDecomposeVectorModifier(void *p) {
    static_cast<BSDecomposeVectorModifier *>(p)->~BSDecomposeVectorModifier();
}

static const void *getVtableBSDecomposeVectorModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSDecomposeVectorModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSDecomposeVectorModifier(f);
    return u.pointer;
}

const hkTypeInfo BSDecomposeVectorModifierTypeInfo(
    "BSDecomposeVectorModifier",
    "!BSDecomposeVectorModifier",
    finishLoadedObjectBSDecomposeVectorModifier,
    cleanupLoadedObjectBSDecomposeVectorModifier,
    getVtableBSDecomposeVectorModifier(),
    sizeof(BSDecomposeVectorModifier));
