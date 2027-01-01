#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkGeometryUtils::createGrid(const hkGeometryUtils::GridInput &input, hkGeometry *out, int defaultMaterial) {
    hkVector4f posX = input.m_origin;
    int baseVertex = out->m_vertices.getSize();
    out->m_vertices.reserve(baseVertex + input.m_numVertsX * input.m_numVertsY);
    out->m_triangles.reserve(out->m_triangles.getSize() + 2 * (input.m_numVertsY - 1) * (input.m_numVertsX - 1));
    for (int iValue = 0; iValue < input.m_numVertsX; ++iValue) {
        hkVector4f pos = posX;
        for (int y = 0; y < input.m_numVertsY; ++y) {
            *out->m_vertices.expandByUnchecked(1) = pos;
            if (iValue > 0 && y > 0) {
                int numY = input.m_numVertsY;
                int idx = baseVertex + iValue * numY + y;
                hkGeometry::Triangle *t = out->m_triangles.expandByUnchecked(1);
                t->m_material = defaultMaterial;
                t->m_a = idx;
                t->m_b = idx - 1;
                int prev = idx - numY;
                t->m_c = prev - 1;
                hkGeometry::Triangle *pTriangle = out->m_triangles.expandByUnchecked(1);
                pTriangle->m_a = prev - 1;
                pTriangle->m_b = prev;
                pTriangle->m_c = idx;
                pTriangle->m_material = defaultMaterial;
            }
            pos.add(input.m_stepY);
        }
        posX.add(input.m_stepX);
    }
}

hkGeometryUtils::Node::Triangle::Triangle(unsigned int a, unsigned int b, unsigned int c) {
    m_indices[0] = a;
    m_sortedIndices[0] = a;
    m_indices[1] = b;
    m_sortedIndices[1] = b;
    m_indices[2] = c;
    m_sortedIndices[2] = c;
    if (b < a) {
        m_sortedIndices[1] = a;
        m_sortedIndices[0] = b;
    }
    unsigned int middle = m_sortedIndices[1];
    if (c < middle) {
        m_sortedIndices[2] = middle;
        m_sortedIndices[1] = c;
    }
    if (m_sortedIndices[1] < m_sortedIndices[0]) {
        unsigned int uiValue = m_sortedIndices[1];
        m_sortedIndices[1] = m_sortedIndices[0];
        m_sortedIndices[0] = uiValue;
    }
}

hkGeometryUtils::Node::Node(unsigned int auiValue) : m_vertexIndex(auiValue) {}

bool hkGeometryUtils::Node::Edge::hasTriangleSameWinding(const hkGeometryUtils::Node::Triangle &triangle, int &triIndex) {
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); ++i) {
        if (triangle.m_indices[0] == m_triangles[i].m_indices[0] && triangle.m_indices[1] == m_triangles[i].m_indices[1]
            && triangle.m_indices[2] == m_triangles[i].m_indices[2]) {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}

bool hkGeometryUtils::Node::Edge::hasTriangleIgnoreWinding(const hkGeometryUtils::Node::Triangle &triangle, int &triIndex) {
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); ++i) {
        if (triangle.m_sortedIndices[0] == m_triangles[i].m_sortedIndices[0]
            && triangle.m_sortedIndices[1] == m_triangles[i].m_sortedIndices[1]
            && triangle.m_sortedIndices[2] == m_triangles[i].m_sortedIndices[2]) {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}

hkGeometryUtils::Node::Edge *hkGeometryUtils::Node::findEdge(unsigned int key) {
    __int64 count = m_edges.getSize();
    int index = 0;
    __int64 i = 0;
    if (count > 0) {
        const Edge *item = m_edges.begin();
        do {
            if (item->m_endpointIndex == key)
                return &m_edges[index];
            ++i;
            ++index;
            item = &item[1];
        } while (i < count);
    }
    return 0;
}

bool hkGeometryUtils::Node::checkForNonManifoldGeometry() const {
    __int64 count = m_edges.getSize();
    __int64 index = 0;
    if (count > 0) {
        const Edge *entry = m_edges.begin();
        do {
            if (entry->m_nonManifold)
                return false;
            ++index;
            ++entry;
        } while (index < count);
    }
    return true;
}

namespace {

bool hkTriangle_isDegenerate(const hkGeometry::Triangle &arTriangle) {
    return arTriangle.m_a == arTriangle.m_b || arTriangle.m_a == arTriangle.m_c || arTriangle.m_b == arTriangle.m_c;
}

}  // namespace

unsigned __int64 hashTriangle(const hkGeometry::Triangle &arTriangle) {
    return (static_cast<__int64>(arTriangle.m_a & 0x1FFFFF) << 21 | (arTriangle.m_b & 0x1FFFFF)) << 21 | (arTriangle.m_c & 0x1FFFFF);
}

unsigned int sortByKey::operator()(const triInfo &arTriInfo, const triInfo &arTriInfo2) {
    if (arTriInfo.m_key >= arTriInfo2.m_key && (arTriInfo.m_key != arTriInfo2.m_key || arTriInfo.m_index >= arTriInfo2.m_index))
        return 0;
    return 1;
}

unsigned int sortByIndex::operator()(const triInfo &arTriInfo, const triInfo &arTriInfo2) {
    return arTriInfo.m_index < arTriInfo2.m_index;
}
