#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bslimbcycle/bslimbcycle.h"

extern const hkClass BSLimbCycleModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbBoneIndexArrayClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSLimbCycleModifierTypeInfo;

static const hkbRoleAttribute BSLimbCycleModifier_limbBoneIndexA_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, hkbRoleAttribute::FLAG_NOT_VARIABLE};
static const hkDescriptionAttribute BSLimbCycleModifier_limbBoneIndexA_hkDescription = {"Array of indices to the limb bone chains."};
static const hkInternalCustomAttributes::Attribute BSLimbCycleModifier_limbBoneIndexA_AttributesList[] = {
    {"hkb.RoleAttribute", &BSLimbCycleModifier_limbBoneIndexA_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSLimbCycleModifier_limbBoneIndexA_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbCycleModifier_limbBoneIndexA_Attributes = {BSLimbCycleModifier_limbBoneIndexA_AttributesList, 2};

static const hkDescriptionAttribute BSLimbCycleModifier_EventCycleLeft_hkDescription = {"This event will make the limbs cycle left."};
static const hkInternalCustomAttributes::Attribute BSLimbCycleModifier_EventCycleLeft_AttributesList[] = {
    {"hk.Description", &BSLimbCycleModifier_EventCycleLeft_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbCycleModifier_EventCycleLeft_Attributes = {BSLimbCycleModifier_EventCycleLeft_AttributesList, 1};

static const hkDescriptionAttribute BSLimbCycleModifier_EventCycleRight_hkDescription = {"This event will make the limbs cycle right."};
static const hkInternalCustomAttributes::Attribute BSLimbCycleModifier_EventCycleRight_AttributesList[] = {
    {"hk.Description", &BSLimbCycleModifier_EventCycleRight_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbCycleModifier_EventCycleRight_Attributes = {BSLimbCycleModifier_EventCycleRight_AttributesList, 1};

static const hkDescriptionAttribute BSLimbCycleModifier_EventCycleReset_hkDescription = {"This event will make the limbs reset."};
static const hkInternalCustomAttributes::Attribute BSLimbCycleModifier_EventCycleReset_AttributesList[] = {
    {"hk.Description", &BSLimbCycleModifier_EventCycleReset_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSLimbCycleModifier_EventCycleReset_Attributes = {BSLimbCycleModifier_EventCycleReset_AttributesList, 1};

static const hkInternalClassMember BSLimbCycleModifierClass_Members[] = {
    {"limbBoneIndexA", &hkbBoneIndexArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSLimbCycleModifier, m_limbBoneIndexA), &BSLimbCycleModifier_limbBoneIndexA_Attributes},
    {"EventCycleLeft", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbCycleModifier, m_EventCycleLeft), &BSLimbCycleModifier_EventCycleLeft_Attributes},
    {"EventCycleRight", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbCycleModifier, m_EventCycleRight), &BSLimbCycleModifier_EventCycleRight_Attributes},
    {"EventCycleReset", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSLimbCycleModifier, m_EventCycleReset), &BSLimbCycleModifier_EventCycleReset_Attributes},
    {"boneChainIndexA", 0, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLimbCycleModifier, m_boneChainIndexA), 0},
    {"iFrontIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSLimbCycleModifier, m_iFrontIndex), 0},
};

const hkClass BSLimbCycleModifierClass(
    "BSLimbCycleModifier",
    &hkbModifierClass,
    sizeof(BSLimbCycleModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSLimbCycleModifierClass_Members),
    6,
    0,
    0,
    0,
    0);

const hkClass &BSLimbCycleModifier::staticClass() {
    return BSLimbCycleModifierClass;
}

static void finishLoadedObjectBSLimbCycleModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSLimbCycleModifier(f);
}

static void cleanupLoadedObjectBSLimbCycleModifier(void *p) {
    static_cast<BSLimbCycleModifier *>(p)->~BSLimbCycleModifier();
}

static const void *getVtableBSLimbCycleModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSLimbCycleModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSLimbCycleModifier(f);
    return u.pointer;
}

const hkTypeInfo BSLimbCycleModifierTypeInfo(
    "BSLimbCycleModifier",
    "!BSLimbCycleModifier",
    finishLoadedObjectBSLimbCycleModifier,
    cleanupLoadedObjectBSLimbCycleModifier,
    getVtableBSLimbCycleModifier(),
    sizeof(BSLimbCycleModifier));
