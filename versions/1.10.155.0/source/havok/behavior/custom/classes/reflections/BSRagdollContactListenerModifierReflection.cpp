#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsragdollcontactlistenermodifier.h"

extern const hkClass BSRagdollContactListenerModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbEventPropertyClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkbBoneIndexArrayClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo BSRagdollContactListenerModifierTypeInfo;

static const hkDescriptionAttribute BSRagdollContactListenerModifier_contactEvent_hkDescription = {"The event to send when the ragdoll collides with it's environment."};
static const hkInternalCustomAttributes::Attribute BSRagdollContactListenerModifier_contactEvent_AttributesList[] = {
    {"hk.Description", &BSRagdollContactListenerModifier_contactEvent_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRagdollContactListenerModifier_contactEvent_Attributes = {BSRagdollContactListenerModifier_contactEvent_AttributesList, 1};

static const hkbRoleAttribute BSRagdollContactListenerModifier_bones_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(5)};
static const hkDescriptionAttribute BSRagdollContactListenerModifier_bones_hkDescription = {"The rigid bodies to watch for collision in the ragdoll."};
static const hkInternalCustomAttributes::Attribute BSRagdollContactListenerModifier_bones_AttributesList[] = {
    {"hkb.RoleAttribute", &BSRagdollContactListenerModifier_bones_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &BSRagdollContactListenerModifier_bones_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes BSRagdollContactListenerModifier_bones_Attributes = {BSRagdollContactListenerModifier_bones_AttributesList, 2};

static const hkInternalClassMember BSRagdollContactListenerModifierClass_Members[] = {
    {"contactEvent", &hkbEventPropertyClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(BSRagdollContactListenerModifier, m_contactEvent), &BSRagdollContactListenerModifier_contactEvent_Attributes},
    {"bones", &hkbBoneIndexArrayClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(BSRagdollContactListenerModifier, m_bones), &BSRagdollContactListenerModifier_bones_Attributes},
    {"throwEvent", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(BSRagdollContactListenerModifier, m_throwEvent), 0},
};

const hkClass BSRagdollContactListenerModifierClass(
    "BSRagdollContactListenerModifier",
    &hkbModifierClass,
    sizeof(BSRagdollContactListenerModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(BSRagdollContactListenerModifierClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &BSRagdollContactListenerModifier::staticClass() {
    return BSRagdollContactListenerModifierClass;
}

static void finishLoadedObjectBSRagdollContactListenerModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) BSRagdollContactListenerModifier(f);
}

static void cleanupLoadedObjectBSRagdollContactListenerModifier(void *p) {
    static_cast<BSRagdollContactListenerModifier *>(p)->~BSRagdollContactListenerModifier();
}

static const void *getVtableBSRagdollContactListenerModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(BSRagdollContactListenerModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) BSRagdollContactListenerModifier(f);
    return u.pointer;
}

const hkTypeInfo BSRagdollContactListenerModifierTypeInfo(
    "BSRagdollContactListenerModifier",
    "!BSRagdollContactListenerModifier",
    finishLoadedObjectBSRagdollContactListenerModifier,
    cleanupLoadedObjectBSRagdollContactListenerModifier,
    getVtableBSRagdollContactListenerModifier(),
    sizeof(BSRagdollContactListenerModifier));
