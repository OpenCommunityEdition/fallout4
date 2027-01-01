#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fdb340
// hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>::hkcdConvexCellsTree<hkcdConvexCellsCollection::Ce   hkcdconvexcellstree.inl:37
namespace f4m_141fdb350 {
class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkcdPlanarEntity(const hkcdPlanarEntity& other) : m_debugger(other.m_debugger) {}
    virtual ~hkcdPlanarEntity();

private:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarEntityDebugger : public hkReferencedObject {};

class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    hkcdPlanarGeometry(const hkcdPlanarGeometry& other);

private:
    hkUint64 m_geometryState[3];
};

namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void clear();
    void copy(const Collection& other);

protected:
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct Cell;
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;

    hkcdConvexCellsCollection() { clear(); }
    virtual ~hkcdConvexCellsCollection();

private:
    hkUint8 m_collectionState[0xd70];
};

template <class Cell, class CellId, class Cells>
class hkcdConvexCellsTree : public hkcdPlanarEntity {
public:
    hkcdConvexCellsTree(const hkcdConvexCellsTree& other);
    virtual ~hkcdConvexCellsTree();

private:
    hkRefPtr<Cells> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
};

// src: PC_PDB_2019 0x141fdb350
template <>
hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId,
                    hkcdConvexCellsCollection>::hkcdConvexCellsTree(const hkcdConvexCellsTree& other)
    : hkcdPlanarEntity(other)
{
    m_geometry.setAndDontIncrementRefCount(new hkcdPlanarGeometry(*other.m_geometry));
    m_cells.setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
    m_cells->copy(*other.m_cells);
}
}   // namespace f4m_141fdb350
