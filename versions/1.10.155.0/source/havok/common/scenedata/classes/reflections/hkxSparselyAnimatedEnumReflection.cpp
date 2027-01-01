#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/scenedata/attributes/hkxsparselyanimatedenum.h"

extern const hkClass hkxEnumClass;
extern const hkClass hkxEnumItemClass;
extern const hkClass hkxSparselyAnimatedEnumClass;
extern const hkTypeInfo hkxEnumItemTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkxEnumTypeInfo;
extern const hkClass hkxSparselyAnimatedIntClass;
extern const hkTypeInfo hkxSparselyAnimatedEnumTypeInfo;

static const hkInternalClassMember hkxEnum_ItemClass_Members[] = {
    {"value", 0, 0, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxEnum::Item, m_value), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkxEnum::Item, m_name), 0},
};

const hkClass hkxEnumItemClass(
    "hkxEnumItem",
    0,
    sizeof(hkxEnum::Item),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxEnum_ItemClass_Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkxEnum::Item::staticClass() {
    return hkxEnumItemClass;
}

static void finishLoadedObjecthkxEnumItem(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxEnum::Item(f);
}

static void cleanupLoadedObjecthkxEnumItem(void *p) {
    static_cast<hkxEnum::Item *>(p)->~Item();
}

const hkTypeInfo hkxEnumItemTypeInfo(
    "hkxEnumItem",
    "!hkxEnum::Item",
    finishLoadedObjecthkxEnumItem,
    cleanupLoadedObjecthkxEnumItem,
    0,
    sizeof(hkxEnum::Item));

static const hkInternalClassMember hkxEnumClass_Members[] = {
    {"items", &hkxEnumItemClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxEnum, m_items), 0},
};

const hkClass hkxEnumClass(
    "hkxEnum",
    &hkReferencedObjectClass,
    sizeof(hkxEnum),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxEnumClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkxEnum::staticClass() {
    return hkxEnumClass;
}

static void finishLoadedObjecthkxEnum(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxEnum(f);
}

static void cleanupLoadedObjecthkxEnum(void *p) {
    static_cast<hkxEnum *>(p)->~hkxEnum();
}

static const void *getVtablehkxEnum() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxEnum)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxEnum(f);
    return u.pointer;
}

const hkTypeInfo hkxEnumTypeInfo(
    "hkxEnum",
    "!hkxEnum",
    finishLoadedObjecthkxEnum,
    cleanupLoadedObjecthkxEnum,
    getVtablehkxEnum(),
    sizeof(hkxEnum));

static const hkInternalClassMember hkxSparselyAnimatedEnumClass_Members[] = {
    {"enum", &hkxEnumClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkxSparselyAnimatedEnum, m_enum), 0},
};

const hkClass hkxSparselyAnimatedEnumClass(
    "hkxSparselyAnimatedEnum",
    &hkxSparselyAnimatedIntClass,
    sizeof(hkxSparselyAnimatedEnum),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkxSparselyAnimatedEnumClass_Members),
    1,
    0,
    0,
    0,
    1);

const hkClass &hkxSparselyAnimatedEnum::staticClass() {
    return hkxSparselyAnimatedEnumClass;
}

static void finishLoadedObjecthkxSparselyAnimatedEnum(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkxSparselyAnimatedEnum(f);
}

static void cleanupLoadedObjecthkxSparselyAnimatedEnum(void *p) {
    static_cast<hkxSparselyAnimatedEnum *>(p)->~hkxSparselyAnimatedEnum();
}

static const void *getVtablehkxSparselyAnimatedEnum() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkxSparselyAnimatedEnum)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkxSparselyAnimatedEnum(f);
    return u.pointer;
}

const hkTypeInfo hkxSparselyAnimatedEnumTypeInfo(
    "hkxSparselyAnimatedEnum",
    "!hkxSparselyAnimatedEnum",
    finishLoadedObjecthkxSparselyAnimatedEnum,
    cleanupLoadedObjecthkxSparselyAnimatedEnum,
    getVtablehkxSparselyAnimatedEnum(),
    sizeof(hkxSparselyAnimatedEnum));
