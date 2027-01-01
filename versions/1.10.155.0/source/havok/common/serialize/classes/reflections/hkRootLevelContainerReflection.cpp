#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/serialize/util/hkrootlevelcontainer.h"

extern const hkClass hkRootLevelContainerClass;
extern const hkClass hkRootLevelContainerNamedVariantClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkRootLevelContainerNamedVariantTypeInfo;

const hkInternalClassMember hkRootLevelContainer::NamedVariant::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRootLevelContainer::NamedVariant, m_name), 0},
    {"className", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkRootLevelContainer::NamedVariant, m_className), 0},
    {"variant", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkRootLevelContainer::NamedVariant, m_variant), 0},
};

const hkClass hkRootLevelContainerNamedVariantClass(
    "hkRootLevelContainerNamedVariant",
    0,
    sizeof(hkRootLevelContainer::NamedVariant),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkRootLevelContainer::NamedVariant::Members),
    3,
    0,
    0,
    0,
    1);

const hkClass &hkRootLevelContainer::NamedVariant::staticClass() {
    return hkRootLevelContainerNamedVariantClass;
}

static void finishLoadedObjecthkRootLevelContainerNamedVariant(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkRootLevelContainer::NamedVariant(f);
}

static void cleanupLoadedObjecthkRootLevelContainerNamedVariant(void *p) {
    static_cast<hkRootLevelContainer::NamedVariant *>(p)->~NamedVariant();
}

const hkTypeInfo hkRootLevelContainerNamedVariantTypeInfo(
    "hkRootLevelContainerNamedVariant",
    "!hkRootLevelContainer::NamedVariant",
    finishLoadedObjecthkRootLevelContainerNamedVariant,
    cleanupLoadedObjecthkRootLevelContainerNamedVariant,
    0,
    sizeof(hkRootLevelContainer::NamedVariant));

static const hkInternalClassMember hkRootLevelContainerClass_Members[] = {
    {"namedVariants", &hkRootLevelContainerNamedVariantClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkRootLevelContainer, m_namedVariants), 0},
};

const hkClass hkRootLevelContainerClass(
    "hkRootLevelContainer",
    0,
    sizeof(hkRootLevelContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkRootLevelContainerClass_Members),
    1,
    0,
    0,
    0,
    0);

const hkClass &hkRootLevelContainer::staticClass() {
    return hkRootLevelContainerClass;
}
