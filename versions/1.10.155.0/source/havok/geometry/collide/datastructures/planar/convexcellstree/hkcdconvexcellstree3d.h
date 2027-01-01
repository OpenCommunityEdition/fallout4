#pragma once
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/types/hkhandle.h"

class hkBitField;
class hkVector4f;
class hkcdConvexCellsTree3D;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometry;
class hkcdPlanarSolid;
struct hkContainerHeapAllocator;
struct hkGeometry;
template <class T, class U> class hkArray;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection> {
public:
    enum PolygonSurfaceType {
        POLY_SURFACE_OPEN,
        POLY_SURFACE_DIRECT,
        POLY_SURFACE_INDIRECT,
        POLY_SURFACE_WATERTIGHT,
        POLY_SURFACE_INVALID,
        POLY_VISITED_FLAG = 16,
    };
    typedef hkcdConvexCellsCollection::Labels CellLabel;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdConvexCellsTree3D(const hkcdConvexCellsTree3D &);
    hkcdConvexCellsTree3D(hkcdConvexCellsCollection *, hkcdPlanarGeometry *, bool);
    hkcdConvexCellsTree3D(hkcdConvexCellsCollection *, hkcdPlanarGeometry *, const hkcdConvexCellsTree3D &);
    hkcdConvexCellsTree3D(hkcdPlanarGeometry *, bool);
    virtual ~hkcdConvexCellsTree3D();
    void buildFromSolid(hkcdPlanarSolid *);
    void splitCell(hkcdPlanarSolid *, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> &, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> &);
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> createBoundaryCell();
    void collectLeafCells(hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> &) const;
    void collectSolidCells(hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> &) const;
    void extractCellGeometry(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkGeometry &) const;
    void debugPrint() const;
    void computeCellVertices(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkArray<hkVector4f, hkContainerHeapAllocator> &, bool) const;
    void removeCellsOfType(hkcdConvexCellsCollection::Labels);
    hkcdPlanarSolid * buildSolidFromSubsetOfCells(const hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> &);
    void extractBoundaryPolygonsFromCellIds(const hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarGeometry &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    void getUniquePolygonIdsFromCellIds(const hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> &, hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
    void computeSolidRegionIslands(hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator> &);
    void relabelCellsFromSolid(const hkcdPlanarSolid *);
    void reassignSolidGeomLabels(const hkcdPlanarGeometry &, hkcdPlanarSolid *, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarEntityDebugger *);
    void collectUsedPlaneIds(hkBitField &, bool) const;
    void enableConnectivityCollection(bool);
    bool hasManifoldCells() const;
    const hkcdConvexCellsCollection::Cell & getCell(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
    hkcdConvexCellsCollection::Cell & accessCell(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>);
    int getNumBoundaryPlanes(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
    void createSplittingPolygon(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *) const;
protected:
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> addClosingCap(const hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
    bool canGoFromCellThroughPoly(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, bool);
    void inferCellsLabels(hkcdPlanarEntityDebugger *);
    void markBoundaryCells(const hkcdPlanarGeometry &, const hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &, hkcdPlanarEntityDebugger *);
    void updateConnectivity(hkcdPlanarSolid *, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> findOutputCell();
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];  // 0x28
    bool m_buildCellConnectivity;  // 0x40
};
