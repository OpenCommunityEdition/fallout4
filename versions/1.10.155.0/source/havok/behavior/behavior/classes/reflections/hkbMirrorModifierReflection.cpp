#include "havok/behavior/behavior/modifier/mirror/hkbmirrormodifier.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbMirrorModifierClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbMirrorModifierTypeInfo;

static const hkDescriptionAttribute hkbMirrorModifier_isAdditive_hkDescription = {"Whether the incoming pose is additive."};
static const hkInternalCustomAttributes::Attribute hkbMirrorModifier_isAdditive_AttributesList[] = {
    {"hk.Description", &hkbMirrorModifier_isAdditive_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbMirrorModifier_isAdditive_Attributes = {hkbMirrorModifier_isAdditive_AttributesList, 1};

static const hkInternalClassMember hkbMirrorModifierClass_Members[] = {
    {"isAdditive", 0, 0, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkbMirrorModifier, m_isAdditive), &hkbMirrorModifier_isAdditive_Attributes},
};

namespace {
struct hkbMirrorModifier_DefaultStruct {
    int s_defaultOffsets[1];
};
const hkbMirrorModifier_DefaultStruct hkbMirrorModifier_Default = {
    {-2},
};
}  // namespace

const hkClass hkbMirrorModifierClass(
    "hkbMirrorModifier",
    &hkbModifierClass,
    sizeof(hkbMirrorModifier),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbMirrorModifierClass_Members),
    1,
    &hkbMirrorModifier_Default,
    0,
    0,
    0);

const hkClass &hkbMirrorModifier::staticClass() {
    return hkbMirrorModifierClass;
}

static void finishLoadedObjecthkbMirrorModifier(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbMirrorModifier(f);
}

static void cleanupLoadedObjecthkbMirrorModifier(void *p) {
    static_cast<hkbMirrorModifier *>(p)->~hkbMirrorModifier();
}

static const void *getVtablehkbMirrorModifier() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbMirrorModifier)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbMirrorModifier(f);
    return u.pointer;
}

const hkTypeInfo hkbMirrorModifierTypeInfo(
    "hkbMirrorModifier",
    "!hkbMirrorModifier",
    finishLoadedObjecthkbMirrorModifier,
    cleanupLoadedObjecthkbMirrorModifier,
    getVtablehkbMirrorModifier(),
    sizeof(hkbMirrorModifier));
