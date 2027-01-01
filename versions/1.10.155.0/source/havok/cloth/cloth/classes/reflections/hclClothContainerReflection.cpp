#include "havok/cloth/cloth/container/hclclothcontainer.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclClothContainerClass;
extern const hkClass hclCollidableClass;
extern const hkClass hclClothDataClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclClothContainerTypeInfo;

static const hkInternalClassMember hclClothContainerClass_Members[] = {
    {"collidables", &hclCollidableClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothContainer, m_collidables), 0},
    {"clothDatas", &hclClothDataClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothContainer, m_clothDatas), 0},
};

const hkClass hclClothContainerClass(
    "hclClothContainer",
    &hkReferencedObjectClass,
    sizeof(hclClothContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothContainerClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hclClothContainer::staticClass() {
    return hclClothContainerClass;
}

static void finishLoadedObjecthclClothContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothContainer(f);
}

static void cleanupLoadedObjecthclClothContainer(void *p) {
    static_cast<hclClothContainer *>(p)->~hclClothContainer();
}

static const void *getVtablehclClothContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclClothContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclClothContainer(f);
    return u.pointer;
}

const hkTypeInfo hclClothContainerTypeInfo(
    "hclClothContainer",
    "!hclClothContainer",
    finishLoadedObjecthclClothContainer,
    cleanupLoadedObjecthclClothContainer,
    getVtablehclClothContainer(),
    sizeof(hclClothContainer));
