#pragma once
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/types/hkhandle.h"

class hkcdPlanarGeometry;
class hkcdPlanarSolid;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry> {
public:
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> CellId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdConvexCellsTree2D(hkcdPlanarGeometry *, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> createBoundaryCell();
    void buildFromSolid(hkcdPlanarSolid *);
    void splitCell(hkcdPlanarSolid *, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> &);
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getSupportPlaneId() const;
    void setSupportPlaneId(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
protected:
    static const hkcdPlanarGeometryPlanesCollection::Bounds s_polyBounds[6][4];
    hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_supportPlaneId;  // 0x28
};
