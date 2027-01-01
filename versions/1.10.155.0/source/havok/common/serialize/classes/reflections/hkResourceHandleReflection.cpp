#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"

extern const hkClass hkResourceBaseClass;
extern const hkClass hkResourceHandleClass;
extern const hkClass hkResourceContainerClass;
extern const hkClass hkMemoryResourceHandleClass;
extern const hkClass hkMemoryResourceHandleExternalLinkClass;
extern const hkClass hkMemoryResourceContainerClass;
extern const hkTypeInfo hkMemoryResourceContainerTypeInfo;
extern const hkTypeInfo hkMemoryResourceHandleExternalLinkTypeInfo;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkMemoryResourceHandleTypeInfo;

const hkInternalClassMember hkMemoryResourceContainer::Members[] = {
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryResourceContainer, m_name), 0},
    {"parent", &hkMemoryResourceContainerClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkMemoryResourceContainer, m_parent), 0},
    {"resourceHandles", &hkMemoryResourceHandleClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkMemoryResourceContainer, m_resourceHandles), 0},
    {"children", &hkMemoryResourceContainerClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_POINTER, 0, 0, HK_OFFSET_OF(hkMemoryResourceContainer, m_children), 0},
};

const hkClass hkMemoryResourceContainerClass(
    "hkMemoryResourceContainer",
    &hkResourceContainerClass,
    sizeof(hkMemoryResourceContainer),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryResourceContainer::Members),
    4,
    0,
    0,
    0,
    1);

const hkClass &hkMemoryResourceContainer::staticClass() {
    return hkMemoryResourceContainerClass;
}

static void finishLoadedObjecthkMemoryResourceContainer(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryResourceContainer(f);
}

static void cleanupLoadedObjecthkMemoryResourceContainer(void *p) {
    static_cast<hkMemoryResourceContainer *>(p)->~hkMemoryResourceContainer();
}

static const void *getVtablehkMemoryResourceContainer() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryResourceContainer)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryResourceContainer(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryResourceContainerTypeInfo(
    "hkMemoryResourceContainer",
    "!hkMemoryResourceContainer",
    finishLoadedObjecthkMemoryResourceContainer,
    cleanupLoadedObjecthkMemoryResourceContainer,
    getVtablehkMemoryResourceContainer(),
    sizeof(hkMemoryResourceContainer));

static const hkInternalClassMember hkMemoryResourceHandle_ExternalLinkClass_Members[] = {
    {"memberName", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryResourceHandle::ExternalLink, m_memberName), 0},
    {"externalId", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryResourceHandle::ExternalLink, m_externalId), 0},
};

const hkClass hkMemoryResourceHandleExternalLinkClass(
    "hkMemoryResourceHandleExternalLink",
    0,
    sizeof(hkMemoryResourceHandle::ExternalLink),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryResourceHandle_ExternalLinkClass_Members),
    2,
    0,
    0,
    0,
    1);

const hkClass &hkMemoryResourceHandle::ExternalLink::staticClass() {
    return hkMemoryResourceHandleExternalLinkClass;
}

static void finishLoadedObjecthkMemoryResourceHandleExternalLink(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryResourceHandle::ExternalLink(f);
}

static void cleanupLoadedObjecthkMemoryResourceHandleExternalLink(void *p) {
    static_cast<hkMemoryResourceHandle::ExternalLink *>(p)->~ExternalLink();
}

const hkTypeInfo hkMemoryResourceHandleExternalLinkTypeInfo(
    "hkMemoryResourceHandleExternalLink",
    "!hkMemoryResourceHandle::ExternalLink",
    finishLoadedObjecthkMemoryResourceHandleExternalLink,
    cleanupLoadedObjecthkMemoryResourceHandleExternalLink,
    0,
    sizeof(hkMemoryResourceHandle::ExternalLink));

const hkInternalClassMember hkMemoryResourceHandle::Members[] = {
    {"variant", &hkReferencedObjectClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryResourceHandle, m_variant), 0},
    {"name", 0, 0, hkClassMember::TYPE_STRINGPTR, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkMemoryResourceHandle, m_name), 0},
    {"references", &hkMemoryResourceHandleExternalLinkClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkMemoryResourceHandle, m_references), 0},
};

const hkClass hkMemoryResourceHandleClass(
    "hkMemoryResourceHandle",
    &hkResourceHandleClass,
    sizeof(hkMemoryResourceHandle),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkMemoryResourceHandle::Members),
    3,
    0,
    0,
    0,
    3);

const hkClass &hkMemoryResourceHandle::staticClass() {
    return hkMemoryResourceHandleClass;
}

static void finishLoadedObjecthkMemoryResourceHandle(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkMemoryResourceHandle(f);
}

static void cleanupLoadedObjecthkMemoryResourceHandle(void *p) {
    static_cast<hkMemoryResourceHandle *>(p)->~hkMemoryResourceHandle();
}

static const void *getVtablehkMemoryResourceHandle() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkMemoryResourceHandle)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkMemoryResourceHandle(f);
    return u.pointer;
}

const hkTypeInfo hkMemoryResourceHandleTypeInfo(
    "hkMemoryResourceHandle",
    "!hkMemoryResourceHandle",
    finishLoadedObjecthkMemoryResourceHandle,
    cleanupLoadedObjecthkMemoryResourceHandle,
    getVtablehkMemoryResourceHandle(),
    sizeof(hkMemoryResourceHandle));

static const hkInternalClassEnumItem hkResourceBaseTypeEnumItems[] = {
    {0, "TYPE_RESOURCE"},
    {1, "TYPE_CONTAINER"},
};

static const hkInternalClassEnum hkResourceBaseEnums[] = {
    {"Type", hkResourceBaseTypeEnumItems, 2, 0, 0},
};

const hkClassEnum *hkResourceBaseTypeEnum = reinterpret_cast<const hkClassEnum *>(&hkResourceBaseEnums[0]);

const hkClass hkResourceBaseClass(
    "hkResourceBase",
    &hkReferencedObjectClass,
    sizeof(hkResourceBase),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkResourceBaseEnums),
    1,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkResourceBase::staticClass() {
    return hkResourceBaseClass;
}

const hkClass hkResourceContainerClass(
    "hkResourceContainer",
    &hkResourceBaseClass,
    sizeof(hkResourceContainer),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkResourceContainer::staticClass() {
    return hkResourceContainerClass;
}

const hkClass hkResourceHandleClass(
    "hkResourceHandle",
    &hkResourceBaseClass,
    sizeof(hkResourceHandle),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hkResourceHandle::staticClass() {
    return hkResourceHandleClass;
}
