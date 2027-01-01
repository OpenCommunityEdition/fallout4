#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapecinfo.h"

int hknpDefaultCompressedMeshShapeCinfo::getNumVertices() const {
    if (m_geometry)
        return m_geometry->m_vertices.getSize();
    return 0;
}

int hknpDefaultCompressedMeshShapeCinfo::getNumTriangles() const {
    if (m_geometry)
        return m_geometry->m_triangles.getSize();
    return 0;
}

void hknpDefaultCompressedMeshShapeCinfo::getVertex(int vi, hkVector4f &vertexOut) const {
    vertexOut.m_quad = m_geometry->m_vertices[vi].m_quad;
}

unsigned short hknpDefaultCompressedMeshShapeCinfo::getTriangleShapeTag(int index) const {
    return m_geometry->m_triangles[index].m_material;
}

int hknpDefaultCompressedMeshShapeCinfo::getNumConvexShapes() const {
    return m_numConvexShapes;
}

const hknpShapeInstance &hknpDefaultCompressedMeshShapeCinfo::getConvexShape(int aiValue) const {
    return m_convexShapes[aiValue];
}

unsigned short hknpDefaultCompressedMeshShapeCinfo::getConvexShapeTag(int aiValue) const {
    return m_convexShapes[aiValue].getShapeTag();
}
