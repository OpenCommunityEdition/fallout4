#include "havok/behavior/behavior/modifier/gethandleonbone/hkbgethandleonbonemodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbGetHandleOnBoneModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbHandleClass;
extern const hkClass hkUiAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbGetHandleOnBoneModifierTypeInfo;

static const hkbRoleAttribute hkbGetHandleOnBoneModifier_handleOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(48)};
static const hkDescriptionAttribute hkbGetHandleOnBoneModifier_handleOut_hkDescription = {"The handle that was found on the bone."};
static const hkInternalCustomAttributes::Attribute hkbGetHandleOnBoneModifier_handleOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetHandleOnBoneModifier_handleOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbGetHandleOnBoneModifier_handleOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetHandleOnBoneModifier_handleOut_Attributes = {hkbGetHandleOnBoneModifier_handleOut_AttributesList, 2};

static const hkDescriptionAttribute hkbGetHandleOnBoneModifier_localFrameName_hkDescription = {"The name of the local frame on the bone that we want. If this is null then the output handle will not have a local frame, and will refer directly to a bone or rigid body."};
static const hkInternalCustomAttributes::Attribute hkbGetHandleOnBoneModifier_localFrameName_AttributesList[] = {
    {"hk.Description", &hkbGetHandleOnBoneModifier_localFrameName_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetHandleOnBoneModifier_localFrameName_Attributes = {hkbGetHandleOnBoneModifier_localFrameName_AttributesList, 1};

static const hkbRoleAttribute hkbGetHandleOnBoneModifier_ragdollBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_RAGDOLL};
static const hkUiAttribute hkbGetHandleOnBoneModifier_ragdollBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Referenced Bone Index", "Referenced Ragdoll Bone", "", false, false, false};
static const hkDescriptionAttribute hkbGetHandleOnBoneModifier_ragdollBoneIndex_hkDescription = {"The bone in the ragdoll skeleton that you want a handle to. You should set either this or m_animationBoneIndex, but not both."};
static const hkInternalCustomAttributes::Attribute hkbGetHandleOnBoneModifier_ragdollBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetHandleOnBoneModifier_ragdollBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbGetHandleOnBoneModifier_ragdollBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbGetHandleOnBoneModifier_ragdollBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetHandleOnBoneModifier_ragdollBoneIndex_Attributes = {hkbGetHandleOnBoneModifier_ragdollBoneIndex_AttributesList, 3};

static const hkbRoleAttribute hkbGetHandleOnBoneModifier_animationBoneIndex_hkbRoleAttribute = {hkbRoleAttribute::ROLE_BONE_INDEX, hkbRoleAttribute::FLAG_NONE};
static const hkUiAttribute hkbGetHandleOnBoneModifier_animationBoneIndex_hkUi = {true, true, hkUiAttribute::NONE, "Referenced Bone Index", "Referenced Animation Bone", "", false, false, false};
static const hkDescriptionAttribute hkbGetHandleOnBoneModifier_animationBoneIndex_hkDescription = {"The bone in the animation skeleton that you want a handle to. You should set either this or m_ragdollBoneIndex, but not both."};
static const hkInternalCustomAttributes::Attribute hkbGetHandleOnBoneModifier_animationBoneIndex_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetHandleOnBoneModifier_animationBoneIndex_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Ui", &hkbGetHandleOnBoneModifier_animationBoneIndex_hkUi, &hkUiAttributeClass},
    {"hk.Description", &hkbGetHandleOnBoneModifier_animationBoneIndex_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetHandleOnBoneModifier_animationBoneIndex_Attributes = {hkbGetHandleOnBoneModifier_animationBoneIndex_AttributesList, 3};

static const hkInternalClassMember hkbGetHandleOnBoneModifierClass_Members[] = {
    {"handleOut", &hkbHandleClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbGetHandleOnBoneModifier, m_handleOut), &hkbGetHandleOnBoneModifier_handleOut_Attributes},
    {"localFrameName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetHandleOnBoneModifier, m_localFrameName), &hkbGetHandleOnBoneModifier_localFrameName_Attributes},
    {"ragdollBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetHandleOnBoneModifier, m_ragdollBoneIndex), &hkbGetHandleOnBoneModifier_ragdollBoneIndex_Attributes},
    {"animationBoneIndex", 0, 0, hkClassMember::TYPE_INT16, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetHandleOnBoneModifier, m_animationBoneIndex), &hkbGetHandleOnBoneModifier_animationBoneIndex_Attributes},
};

namespace {
struct hkbGetHandleOnBoneModifier_DefaultStruct {
    int s_defaultOffsets[4];
    short m_ragdollBoneIndex;
    short m_animationBoneIndex;
};
const hkbGetHandleOnBoneModifier_DefaultStruct hkbGetHandleOnBoneModifier_Default = {
    {
        -1, -1, HK_OFFSET_OF(hkbGetHandleOnBoneModifier_DefaultStruct, m_ragdollBoneIndex),
        HK_OFFSET_OF(hkbGetHandleOnBoneModifier_DefaultStruct, m_animationBoneIndex)
    },
    -1,
    -1,
};
}  // namespace

const hkClass hkbGetHandleOnBoneModifierClass(
    "hkbGetHandleOnBoneModifier",
    &hkbModifierClass,
    sizeof(hkbGetHandleOnBoneModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGetHandleOnBoneModifierClass_Members),
    4,
    &hkbGetHandleOnBoneModifier_Default,
    0,
    0,
    0);

const hkClass &hkbGetHandleOnBoneModifier::staticClass() {
    return hkbGetHandleOnBoneModifierClass;
}

static void finishLoadedObjecthkbGetHandleOnBoneModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGetHandleOnBoneModifier(f);
}

static void cleanupLoadedObjecthkbGetHandleOnBoneModifier(void *p) {
    static_cast<hkbGetHandleOnBoneModifier *>(p)->~hkbGetHandleOnBoneModifier();
}

static const void *getVtablehkbGetHandleOnBoneModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGetHandleOnBoneModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGetHandleOnBoneModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbGetHandleOnBoneModifierTypeInfo(
    "hkbGetHandleOnBoneModifier",
    "!hkbGetHandleOnBoneModifier",
    finishLoadedObjecthkbGetHandleOnBoneModifier,
    cleanupLoadedObjecthkbGetHandleOnBoneModifier,
    getVtablehkbGetHandleOnBoneModifier(),
    sizeof(hkbGetHandleOnBoneModifier));
