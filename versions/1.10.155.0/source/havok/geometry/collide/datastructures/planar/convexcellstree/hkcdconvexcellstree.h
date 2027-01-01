#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"

class hkcdPlanarGeometry;
template <class CELL, class CELL_ID, class CELL_COLLECTION> class hkcdConvexCellsTree;
template <class T, T U, class V> struct hkHandle;

template <class CELL, class CELL_ID, class CELL_COLLECTION>
class hkcdConvexCellsTree : public hkcdPlanarEntity {
public:
    typedef CELL Cell;
    typedef CELL_ID CellId;
    typedef hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdConvexCellsTree);
    hkcdConvexCellsTree(const hkcdConvexCellsTree<CELL, CELL_ID, CELL_COLLECTION> &);
    hkcdConvexCellsTree(CELL_COLLECTION *, hkcdPlanarGeometry *);
    hkcdConvexCellsTree(hkcdPlanarGeometry *);
    const CELL_COLLECTION *getCells() const { return m_cells; }
    CELL_COLLECTION *accessCells() { return m_cells; }
    const hkcdPlanarGeometry *getGeometry() const { return m_mesh; }
    hkcdPlanarGeometry *accessGeometry() { return m_mesh; }
protected:
    hkRefPtr<CELL_COLLECTION> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_mesh;
};
