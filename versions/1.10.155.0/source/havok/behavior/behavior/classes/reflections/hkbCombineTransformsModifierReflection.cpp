#include "havok/behavior/behavior/modifier/combinetransforms/hkbcombinetransformsmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbCombineTransformsModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbCombineTransformsModifierTypeInfo;

static const hkbRoleAttribute hkbCombineTransformsModifier_translationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCombineTransformsModifier_translationOut_hkDescription = {"The position of the combined transform."};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_translationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCombineTransformsModifier_translationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCombineTransformsModifier_translationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_translationOut_Attributes = {hkbCombineTransformsModifier_translationOut_AttributesList, 2};

static const hkbRoleAttribute hkbCombineTransformsModifier_rotationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbCombineTransformsModifier_rotationOut_hkDescription = {"The orientation of the combined transform."};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_rotationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbCombineTransformsModifier_rotationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbCombineTransformsModifier_rotationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_rotationOut_Attributes = {hkbCombineTransformsModifier_rotationOut_AttributesList, 2};

static const hkDescriptionAttribute hkbCombineTransformsModifier_leftTranslation_hkDescription = {"The translation of the left transform to be combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_leftTranslation_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_leftTranslation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_leftTranslation_Attributes = {hkbCombineTransformsModifier_leftTranslation_AttributesList, 1};

static const hkDescriptionAttribute hkbCombineTransformsModifier_leftRotation_hkDescription = {"The rotation of the left transform to be combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_leftRotation_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_leftRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_leftRotation_Attributes = {hkbCombineTransformsModifier_leftRotation_AttributesList, 1};

static const hkDescriptionAttribute hkbCombineTransformsModifier_rightTranslation_hkDescription = {"The translation of the right transform to be combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_rightTranslation_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_rightTranslation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_rightTranslation_Attributes = {hkbCombineTransformsModifier_rightTranslation_AttributesList, 1};

static const hkDescriptionAttribute hkbCombineTransformsModifier_rightRotation_hkDescription = {"The rotation of the right transform to be combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_rightRotation_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_rightRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_rightRotation_Attributes = {hkbCombineTransformsModifier_rightRotation_AttributesList, 1};

static const hkDescriptionAttribute hkbCombineTransformsModifier_invertLeftTransform_hkDescription = {"The left transform is inverted before the transforms are combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_invertLeftTransform_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_invertLeftTransform_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_invertLeftTransform_Attributes = {hkbCombineTransformsModifier_invertLeftTransform_AttributesList, 1};

static const hkDescriptionAttribute hkbCombineTransformsModifier_invertRightTransform_hkDescription = {"The right transform is inverted before the transforms are combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_invertRightTransform_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_invertRightTransform_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_invertRightTransform_Attributes = {hkbCombineTransformsModifier_invertRightTransform_AttributesList, 1};

static const hkDescriptionAttribute hkbCombineTransformsModifier_invertResult_hkDescription = {"The resulting transform is inverted after the transforms are combined"};
static const hkInternalCustomAttributes::Attribute hkbCombineTransformsModifier_invertResult_AttributesList[] = {
    {"hk.Description", &hkbCombineTransformsModifier_invertResult_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbCombineTransformsModifier_invertResult_Attributes = {hkbCombineTransformsModifier_invertResult_AttributesList, 1};

static const hkInternalClassMember hkbCombineTransformsModifierClass_Members[] = {
    {"translationOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_translationOut), &hkbCombineTransformsModifier_translationOut_Attributes},
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_rotationOut), &hkbCombineTransformsModifier_rotationOut_Attributes},
    {"leftTranslation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_leftTranslation), &hkbCombineTransformsModifier_leftTranslation_Attributes},
    {"leftRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_leftRotation), &hkbCombineTransformsModifier_leftRotation_Attributes},
    {"rightTranslation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_rightTranslation), &hkbCombineTransformsModifier_rightTranslation_Attributes},
    {"rightRotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_rightRotation), &hkbCombineTransformsModifier_rightRotation_Attributes},
    {"invertLeftTransform", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_invertLeftTransform), &hkbCombineTransformsModifier_invertLeftTransform_Attributes},
    {"invertRightTransform", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_invertRightTransform), &hkbCombineTransformsModifier_invertRightTransform_Attributes},
    {"invertResult", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbCombineTransformsModifier, m_invertResult), &hkbCombineTransformsModifier_invertResult_Attributes},
};

namespace {
struct hkbCombineTransformsModifier_DefaultStruct {
    int s_defaultOffsets[9];
    float m_translationOut[4];
    float m_rotationOut[4];
    float m_leftTranslation[4];
    float m_leftRotation[4];
    float m_rightTranslation[4];
    float m_rightRotation[4];
};
const hkbCombineTransformsModifier_DefaultStruct hkbCombineTransformsModifier_Default = {
    {
        HK_OFFSET_OF(hkbCombineTransformsModifier_DefaultStruct, m_translationOut),
        HK_OFFSET_OF(hkbCombineTransformsModifier_DefaultStruct, m_rotationOut),
        HK_OFFSET_OF(hkbCombineTransformsModifier_DefaultStruct, m_leftTranslation),
        HK_OFFSET_OF(hkbCombineTransformsModifier_DefaultStruct, m_leftRotation),
        HK_OFFSET_OF(hkbCombineTransformsModifier_DefaultStruct, m_rightTranslation),
        HK_OFFSET_OF(hkbCombineTransformsModifier_DefaultStruct, m_rightRotation), -2, -2, -2
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbCombineTransformsModifierClass(
    "hkbCombineTransformsModifier",
    &hkbModifierClass,
    sizeof(hkbCombineTransformsModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbCombineTransformsModifierClass_Members),
    9,
    &hkbCombineTransformsModifier_Default,
    0,
    0,
    0);

const hkClass &hkbCombineTransformsModifier::staticClass() {
    return hkbCombineTransformsModifierClass;
}

static void finishLoadedObjecthkbCombineTransformsModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbCombineTransformsModifier(f);
}

static void cleanupLoadedObjecthkbCombineTransformsModifier(void *p) {
    static_cast<hkbCombineTransformsModifier *>(p)->~hkbCombineTransformsModifier();
}

static const void *getVtablehkbCombineTransformsModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbCombineTransformsModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbCombineTransformsModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbCombineTransformsModifierTypeInfo(
    "hkbCombineTransformsModifier",
    "!hkbCombineTransformsModifier",
    finishLoadedObjecthkbCombineTransformsModifier,
    cleanupLoadedObjecthkbCombineTransformsModifier,
    getVtablehkbCombineTransformsModifier(),
    sizeof(hkbCombineTransformsModifier));
