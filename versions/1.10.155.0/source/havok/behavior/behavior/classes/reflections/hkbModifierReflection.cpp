#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

extern const hkClass hkbModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbNodeClass;
extern const hkTypeInfo hkbModifierTypeInfo;

static const hkDescriptionAttribute hkbModifier_enable_hkDescription = {"If this is true the modifier will be active."};
static const hkInternalCustomAttributes::Attribute hkbModifier_enable_AttributesList[] = {
    {"hk.Description", &hkbModifier_enable_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbModifier_enable_Attributes = {hkbModifier_enable_AttributesList, 1};

const hkInternalClassMember hkbModifier::Members[] = {
    {"enable", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbModifier, m_enable), &hkbModifier_enable_Attributes},
    {"padModifier", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 3, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkbModifier, m_padModifier), 0},
};

namespace {
struct hkbModifier_DefaultStruct {
    int s_defaultOffsets[2];
    signed char m_enable;
};
const hkbModifier_DefaultStruct hkbModifier_Default = {
    {HK_OFFSET_OF(hkbModifier_DefaultStruct, m_enable), -1},
    1,
};
}  // namespace

const hkClass hkbModifierClass(
    "hkbModifier",
    &hkbNodeClass,
    sizeof(hkbModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbModifier::Members),
    2,
    &hkbModifier_Default,
    0,
    0,
    0);

const hkClass &hkbModifier::staticClass() {
    return hkbModifierClass;
}

static void finishLoadedObjecthkbModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbModifier(f);
}

static void cleanupLoadedObjecthkbModifier(void *p) {
    static_cast<hkbModifier *>(p)->~hkbModifier();
}

static const void *getVtablehkbModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbModifierTypeInfo(
    "hkbModifier",
    "!hkbModifier",
    finishLoadedObjecthkbModifier,
    cleanupLoadedObjecthkbModifier,
    getVtablehkbModifier(),
    sizeof(hkbModifier));
