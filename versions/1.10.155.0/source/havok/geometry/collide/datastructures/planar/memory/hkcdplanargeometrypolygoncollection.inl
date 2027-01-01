#pragma once

// After the polygon come pairs of ints, the plane and the first vertex of every edge.
inline hkcdPlanarGeometryPolygonCollection::PlaneId hkcdPlanarGeometryPolygonCollection::Polygon::getSupportPlaneId() const {
    return PlaneId(m_supportId & 0x1FFFFFFF);
}

inline void hkcdPlanarGeometryPolygonCollection::Polygon::setSupportPlaneId(PlaneId planeId) {
    m_supportId &= ~0x1FFFFFFF;
    m_supportId |= planeId.value() & 0x1FFFFFFF;
}

inline hkcdPlanarGeometryPolygonCollection::PlaneId hkcdPlanarGeometryPolygonCollection::Polygon::getBoundaryPlaneId(int i) const {
    return PlaneId((&m_supportId)[2 * i + 1] & 0x1FFFFFFF);
}

inline void hkcdPlanarGeometryPolygonCollection::Polygon::setBoundaryPlaneId(int i, PlaneId planeId) {
    unsigned int *data = &m_supportId;
    const int index = 2 * i + 1;
    data[index] &= ~0x1FFFFFFF;
    data[index] |= planeId.value() & 0x1FFFFFFF;
}

inline hkcdPlanarGeometryPolygonCollection::VertexId hkcdPlanarGeometryPolygonCollection::Polygon::getVertexId(int i) const {
    return VertexId((&m_supportId)[2 * i + 2] & 0x1FFFFFFF);
}

inline void hkcdPlanarGeometryPolygonCollection::Polygon::setVertexId(int i, VertexId vertexId) {
    unsigned int *data = &m_supportId;
    const int index = 2 * i + 2;
    data[index] &= ~0x1FFFFFFF;
    data[index] |= vertexId.value() & 0x1FFFFFFF;
}

inline const hkcdPlanarGeometryPolygonCollection::Polygon &hkcdPlanarGeometryPolygonCollection::getPolygon(PolygonId polygonId) const {
    return reinterpret_cast<const Polygon &>(m_storage[polygonId.value()]);
}

inline hkcdPlanarGeometryPolygonCollection::Polygon &hkcdPlanarGeometryPolygonCollection::accessPolygon(PolygonId polygonId) {
    return reinterpret_cast<Polygon &>(m_storage[polygonId.value()]);
}

inline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::alloc(PlaneId supportPlaneId, unsigned int materialId, int numBounds) {
    const int numBoundaryInts = 2 * numBounds;
    unsigned int size = hkMath::max2<unsigned int>(sizeof(Polygon) / sizeof(int) + numBoundaryInts, sizeof(Block) / sizeof(int));
    const PolygonId polygonId(blockAlloc(size));
    Polygon &polygon = accessPolygon(polygonId);
    polygon.setMaterialId(materialId);
    polygon.setSupportPlaneId(supportPlaneId);
    reinterpret_cast<unsigned int *>(&polygon)[numBoundaryInts + 3] |= hkcdPlanarGeometryPrimitives::COLLECTION_PAYLOAD_END;
    return polygonId;
}

inline void hkcdPlanarGeometryPolygonCollection::freePolygon(PolygonId polygonId) {
    blockFree(polygonId.value());
}

inline int hkcdPlanarGeometryPolygonCollection::getNumBoundaryPlanes(PolygonId polygonId) const {
    const int *data = &m_storage[polygonId.value() + 3];
    int numInts = 0;
    for (; !(data[numInts] & hkcdPlanarGeometryPrimitives::COLLECTION_PAYLOAD_END); numInts += 2) {
    }
    return numInts >> 1;
}

inline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::getFirstPolygonId() const {
    return PolygonId(getNextAllocatedAddress(0));
}

inline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::getLastPolygonId() const {
    return PolygonId(getPrevAllocatedAddress(m_storage.getSize() - sizeof(Block) / sizeof(int)));
}

inline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::getNextPolygonId(PolygonId polygonId) const {
    return PolygonId(getNextAllocatedAddress(polygonId.value()));
}

inline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::getPrevPolygonId(PolygonId polygonId) const {
    return PolygonId(getPrevAllocatedAddress(polygonId.value()));
}
