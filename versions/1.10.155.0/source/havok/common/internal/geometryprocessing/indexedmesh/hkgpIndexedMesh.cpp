#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace hkgpIndexedMeshInternals {

unsigned int TriangleSortLess::operator()(const hkgpIndexedMeshDefinitions::Triangle *apTriangle, const hkgpIndexedMeshDefinitions::Triangle *apTriangle2) {
    return apTriangle->m_index < apTriangle2->m_index;
}

RingCollector::RingCollector(hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator> &arArray) : m_ring(arArray), m_cardinality(0) {}

}  // namespace hkgpIndexedMeshInternals
