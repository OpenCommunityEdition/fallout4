#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.local.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

namespace hkgpIndexedMeshInternals {

unsigned int TriangleSortLess::operator()(const hkgpIndexedMeshDefinitions::Triangle *apTriangle,
                                        const hkgpIndexedMeshDefinitions::Triangle *apTriangle2) {
    return apTriangle->m_index < apTriangle2->m_index;
}

void DefaultEdgeCollapseInterface::bind(hkgpIndexedMeshDefinitions::Edge aEdge, hkgpIndexedMeshDefinitions::Edge aEdge2) {}

bool DefaultEdgeCollapseInterface::validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> &arArrayBase,
                                                    const hkgpIndexedMeshDefinitions::Vertex *apVertex,
                                                    const hkgpIndexedMeshDefinitions::Vertex *apVertex2) {
    return true;
}

void DefaultEdgeCollapseInterface::removeVertex(hkgpIndexedMeshDefinitions::Vertex *apVertex) {}

void DefaultEdgeCollapseInterface::removeTriangle(hkgpIndexedMeshDefinitions::Triangle *apTriangle) {}

RingCollector::RingCollector(hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &arArray) : m_ring(arArray),
                             m_cardinality(0) {}

bool RingCollector::operator()(const hkgpIndexedMeshDefinitions::Edge &arEdge) {
    ++m_cardinality;
    m_ring.pushBack(arEdge.triangle());
    return true;
}

void RingCollector::appendTriangle(hkgpIndexedMeshDefinitions::Triangle *apTriangle) {
    m_ring.pushBack(apTriangle);
}

}  // namespace hkgpIndexedMeshInternals

hkgpIndexedMesh::hkgpIndexedMesh() {
    hkgpIndexedMesh::reset();
}

void hkgpIndexedMesh::appendFromGeometry(const hkGeometry &arGeometry) {
    for (int i = 0; i < arGeometry.m_triangles.getSize(); ++i)
        appendTriangle(arGeometry.m_triangles[i], i);
}

void hkgpIndexedMesh::growStrip(hkgpIndexedMeshDefinitions::Edge root, hkArray<hkgpIndexedMeshDefinitions::Edge,
    hkContainerHeapAllocator> &strip, const hkgpIndexedMesh::StripConfig &config) const {
    int set = root.triangle()->m_material;
    strip.clear();
    strip.pushBack(root);
    root.triangle()->m_flags |= 0x10;
    while (strip.getSize() + 2 < config.m_maxLength) {
        if (strip.getSize() & 1)
            root = root.next().link();
        else
            root = root.prev().link();
        if (!root.triangle() || root.triangle()->m_flags & 0x10 || root.triangle()->m_material != set)
            break;
        strip.pushBack(root);
        root.triangle()->m_flags |= 0x10;
    }
}
