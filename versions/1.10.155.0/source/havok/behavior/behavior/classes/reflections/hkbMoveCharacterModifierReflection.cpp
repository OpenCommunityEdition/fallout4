#include "havok/behavior/behavior/modifier/movecharacter/hkbmovecharactermodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbMoveCharacterModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbMoveCharacterModifierTypeInfo;

static const hkDescriptionAttribute hkbMoveCharacterModifier_offsetPerSecondMS_hkDescription = {"The offset to move the character per second, in model space."};
static const hkInternalCustomAttributes::Attribute hkbMoveCharacterModifier_offsetPerSecondMS_AttributesList[] = {
    {"hk.Description", &hkbMoveCharacterModifier_offsetPerSecondMS_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbMoveCharacterModifier_offsetPerSecondMS_Attributes = {hkbMoveCharacterModifier_offsetPerSecondMS_AttributesList, 1};

const hkInternalClassMember hkbMoveCharacterModifier::Members[] = {
    {"offsetPerSecondMS", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMoveCharacterModifier, m_offsetPerSecondMS), &hkbMoveCharacterModifier_offsetPerSecondMS_Attributes},
    {"timeSinceLastModify", 0, 0, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbMoveCharacterModifier, m_timeSinceLastModify), 0},
};

namespace {
struct hkbMoveCharacterModifier_DefaultStruct {
    int s_defaultOffsets[2];
    float m_offsetPerSecondMS[4];
};
const hkbMoveCharacterModifier_DefaultStruct hkbMoveCharacterModifier_Default = {
    {HK_OFFSET_OF(hkbMoveCharacterModifier_DefaultStruct, m_offsetPerSecondMS), -1},
    {0.0f, 0.0f, 0.0f, 0.0f},
};
}  // namespace

const hkClass hkbMoveCharacterModifierClass(
    "hkbMoveCharacterModifier",
    &hkbModifierClass,
    sizeof(hkbMoveCharacterModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbMoveCharacterModifier::Members),
    2,
    &hkbMoveCharacterModifier_Default,
    0,
    0,
    0);

const hkClass &hkbMoveCharacterModifier::staticClass() {
    return hkbMoveCharacterModifierClass;
}

static void finishLoadedObjecthkbMoveCharacterModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbMoveCharacterModifier(f);
}

static void cleanupLoadedObjecthkbMoveCharacterModifier(void *p) {
    static_cast<hkbMoveCharacterModifier *>(p)->~hkbMoveCharacterModifier();
}

static const void *getVtablehkbMoveCharacterModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbMoveCharacterModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbMoveCharacterModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbMoveCharacterModifierTypeInfo(
    "hkbMoveCharacterModifier",
    "!hkbMoveCharacterModifier",
    finishLoadedObjecthkbMoveCharacterModifier,
    cleanupLoadedObjecthkbMoveCharacterModifier,
    getVtablehkbMoveCharacterModifier(),
    sizeof(hkbMoveCharacterModifier));
