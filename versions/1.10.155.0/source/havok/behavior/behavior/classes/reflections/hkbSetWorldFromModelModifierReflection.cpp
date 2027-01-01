#include "havok/behavior/behavior/modifier/setworldfrommodel/hkbsetworldfrommodelmodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbSetWorldFromModelModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbSetWorldFromModelModifierTypeInfo;

static const hkDescriptionAttribute hkbSetWorldFromModelModifier_translation_hkDescription = {"If m_setTranslation is true, the position of the character will be set to this."};
static const hkInternalCustomAttributes::Attribute hkbSetWorldFromModelModifier_translation_AttributesList[] = {
    {"hk.Description", &hkbSetWorldFromModelModifier_translation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSetWorldFromModelModifier_translation_Attributes = {hkbSetWorldFromModelModifier_translation_AttributesList, 1};

static const hkDescriptionAttribute hkbSetWorldFromModelModifier_rotation_hkDescription = {"If m_setRotation is true, the rotation of the character will be set to this."};
static const hkInternalCustomAttributes::Attribute hkbSetWorldFromModelModifier_rotation_AttributesList[] = {
    {"hk.Description", &hkbSetWorldFromModelModifier_rotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSetWorldFromModelModifier_rotation_Attributes = {hkbSetWorldFromModelModifier_rotation_AttributesList, 1};

static const hkDescriptionAttribute hkbSetWorldFromModelModifier_setTranslation_hkDescription = {"Set this to true to set the character's position to m_translation."};
static const hkInternalCustomAttributes::Attribute hkbSetWorldFromModelModifier_setTranslation_AttributesList[] = {
    {"hk.Description", &hkbSetWorldFromModelModifier_setTranslation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSetWorldFromModelModifier_setTranslation_Attributes = {hkbSetWorldFromModelModifier_setTranslation_AttributesList, 1};

static const hkDescriptionAttribute hkbSetWorldFromModelModifier_setRotation_hkDescription = {"Set this to true to set the character's rotation to m_rotation."};
static const hkInternalCustomAttributes::Attribute hkbSetWorldFromModelModifier_setRotation_AttributesList[] = {
    {"hk.Description", &hkbSetWorldFromModelModifier_setRotation_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbSetWorldFromModelModifier_setRotation_Attributes = {hkbSetWorldFromModelModifier_setRotation_AttributesList, 1};

static const hkInternalClassMember hkbSetWorldFromModelModifierClass_Members[] = {
    {"translation", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWorldFromModelModifier, m_translation), &hkbSetWorldFromModelModifier_translation_Attributes},
    {"rotation", 0, 0, hkClassMember::TYPE_QUATERNION, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWorldFromModelModifier, m_rotation), &hkbSetWorldFromModelModifier_rotation_Attributes},
    {"setTranslation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWorldFromModelModifier, m_setTranslation), &hkbSetWorldFromModelModifier_setTranslation_Attributes},
    {"setRotation", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbSetWorldFromModelModifier, m_setRotation), &hkbSetWorldFromModelModifier_setRotation_Attributes},
};

namespace {
struct hkbSetWorldFromModelModifier_DefaultStruct {
    int s_defaultOffsets[4];
    float m_translation[4];
    float m_rotation[4];
    signed char m_setTranslation;
    signed char m_setRotation;
};
const hkbSetWorldFromModelModifier_DefaultStruct hkbSetWorldFromModelModifier_Default = {
    {
        HK_OFFSET_OF(hkbSetWorldFromModelModifier_DefaultStruct, m_translation),
        HK_OFFSET_OF(hkbSetWorldFromModelModifier_DefaultStruct, m_rotation),
        HK_OFFSET_OF(hkbSetWorldFromModelModifier_DefaultStruct, m_setTranslation),
        HK_OFFSET_OF(hkbSetWorldFromModelModifier_DefaultStruct, m_setRotation)
    },
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
    1,
    1,
};
}  // namespace

const hkClass hkbSetWorldFromModelModifierClass(
    "hkbSetWorldFromModelModifier",
    &hkbModifierClass,
    sizeof(hkbSetWorldFromModelModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbSetWorldFromModelModifierClass_Members),
    4,
    &hkbSetWorldFromModelModifier_Default,
    0,
    0,
    0);

const hkClass &hkbSetWorldFromModelModifier::staticClass() {
    return hkbSetWorldFromModelModifierClass;
}

static void finishLoadedObjecthkbSetWorldFromModelModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbSetWorldFromModelModifier(f);
}

static void cleanupLoadedObjecthkbSetWorldFromModelModifier(void *p) {
    static_cast<hkbSetWorldFromModelModifier *>(p)->~hkbSetWorldFromModelModifier();
}

static const void *getVtablehkbSetWorldFromModelModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbSetWorldFromModelModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbSetWorldFromModelModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbSetWorldFromModelModifierTypeInfo(
    "hkbSetWorldFromModelModifier",
    "!hkbSetWorldFromModelModifier",
    finishLoadedObjecthkbSetWorldFromModelModifier,
    cleanupLoadedObjecthkbSetWorldFromModelModifier,
    getVtablehkbSetWorldFromModelModifier(),
    sizeof(hkbSetWorldFromModelModifier));
