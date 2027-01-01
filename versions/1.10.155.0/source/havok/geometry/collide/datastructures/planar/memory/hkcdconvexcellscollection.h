#pragma once
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"

template <class T, int U, class V> struct hkHandle;
namespace hkcdPlanarGeometryPrimitives { class PlaneIdDiscriminant; }

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant {
    };
    enum Labels {
        CELL_UNKNOWN,
        CELL_EMPTY,
        CELL_SOLID,
    };
    struct Cell {
        bool isLeaf() const;
        hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getBoundaryPolygonId(int) const;
        void setBoundaryPolygonId(int, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
        hkcdConvexCellsCollection::Labels getLabel() const;
        void setLabel(hkcdConvexCellsCollection::Labels);
        int isEmpty() const;
        int isSolid() const;
        int isUnknown() const;
        int isVisited() const;
        void setEmpty();
        void setSolid();
        void setVisited(bool);
        void setLeaf(bool);
        unsigned int getUserData() const;
        void setUserData(unsigned int);
    protected:
        unsigned int m_userData;  // 0x0
        unsigned int m_flags;  // 0x4
    };
    typedef hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkcdConvexCellsCollection();
    const hkcdConvexCellsCollection::Cell & getCell(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
    hkcdConvexCellsCollection::Cell & accessCell(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>);
    int getNumBoundaryPolygons(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> allocCell(int);
    void freeCell(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>);
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> getFirstCellId() const;
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> getLastCellId() const;
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> getNextCellId(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
    hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> getPrevCellId(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
};
