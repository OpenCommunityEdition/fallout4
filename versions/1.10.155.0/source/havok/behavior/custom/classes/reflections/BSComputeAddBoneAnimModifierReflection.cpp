#include "havok/behavior/custom/modifier/bscomputeaddboneanim/bscomputeaddboneanimmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass BSComputeAddBoneAnimModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSComputeAddBoneAnimModifierTypeInfo;

static const hkbRoleAttribute BSComputeAddBoneAnimModifier_boneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkDescriptionAttribute BSComputeAddBoneAnimModifier_boneIndex_hkDescription = {"The bone index."};
static const hkInternalCustomAttributes::Attribute BSComputeAddBoneAnimModifier_boneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &BSComputeAddBoneAnimModifier_boneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSComputeAddBoneAnimModifier_boneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSComputeAddBoneAnimModifier_boneIndex_Attributes = {BSComputeAddBoneAnimModifier_boneIndex_AttributesList, 2};

static const hkbRoleAttribute BSComputeAddBoneAnimModifier_translationLSOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSComputeAddBoneAnimModifier_translationLSOut_hkDescription = {"The world space position from which the distance is calculated."};
static const hkInternalCustomAttributes::Attribute BSComputeAddBoneAnimModifier_translationLSOut_AttributesList[] = {
    {"hkb.RoleAttribute", &BSComputeAddBoneAnimModifier_translationLSOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSComputeAddBoneAnimModifier_translationLSOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSComputeAddBoneAnimModifier_translationLSOut_Attributes = {BSComputeAddBoneAnimModifier_translationLSOut_AttributesList, 2};

static const hkbRoleAttribute BSComputeAddBoneAnimModifier_rotationLSOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSComputeAddBoneAnimModifier_rotationLSOut_hkDescription = {"The rotational part of the transform to apply."};
static const hkInternalCustomAttributes::Attribute BSComputeAddBoneAnimModifier_rotationLSOut_AttributesList[] = {
    {"hkb.RoleAttribute", &BSComputeAddBoneAnimModifier_rotationLSOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSComputeAddBoneAnimModifier_rotationLSOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSComputeAddBoneAnimModifier_rotationLSOut_Attributes = {BSComputeAddBoneAnimModifier_rotationLSOut_AttributesList, 2};

static const hkbRoleAttribute BSComputeAddBoneAnimModifier_scaleLSOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_OUTPUT};
static const hkDescriptionAttribute BSComputeAddBoneAnimModifier_scaleLSOut_hkDescription = {"The world space position from which the distance is calculated."};
static const hkInternalCustomAttributes::Attribute BSComputeAddBoneAnimModifier_scaleLSOut_AttributesList[] = {
    {"hkb.RoleAttribute", &BSComputeAddBoneAnimModifier_scaleLSOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSComputeAddBoneAnimModifier_scaleLSOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSComputeAddBoneAnimModifier_scaleLSOut_Attributes = {BSComputeAddBoneAnimModifier_scaleLSOut_AttributesList, 2};

const hkInternalClassMember BSComputeAddBoneAnimModifier::Members[] = {
    {"boneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSComputeAddBoneAnimModifier, m_boneIndex), &BSComputeAddBoneAnimModifier_boneIndex_Attributes},
    {"translationLSOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSComputeAddBoneAnimModifier, m_translationLSOut), &BSComputeAddBoneAnimModifier_translationLSOut_Attributes},
    {"rotationLSOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSComputeAddBoneAnimModifier, m_rotationLSOut), &BSComputeAddBoneAnimModifier_rotationLSOut_Attributes},
    {"scaleLSOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSComputeAddBoneAnimModifier, m_scaleLSOut), &BSComputeAddBoneAnimModifier_scaleLSOut_Attributes},
    {"pSkeletonMemory", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSComputeAddBoneAnimModifier, m_pSkeletonMemory), 0},
};

namespace {
struct BSComputeAddBoneAnimModifier_DefaultStruct {
    int s_defaultOffsets[5];
    short m_boneIndex;
    float m_translationLSOut[4];
    float m_rotationLSOut[4];
    float m_scaleLSOut[4];
};
const BSComputeAddBoneAnimModifier_DefaultStruct BSComputeAddBoneAnimModifier_Default = {
    {
        HK_OFFSET_OF(BSComputeAddBoneAnimModifier_DefaultStruct, m_boneIndex),
        HK_OFFSET_OF(BSComputeAddBoneAnimModifier_DefaultStruct, m_translationLSOut),
        HK_OFFSET_OF(BSComputeAddBoneAnimModifier_DefaultStruct, m_rotationLSOut),
        HK_OFFSET_OF(BSComputeAddBoneAnimModifier_DefaultStruct, m_scaleLSOut), -1
    },
    -1,
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 0.0f},
};
}  // namespace

const hkClass BSComputeAddBoneAnimModifierClass(
    "BSComputeAddBoneAnimModifier",
    &hkbModifierClass,
    sizeof(BSComputeAddBoneAnimModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSComputeAddBoneAnimModifier::Members),
    5,
    &BSComputeAddBoneAnimModifier_Default,
    0,
    0,
    1);

const hkClass &BSComputeAddBoneAnimModifier::staticClass() {
    return BSComputeAddBoneAnimModifierClass;
}

static void finishLoadedObjectBSComputeAddBoneAnimModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSComputeAddBoneAnimModifier(f);
}

static void cleanupLoadedObjectBSComputeAddBoneAnimModifier(void *p) {
    static_cast<BSComputeAddBoneAnimModifier *>(p)->~BSComputeAddBoneAnimModifier();
}

static const void *getVtableBSComputeAddBoneAnimModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSComputeAddBoneAnimModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSComputeAddBoneAnimModifier(f);
    return u.pointer;
}

const hkTypeInfo BSComputeAddBoneAnimModifierTypeInfo(
    "BSComputeAddBoneAnimModifier",
    "!BSComputeAddBoneAnimModifier",
    finishLoadedObjectBSComputeAddBoneAnimModifier,
    cleanupLoadedObjectBSComputeAddBoneAnimModifier,
    getVtableBSComputeAddBoneAnimModifier(),
    sizeof(BSComputeAddBoneAnimModifier));
