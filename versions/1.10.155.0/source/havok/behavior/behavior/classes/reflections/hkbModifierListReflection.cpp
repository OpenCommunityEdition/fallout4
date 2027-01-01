#include "havok/behavior/behavior/modifier/list/hkbmodifierlist.h"
#include "havok/common/base/reflection/attributes/hkattributes.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hkbModifierListClass;
extern const hkClass hkDescriptionAttributeClass;
extern const hkClass hkbModifierClass;
extern const hkTypeInfo hkbModifierListTypeInfo;

static const hkDescriptionAttribute hkbModifierList_modifiers_hkDescription = {"The list of modifiers to apply."};
static const hkInternalCustomAttributes::Attribute hkbModifierList_modifiers_AttributesList[] = {
    {"hk.Description", &hkbModifierList_modifiers_hkDescription, &hkDescriptionAttributeClass},
};
static const hkInternalCustomAttributes hkbModifierList_modifiers_Attributes = {hkbModifierList_modifiers_AttributesList, 1};

static const hkInternalClassMember hkbModifierListClass_Members[] = {
    {"modifiers", &hkbModifierClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkbModifierList, m_modifiers), &hkbModifierList_modifiers_Attributes},
};

const hkClass hkbModifierListClass(
    "hkbModifierList",
    &hkbModifierClass,
    sizeof(hkbModifierList),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkbModifierListClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkbModifierList::staticClass() {
    return hkbModifierListClass;
}

static void finishLoadedObjecthkbModifierList(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkbModifierList(f);
}

static void cleanupLoadedObjecthkbModifierList(void *p) {
    static_cast<hkbModifierList *>(p)->~hkbModifierList();
}

static const void *getVtablehkbModifierList() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkbModifierList)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkbModifierList(f);
    return u.pointer;
}

const hkTypeInfo hkbModifierListTypeInfo(
    "hkbModifierList",
    "!hkbModifierList",
    finishLoadedObjecthkbModifierList,
    cleanupLoadedObjecthkbModifierList,
    getVtablehkbModifierList(),
    sizeof(hkbModifierList));
