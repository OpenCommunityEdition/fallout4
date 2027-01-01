#pragma once
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkcdPlanarGeometry;
template <class T, class U, class V> class hkcdConvexCellsTree;
template <class T, int U, class V> struct hkHandle;

template <class T, class U, class V>
class hkcdConvexCellsTree : public hkcdPlanarEntity {
public:
    typedef T Cell;
    typedef U CellId;
    typedef hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdConvexCellsTree(const hkcdConvexCellsTree<T, U, V> &);
    hkcdConvexCellsTree(V *, hkcdPlanarGeometry *);
    hkcdConvexCellsTree(hkcdPlanarGeometry *);
    const V * getCells() const;
    V * accessCells();
    const hkcdPlanarGeometry * getGeometry() const;
    hkcdPlanarGeometry * accessGeometry();
protected:
    hkRefPtr<V> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_mesh;
};
