#pragma once
#include <cstddef>
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

inline hknpConvexShape::hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass) : hknpShape(hknpCollisionDispatchType::CONVEX) {
    init(numVertices, radius, sizeOfBaseClass);
}

inline void *hknpConvexShape::allocateConvexShape(int numVertices, int sizeOfBaseClass, int &shapeSizeOut) {
    shapeSizeOut = calcConvexShapeSize(numVertices, sizeOfBaseClass);
    return hkMemoryRouter::getInstance().heap().blockAlloc(shapeSizeOut);
}

// The vertices begin at a multiple of 16 bytes behind the class.
inline int hknpConvexShape::calcConvexShapeSize(int numVertices, int sizeOfBaseClass) {
    const int sizeOfVertices = (numVertices >> 2) * 4 * static_cast<int>(sizeof(hkcdVertex));
    return (((sizeOfBaseClass + 15) & ~15) + 15 + ((sizeOfVertices + 15) & ~15)) & ~15;
}

inline hknpConvexShape *hknpConvexShape::createInPlace(int numVertices, float radius, unsigned char *buffer, int bufferSize, int sizeOfBaseClass) {
    hknpConvexShape *shape = new (buffer) hknpConvexShape(numVertices, radius, sizeOfBaseClass);
    shape->setMemorySizeAndFlags(0);
    return shape;
}

inline void hknpConvexShape::init(int numVertices, float radius, int sizeOfBaseClass) {
    m_flags.orWith(IS_CONVEX_SHAPE);
    m_convexRadius = radius;
    m_vertices._setSize(numVertices);
    m_vertices._setOffset(((sizeOfBaseClass + 15) & ~15) - static_cast<int>(offsetof(hknpConvexShape, m_vertices)));
}

inline void hknpConvexShape::calcAabbNoRadius(hkAabb &aabbOut) const {
    hkAabb aabb;
    aabb.setEmpty();
    const hkcdVertex *verts = m_vertices.begin();
    const int numVertices = m_vertices.getSize();
    for (int i = 0; i < numVertices; i += 4) {
        aabb.includePoint(verts[i]);
        aabb.includePoint(verts[i + 1]);
        aabb.includePoint(verts[i + 2]);
        aabb.includePoint(verts[i + 3]);
    }
    aabbOut = aabb;
}

inline void hknpConvexShape::calcAabbNoRadius(const hkTransformf &transform, hkAabb &aabbOut) const {
    hkAabb aabb;
    aabb.setEmpty();
    const hkcdVertex *verts = m_vertices.begin();
    const int numVertices = m_vertices.getSize();
    for (int i = 0; i < numVertices; i += 4) {
        hkMxVectorf<4> vertsMx;
        vertsMx.moveLoad(verts + i);
        hkMxVectorf<4> positions;
        hkMxVectorUtil::rotateDirection(reinterpret_cast<const hkMxVectorf<4> &>(transform), vertsMx, positions);
        aabb.includePoint(positions.getVector<0>());
        aabb.includePoint(positions.getVector<1>());
        aabb.includePoint(positions.getVector<2>());
        aabb.includePoint(positions.getVector<3>());
    }
    const hkVector4f &offset = transform.getTranslation();
    aabbOut.m_min.setAdd(aabb.m_min, offset);
    aabbOut.m_max.setAdd(aabb.m_max, offset);
}

// At most three vertices; where there are fewer, the others are the vertex 0.
inline void hknpConvexShape::convertVertexIdsToVertices(const unsigned char *ids, int numIds, hkcdVertex *verticesOut) const {
    static const unsigned char masks[] = {0, 0, 0, 0xFF, 0xFF, 0xFF};
    const hkcdVertex *vertices = m_vertices.begin();
    const int id0 = ids[0];
    const int id1 = ids[1] & masks[numIds + 1];
    const int id2 = ids[2] & masks[numIds];
    verticesOut[0] = vertices[id0];
    verticesOut[1] = vertices[id1];
    verticesOut[2] = vertices[id2];
}
