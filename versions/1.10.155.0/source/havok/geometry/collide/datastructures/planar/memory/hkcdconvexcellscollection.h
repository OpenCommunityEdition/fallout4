#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
        bool isLeaf() const { return (m_flags >> 2) & 1; }
        hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> getBoundaryPolygonId(int) const;
        void setBoundaryPolygonId(int, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
        Labels getLabel() const;
        void setLabel(Labels);
        int isEmpty() const { return m_flags & 1; }
        int isSolid() const { return m_flags & 2; }
        int isUnknown() const;
        int isVisited() const { return m_flags & 8; }
        void setEmpty() {
            m_flags &= ~0x2;
            m_flags |= 1;
        }
        void setSolid() {
            m_flags &= ~0x1;
            m_flags |= 2;
        }
        void setVisited(bool abValue) {
            if (abValue)
                m_flags |= 8;
            else
                m_flags &= ~0x8;
        }
        void setLeaf(bool abValue) {
            if (abValue)
                m_flags |= 4;
            else
                m_flags &= ~0x4;
        }
        unsigned int getUserData() const { return m_userData & 0x1FFFFFFF; }
        void setUserData(unsigned int value) {
            m_userData &= ~0x1FFFFFFF;
            m_userData |= value & 0x1FFFFFFF;
        }
    protected:
        unsigned int m_userData;
        unsigned int m_flags;
    };
    typedef hkHandle<unsigned int, 0, CellIdDiscriminant> CellId;
    typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    HK_DECLARE_CLASS_ALLOCATOR(hkcdConvexCellsCollection);
    hkcdConvexCellsCollection();
    const Cell &getCell(hkHandle<unsigned int, 0, CellIdDiscriminant>) const;
    Cell &accessCell(hkHandle<unsigned int, 0, CellIdDiscriminant>);
    int getNumBoundaryPolygons(hkHandle<unsigned int, 0, CellIdDiscriminant>) const;
    hkHandle<unsigned int, 0, CellIdDiscriminant> allocCell(int);
    void freeCell(hkHandle<unsigned int, 0, CellIdDiscriminant>);
    hkHandle<unsigned int, 0, CellIdDiscriminant> getFirstCellId() const;
    hkHandle<unsigned int, 0, CellIdDiscriminant> getLastCellId() const;
    hkHandle<unsigned int, 0, CellIdDiscriminant> getNextCellId(hkHandle<unsigned int, 0, CellIdDiscriminant>) const;
    hkHandle<unsigned int, 0, CellIdDiscriminant> getPrevCellId(hkHandle<unsigned int, 0, CellIdDiscriminant>) const;
};
