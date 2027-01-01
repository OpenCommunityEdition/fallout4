#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/source/cloth/setup/container/hclclothsetupcontainer.h"

extern const hkClass hclClothSetupContainerClass;
extern const hkClass hclClothSetupObjectClass;
extern const hkClass hclNamedSetupMeshClass;
extern const hkClass hclNamedTransformSetSetupObjectClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hclClothSetupContainerTypeInfo;

static const hkInternalClassMember hclClothSetupContainerClass_Members[] = {
    {"clothSetupDatas", &hclClothSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupContainer, m_clothSetupDatas), 0},
    {"namedSetupMeshWrappers", &hclNamedSetupMeshClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupContainer, m_namedSetupMeshWrappers), 0},
    {"namedTransformSetWrappers", &hclNamedTransformSetSetupObjectClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hclClothSetupContainer, m_namedTransformSetWrappers), 0},
};

const hkClass hclClothSetupContainerClass(
    "hclClothSetupContainer",
    &hkReferencedObjectClass,
    sizeof(hclClothSetupContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclClothSetupContainerClass_Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hclClothSetupContainer::staticClass() {
    return hclClothSetupContainerClass;
}

static void finishLoadedObjecthclClothSetupContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hclClothSetupContainer(f);
}

static void cleanupLoadedObjecthclClothSetupContainer(void *p) {
    static_cast<hclClothSetupContainer *>(p)->~hclClothSetupContainer();
}

static const void *getVtablehclClothSetupContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hclClothSetupContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hclClothSetupContainer(f);
    return u.pointer;
}

const hkTypeInfo hclClothSetupContainerTypeInfo(
    "hclClothSetupContainer",
    "!hclClothSetupContainer",
    finishLoadedObjecthclClothSetupContainer,
    cleanupLoadedObjecthclClothSetupContainer,
    getVtablehclClothSetupContainer(),
    sizeof(hclClothSetupContainer));
