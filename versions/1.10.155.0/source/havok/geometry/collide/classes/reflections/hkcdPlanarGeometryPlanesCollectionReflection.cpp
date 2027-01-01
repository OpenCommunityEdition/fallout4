#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassenum.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"

extern const hkClass hkcdPlanarGeometryPlanesCollectionClass;
extern const hkClass hkcdPlanarGeometryPrimitivesPlaneClass;
extern const hkClass hkReferencedObjectClass;
extern const hkTypeInfo hkcdPlanarGeometryPlanesCollectionTypeInfo;

static const hkInternalClassEnumItem hkcdPlanarGeometryPlanesCollectionBoundsEnumItems[] = {
    {0, "BOUND_POS_X"},
    {1, "BOUND_NEG_X"},
    {2, "BOUND_POS_Y"},
    {3, "BOUND_NEG_Y"},
    {4, "BOUND_POS_Z"},
    {5, "BOUND_NEG_Z"},
    {6, "NUM_BOUNDS"},
};

static const hkInternalClassEnum hkcdPlanarGeometryPlanesCollectionEnums[] = {
    {"Bounds", hkcdPlanarGeometryPlanesCollectionBoundsEnumItems, 7, 0, 0},
};

const hkClassEnum *hkcdPlanarGeometryPlanesCollectionBoundsEnum = reinterpret_cast<const hkClassEnum *>(&hkcdPlanarGeometryPlanesCollectionEnums[0]);

const hkInternalClassMember hkcdPlanarGeometryPlanesCollection::Members[] = {
    {"offsetAndScale", 0, 0, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hkcdPlanarGeometryPlanesCollection, m_offsetAndScale), 0},
    {"planes", &hkcdPlanarGeometryPrimitivesPlaneClass, 0, hkClassMember::TYPE_ARRAY, hkClassMember::TYPE_STRUCT, 0, 0, HK_OFFSET_OF(hkcdPlanarGeometryPlanesCollection, m_planes), 0},
    {"cache", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdPlanarGeometryPlanesCollection, m_cache), 0},
    {"criticalAccess", 0, 0, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_VOID, 0, hkClassMember::SERIALIZE_IGNORED, HK_OFFSET_OF(hkcdPlanarGeometryPlanesCollection, m_criticalAccess), 0},
};

const hkClass hkcdPlanarGeometryPlanesCollectionClass(
    "hkcdPlanarGeometryPlanesCollection",
    &hkReferencedObjectClass,
    sizeof(hkcdPlanarGeometryPlanesCollection),
    0,
    0,
    reinterpret_cast<const hkClassEnum *>(hkcdPlanarGeometryPlanesCollectionEnums),
    1,
    reinterpret_cast<const hkClassMember *>(hkcdPlanarGeometryPlanesCollection::Members),
    4,
    0,
    0,
    0,
    0);

const hkClass &hkcdPlanarGeometryPlanesCollection::staticClass() {
    return hkcdPlanarGeometryPlanesCollectionClass;
}

static void finishLoadedObjecthkcdPlanarGeometryPlanesCollection(void *p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    new (p) hkcdPlanarGeometryPlanesCollection(f);
}

static void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection(void *p) {
    static_cast<hkcdPlanarGeometryPlanesCollection *>(p)->~hkcdPlanarGeometryPlanesCollection();
}

static const void *getVtablehkcdPlanarGeometryPlanesCollection() {
    union {
        __declspec(align(16)) void *pointer;
        char buffer[sizeof(hkcdPlanarGeometryPlanesCollection)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buffer) hkcdPlanarGeometryPlanesCollection(f);
    return u.pointer;
}

const hkTypeInfo hkcdPlanarGeometryPlanesCollectionTypeInfo(
    "hkcdPlanarGeometryPlanesCollection",
    "!hkcdPlanarGeometryPlanesCollection",
    finishLoadedObjecthkcdPlanarGeometryPlanesCollection,
    cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection,
    getVtablehkcdPlanarGeometryPlanesCollection(),
    sizeof(hkcdPlanarGeometryPlanesCollection));
