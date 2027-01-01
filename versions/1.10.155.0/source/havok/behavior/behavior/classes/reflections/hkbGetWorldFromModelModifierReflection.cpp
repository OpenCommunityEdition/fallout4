#include "havok/behavior/behavior/modifier/getworldfrommodel/hkbgetworldfrommodelmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/attributes/hkbattributes.h"

extern const hkClass hkbGetWorldFromModelModifierClass;
extern const hkClass hkbRoleAttributeClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbGetWorldFromModelModifierTypeInfo;

static const hkbRoleAttribute hkbGetWorldFromModelModifier_translationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(48)};
static const hkDescriptionAttribute hkbGetWorldFromModelModifier_translationOut_hkDescription = {"The current position of world from model."};
static const hkInternalCustomAttributes::Attribute hkbGetWorldFromModelModifier_translationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetWorldFromModelModifier_translationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbGetWorldFromModelModifier_translationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetWorldFromModelModifier_translationOut_Attributes = {hkbGetWorldFromModelModifier_translationOut_AttributesList, 2};

static const hkbRoleAttribute hkbGetWorldFromModelModifier_rotationOut_hkbRoleAttribute = {hkbRoleAttribute::ROLE_DEFAULT, static_cast<hkbRoleAttribute::RoleFlags>(48)};
static const hkDescriptionAttribute hkbGetWorldFromModelModifier_rotationOut_hkDescription = {"The current rotation of world from model."};
static const hkInternalCustomAttributes::Attribute hkbGetWorldFromModelModifier_rotationOut_AttributesList[] = {
    {"hkb.RoleAttribute", &hkbGetWorldFromModelModifier_rotationOut_hkbRoleAttribute, &hkbRoleAttributeClass},
    {"hk.Description", &hkbGetWorldFromModelModifier_rotationOut_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbGetWorldFromModelModifier_rotationOut_Attributes = {hkbGetWorldFromModelModifier_rotationOut_AttributesList, 2};

static const hkInternalClassMember hkbGetWorldFromModelModifierClass_Members[] = {
    {"translationOut", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetWorldFromModelModifier, m_translationOut), &hkbGetWorldFromModelModifier_translationOut_Attributes},
    {"rotationOut", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbGetWorldFromModelModifier, m_rotationOut), &hkbGetWorldFromModelModifier_rotationOut_Attributes},
};

namespace {
struct hkbGetWorldFromModelModifier_DefaultStruct {
    int s_defaultOffsets[2];
    float m_translationOut[4];
    float m_rotationOut[4];
};
const hkbGetWorldFromModelModifier_DefaultStruct hkbGetWorldFromModelModifier_Default = {
    {
        HK_OFFSET_OF(hkbGetWorldFromModelModifier_DefaultStruct, m_translationOut),
        HK_OFFSET_OF(hkbGetWorldFromModelModifier_DefaultStruct, m_rotationOut)
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};
}  // namespace

const hkClass hkbGetWorldFromModelModifierClass(
    "hkbGetWorldFromModelModifier",
    &hkbModifierClass,
    sizeof(hkbGetWorldFromModelModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbGetWorldFromModelModifierClass_Members),
    2,
    &hkbGetWorldFromModelModifier_Default,
    0,
    0,
    0);

const hkClass &hkbGetWorldFromModelModifier::staticClass() {
    return hkbGetWorldFromModelModifierClass;
}

static void finishLoadedObjecthkbGetWorldFromModelModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbGetWorldFromModelModifier(f);
}

static void cleanupLoadedObjecthkbGetWorldFromModelModifier(void *p) {
    static_cast<hkbGetWorldFromModelModifier *>(p)->~hkbGetWorldFromModelModifier();
}

static const void *getVtablehkbGetWorldFromModelModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbGetWorldFromModelModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbGetWorldFromModelModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbGetWorldFromModelModifierTypeInfo(
    "hkbGetWorldFromModelModifier",
    "!hkbGetWorldFromModelModifier",
    finishLoadedObjecthkbGetWorldFromModelModifier,
    cleanupLoadedObjecthkbGetWorldFromModelModifier,
    getVtablehkbGetWorldFromModelModifier(),
    sizeof(hkbGetWorldFromModelModifier));
