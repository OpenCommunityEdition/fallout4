#pragma once

// After the cell come the ids of its boundary polygons.
inline hkcdConvexCellsCollection::Labels hkcdConvexCellsCollection::Cell::getLabel() const {
    if (isEmpty()) {
        return CELL_EMPTY;
    }
    return static_cast<Labels>(isSolid());
}

inline void hkcdConvexCellsCollection::Cell::setLabel(Labels label) {
    if (label == CELL_SOLID) {
        setSolid();
    } else {
        setEmpty();
    }
}

inline hkcdConvexCellsCollection::PolygonId hkcdConvexCellsCollection::Cell::getBoundaryPolygonId(int i) const {
    return PolygonId((&m_flags)[i + 1] & 0x1FFFFFFF);
}

inline void hkcdConvexCellsCollection::Cell::setBoundaryPolygonId(int i, PolygonId polygonId) {
    unsigned int *data = &m_flags;
    const int index = i + 1;
    data[index] &= ~0x1FFFFFFF;
    data[index] |= polygonId.value() & 0x1FFFFFFF;
}

inline const hkcdConvexCellsCollection::Cell &hkcdConvexCellsCollection::getCell(CellId cellId) const {
    return reinterpret_cast<const Cell &>(m_storage[cellId.value()]);
}

inline hkcdConvexCellsCollection::Cell &hkcdConvexCellsCollection::accessCell(CellId cellId) {
    return reinterpret_cast<Cell &>(m_storage[cellId.value()]);
}

inline int hkcdConvexCellsCollection::getNumBoundaryPolygons(CellId cellId) const {
    const int *data = &m_storage[cellId.value() + 1];
    int numInts = 0;
    while (!(data[numInts++] & hkcdPlanarGeometryPrimitives::COLLECTION_PAYLOAD_END)) {
    }
    return numInts - 1;
}

inline hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::getFirstCellId() const {
    return CellId(getNextAllocatedAddress(0));
}

inline hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::getLastCellId() const {
    return CellId(getPrevAllocatedAddress(m_storage.getSize() - sizeof(Block) / sizeof(int)));
}

inline hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::getNextCellId(CellId cellId) const {
    return CellId(getNextAllocatedAddress(cellId.value()));
}

inline hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::getPrevCellId(CellId cellId) const {
    return CellId(getPrevAllocatedAddress(cellId.value()));
}

inline hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::allocCell(int numBoundaryPolygons) {
    unsigned int size = hkMath::max2<unsigned int>(sizeof(Cell) / sizeof(int) + numBoundaryPolygons, sizeof(Block) / sizeof(int));
    const CellId cellId(blockAlloc(size));
    Cell &cell = accessCell(cellId);
    cell.m_flags = 0;
    (&cell.m_flags)[numBoundaryPolygons] |= hkcdPlanarGeometryPrimitives::COLLECTION_PAYLOAD_END;
    return cellId;
}

inline void hkcdConvexCellsCollection::freeCell(CellId cellId) {
    blockFree(cellId.value());
}
