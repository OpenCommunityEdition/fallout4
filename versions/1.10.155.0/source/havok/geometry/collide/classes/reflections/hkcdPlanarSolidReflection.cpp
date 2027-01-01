#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

extern const hkClass hkcdPlanarSolidNodeStorageClass;
extern const hkClass hkcdPlanarSolidNodeClass;
extern const hkClass hkcdPlanarSolidClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkcdPlanarSolidNodeStorageTypeInfo;
extern const hkTypeInfo hkcdPlanarSolidNodeTypeInfo;
extern const hkClass hkcdPlanarGeometryPlanesCollectionClass;
extern const hkClass hkcdPlanarEntityClass;
extern const hkTypeInfo hkcdPlanarSolidTypeInfo;

const hkInternalClassMember hkcdPlanarSolid::NodeStorage::Members[] = {
    {"storage", &hkcdPlanarSolidNodeClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::NodeStorage, m_storage), 0},
    {"firstFreeNodeId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::NodeStorage, m_firstFreeNodeId), 0},
};

const hkClass hkcdPlanarSolidNodeStorageClass(
    "hkcdPlanarSolidNodeStorage",
    &hkReferencedObjectClass,
    sizeof(hkcdPlanarSolid::NodeStorage),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarSolid::NodeStorage::Members),
    2,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarSolid::NodeStorage::staticClass() {
    return hkcdPlanarSolidNodeStorageClass;
}

static void finishLoadedObjecthkcdPlanarSolidNodeStorage(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarSolid::NodeStorage(f);
}

static void cleanupLoadedObjecthkcdPlanarSolidNodeStorage(void *p) {
    static_cast<hkcdPlanarSolid::NodeStorage *>(p)->~NodeStorage();
}

static const void *getVtablehkcdPlanarSolidNodeStorage() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarSolid::NodeStorage)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarSolid::NodeStorage(f);
    return u.pointer;
}

const hkTypeInfo hkcdPlanarSolidNodeStorageTypeInfo(
    "hkcdPlanarSolidNodeStorage",
    "!hkcdPlanarSolid::NodeStorage",
    finishLoadedObjecthkcdPlanarSolidNodeStorage,
    cleanupLoadedObjecthkcdPlanarSolidNodeStorage,
    getVtablehkcdPlanarSolidNodeStorage(),
    sizeof(hkcdPlanarSolid::NodeStorage));

static const hkInternalClassMember hkcdPlanarSolid_NodeClass_Members[] = {
    {"parent", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_parent), 0},
    {"left", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_left), 0},
    {"right", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_right), 0},
    {"nextFreeNodeId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_nextFreeNodeId), 0},
    {"planeId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_planeId), 0},
    {"data", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_data), 0},
    {"typeAndFlags", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid::Node, m_typeAndFlags), 0},
};

const hkClass hkcdPlanarSolidNodeClass(
    "hkcdPlanarSolidNode",
    0,
    sizeof(hkcdPlanarSolid::Node),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarSolid_NodeClass_Members),
    7,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarSolid::Node::staticClass() {
    return hkcdPlanarSolidNodeClass;
}

static void finishLoadedObjecthkcdPlanarSolidNode(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarSolid::Node(f);
}

static void cleanupLoadedObjecthkcdPlanarSolidNode(void *p) {
    static_cast<hkcdPlanarSolid::Node *>(p)->~Node();
}

const hkTypeInfo hkcdPlanarSolidNodeTypeInfo(
    "hkcdPlanarSolidNode",
    "!hkcdPlanarSolid::Node",
    finishLoadedObjecthkcdPlanarSolidNode,
    cleanupLoadedObjecthkcdPlanarSolidNode,
    0,
    sizeof(hkcdPlanarSolid::Node));

static const hkInternalClassEnumItem hkcdPlanarSolidNodeTypesEnumItems[] = {
    {0, "NODE_TYPE_INTERNAL"},
    {1, "NODE_TYPE_IN"},
    {2, "NODE_TYPE_OUT"},
    {3, "NODE_TYPE_UNKNOWN"},
    {4, "NODE_TYPE_INVALID"},
    {15, "NODE_TYPE_FREE"},
};

static const hkInternalClassEnum hkcdPlanarSolidEnums[] = {
    {"NodeTypes", hkcdPlanarSolidNodeTypesEnumItems, 6, 0, 0},
};

const hkClassEnum *hkcdPlanarSolidNodeTypesEnum = reinterpret_cast<const hkClassEnum *>(&hkcdPlanarSolidEnums[0]);

const hkInternalClassMember hkcdPlanarSolid::Members[] = {
    {"nodes", &hkcdPlanarSolidNodeStorageClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid, m_nodes), 0},
    {"planes", &hkcdPlanarGeometryPlanesCollectionClass, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid, m_planes), 0},
    {"rootNodeId", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarSolid, m_rootNodeId), 0},
};

const hkClass hkcdPlanarSolidClass(
    "hkcdPlanarSolid",
    &hkcdPlanarEntityClass,
    sizeof(hkcdPlanarSolid),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkcdPlanarSolidEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarSolid::Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarSolid::staticClass() {
    return hkcdPlanarSolidClass;
}

static void finishLoadedObjecthkcdPlanarSolid(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarSolid(f);
}

static void cleanupLoadedObjecthkcdPlanarSolid(void *p) {
    static_cast<hkcdPlanarSolid *>(p)->~hkcdPlanarSolid();
}

static const void *getVtablehkcdPlanarSolid() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarSolid)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarSolid(f);
    return u.pointer;
}

const hkTypeInfo hkcdPlanarSolidTypeInfo(
    "hkcdPlanarSolid",
    "!hkcdPlanarSolid",
    finishLoadedObjecthkcdPlanarSolid,
    cleanupLoadedObjecthkcdPlanarSolid,
    getVtablehkcdPlanarSolid(),
    sizeof(hkcdPlanarSolid));
