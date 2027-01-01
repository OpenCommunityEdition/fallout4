#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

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

}  // namespace hkgpIndexedMeshInternals

void hkgpIndexedMesh::appendFromGeometry(const hkGeometry &arGeometry) {
    for (int i = 0; i < arGeometry.m_triangles.getSize(); ++i)
        appendTriangle(arGeometry.m_triangles[i], i);
}
