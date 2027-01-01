#include "havok/behavior/behavior/modifier/transformvector/hkbtransformvectormodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbTransformVectorModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbTransformVectorModifierTypeInfo;

static const hkDescriptionAttribute hkbTransformVectorModifier_rotation_hkDescription = {"The rotational part of the transform to apply."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_rotation_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_rotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_rotation_Attributes = {hkbTransformVectorModifier_rotation_AttributesList, 1};

static const hkDescriptionAttribute hkbTransformVectorModifier_translation_hkDescription = {"The translational part of the transform to apply."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_translation_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_translation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_translation_Attributes = {hkbTransformVectorModifier_translation_AttributesList, 1};

static const hkDescriptionAttribute hkbTransformVectorModifier_vectorIn_hkDescription = {"The vector to be transformed."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_vectorIn_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_vectorIn_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_vectorIn_Attributes = {hkbTransformVectorModifier_vectorIn_AttributesList, 1};

static const hkbRoleAttribute hkbTransformVectorModifier_vectorOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute hkbTransformVectorModifier_vectorOut_hkDescription = {"The transformed vector."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_vectorOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbTransformVectorModifier_vectorOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbTransformVectorModifier_vectorOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_vectorOut_Attributes = {hkbTransformVectorModifier_vectorOut_AttributesList, 2};

static const hkDescriptionAttribute hkbTransformVectorModifier_rotateOnly_hkDescription = {"Just rotate the vector, don't transform it as a point."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_rotateOnly_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_rotateOnly_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_rotateOnly_Attributes = {hkbTransformVectorModifier_rotateOnly_AttributesList, 1};

static const hkDescriptionAttribute hkbTransformVectorModifier_inverse_hkDescription = {"Apply the inverse of the transformation."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_inverse_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_inverse_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_inverse_Attributes = {hkbTransformVectorModifier_inverse_AttributesList, 1};

static const hkDescriptionAttribute hkbTransformVectorModifier_computeOnActivate_hkDescription = {"Do the transform when the modifier is activated."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_computeOnActivate_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_computeOnActivate_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_computeOnActivate_Attributes = {hkbTransformVectorModifier_computeOnActivate_AttributesList, 1};

static const hkDescriptionAttribute hkbTransformVectorModifier_computeOnModify_hkDescription = {"Do the transform every time that modify is called."};
static const hkInternalCustomAttributes::Attribute hkbTransformVectorModifier_computeOnModify_AttributesList[] = {
    {"hk.Description", &hkbTransformVectorModifier_computeOnModify_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbTransformVectorModifier_computeOnModify_Attributes = {hkbTransformVectorModifier_computeOnModify_AttributesList, 1};

static const hkInternalClassMember hkbTransformVectorModifierClass_Members[] = {
    {"rotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_rotation), &hkbTransformVectorModifier_rotation_Attributes},
    {"translation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_translation), &hkbTransformVectorModifier_translation_Attributes},
    {"vectorIn", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_vectorIn), &hkbTransformVectorModifier_vectorIn_Attributes},
    {"vectorOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_vectorOut), &hkbTransformVectorModifier_vectorOut_Attributes},
    {"rotateOnly", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_rotateOnly), &hkbTransformVectorModifier_rotateOnly_Attributes},
    {"inverse", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_inverse), &hkbTransformVectorModifier_inverse_Attributes},
    {"computeOnActivate", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_computeOnActivate), &hkbTransformVectorModifier_computeOnActivate_Attributes},
    {"computeOnModify", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbTransformVectorModifier, m_computeOnModify), &hkbTransformVectorModifier_computeOnModify_Attributes},
};

namespace {
struct hkbTransformVectorModifier_DefaultStruct {
    int s_defaultOffsets[8];
    float m_rotation[4];
    signed char m_computeOnActivate;
};
const hkbTransformVectorModifier_DefaultStruct hkbTransformVectorModifier_Default = {
    {
        HK_OFFSET_OF(hkbTransformVectorModifier_DefaultStruct, m_rotation), -1, -1, -1, -1, -1,
        HK_OFFSET_OF(hkbTransformVectorModifier_DefaultStruct, m_computeOnActivate), -1
    },
    {0.0f, 0.0f, 0.0f, 1.0f},
    1,
};
}  // namespace

const hkClass hkbTransformVectorModifierClass(
    "hkbTransformVectorModifier",
    &hkbModifierClass,
    sizeof(hkbTransformVectorModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbTransformVectorModifierClass_Members),
    8,
    &hkbTransformVectorModifier_Default,
    0,
    0,
    0);

const hkClass &hkbTransformVectorModifier::staticClass() {
    return hkbTransformVectorModifierClass;
}

static void finishLoadedObjecthkbTransformVectorModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbTransformVectorModifier(f);
}

static void cleanupLoadedObjecthkbTransformVectorModifier(void *p) {
    static_cast<hkbTransformVectorModifier *>(p)->~hkbTransformVectorModifier();
}

static const void *getVtablehkbTransformVectorModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbTransformVectorModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbTransformVectorModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbTransformVectorModifierTypeInfo(
    "hkbTransformVectorModifier",
    "!hkbTransformVectorModifier",
    finishLoadedObjecthkbTransformVectorModifier,
    cleanupLoadedObjecthkbTransformVectorModifier,
    getVtablehkbTransformVectorModifier(),
    sizeof(hkbTransformVectorModifier));
