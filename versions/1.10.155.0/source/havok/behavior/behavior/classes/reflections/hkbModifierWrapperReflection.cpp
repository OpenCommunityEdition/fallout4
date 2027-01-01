#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"

extern const hkClass hkbModifierWrapperClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbModifierWrapperTypeInfo;

static const hkDescriptionAttribute hkbModifierWrapper_modifier_hkDescription = {"The modifier that is to be wrapped."};
static const hkInternalCustomAttributes::Attribute hkbModifierWrapper_modifier_AttributesList[] = {
    {"hk.Description", &hkbModifierWrapper_modifier_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbModifierWrapper_modifier_Attributes = {hkbModifierWrapper_modifier_AttributesList, 1};

static const hkInternalClassMember hkbModifierWrapperClass_Members[] = {
    {"modifier", &hkbModifierClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkbModifierWrapper, m_modifier), &hkbModifierWrapper_modifier_Attributes},
};

const hkClass hkbModifierWrapperClass(
    "hkbModifierWrapper",
    &hkbModifierClass,
    sizeof(hkbModifierWrapper),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbModifierWrapperClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbModifierWrapper::staticClass() {
    return hkbModifierWrapperClass;
}

static void finishLoadedObjecthkbModifierWrapper(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbModifierWrapper(f);
}

static void cleanupLoadedObjecthkbModifierWrapper(void *p) {
    static_cast<hkbModifierWrapper *>(p)->~hkbModifierWrapper();
}

static const void *getVtablehkbModifierWrapper() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbModifierWrapper)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbModifierWrapper(f);
    return u.pointer;
}

const hkTypeInfo hkbModifierWrapperTypeInfo(
    "hkbModifierWrapper",
    "!hkbModifierWrapper",
    finishLoadedObjecthkbModifierWrapper,
    cleanupLoadedObjecthkbModifierWrapper,
    getVtablehkbModifierWrapper(),
    sizeof(hkbModifierWrapper));
