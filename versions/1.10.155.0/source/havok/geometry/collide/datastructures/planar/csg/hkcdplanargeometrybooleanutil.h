#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"

class hkcdConvexCellsCollection;
class hkcdPlanarCsgOperand;
class hkcdPlanarGeometry;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;
template <class T> class hkRefPtr;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; template <class COLLECTION> class CollectionManager; }

class hkcdPlanarGeometryBooleanUtil {
public:
    enum Operation {
        OP_UNION,
        OP_INTERSECTION,
        OP_DIFFERENCE,
    };
    struct BooleanState {
    };
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> PolyCollManager;
    typedef hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection> CellCollManager;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkcdPlanarGeometryBooleanUtil);
    static BooleanState *setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand *, hkcdPlanarGeometry &);
    static void mergeInPlace(BooleanState *, const hkcdPlanarCsgOperand *, Operation, bool);
    static void finalizeInPlaceMerge(BooleanState *, hkcdPlanarCsgOperand *, bool);
    static void compute(const hkcdPlanarCsgOperand *, Operation, const hkcdPlanarCsgOperand *, hkRefPtr<const hkcdPlanarCsgOperand> *, hkRefPtr<const hkcdPlanarCsgOperand> *, bool, bool, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection> *, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection> *);
    static void addCoplanarPolygonsToMesh(hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, int, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    static void addCoplanarPolygonsToMeshPairedIntersectionTest(hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, int, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
};
