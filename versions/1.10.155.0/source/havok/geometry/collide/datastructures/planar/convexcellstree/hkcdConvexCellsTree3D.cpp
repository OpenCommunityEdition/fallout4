#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/types/hkhandle.h"

hkcdConvexCellsTree3D::hkcdConvexCellsTree3D(hkcdConvexCellsCollection *apArg2, hkcdPlanarGeometry *apArg3,
    const hkcdConvexCellsTree3D &apArg4) : hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0,
    hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>(apArg2, apArg3),
    m_buildCellConnectivity(apArg4.m_buildCellConnectivity) {
    m_boundingPolys[0] = apArg4.m_boundingPolys[0];
    m_boundingPolys[1] = apArg4.m_boundingPolys[1];
    m_boundingPolys[2] = apArg4.m_boundingPolys[2];
    m_boundingPolys[3] = apArg4.m_boundingPolys[3];
    m_boundingPolys[4] = apArg4.m_boundingPolys[4];
    m_boundingPolys[5] = apArg4.m_boundingPolys[5];
}

hkcdConvexCellsTree3D::hkcdConvexCellsTree3D(const hkcdConvexCellsTree3D &apArg2) : hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>(apArg2),
    m_buildCellConnectivity(apArg2.m_buildCellConnectivity) {
    m_boundingPolys[0] = apArg2.m_boundingPolys[0];
    m_boundingPolys[1] = apArg2.m_boundingPolys[1];
    m_boundingPolys[2] = apArg2.m_boundingPolys[2];
    m_boundingPolys[3] = apArg2.m_boundingPolys[3];
    m_boundingPolys[4] = apArg2.m_boundingPolys[4];
    m_boundingPolys[5] = apArg2.m_boundingPolys[5];
}

hkcdConvexCellsTree3D::~hkcdConvexCellsTree3D() {
    m_mesh = 0;
}
