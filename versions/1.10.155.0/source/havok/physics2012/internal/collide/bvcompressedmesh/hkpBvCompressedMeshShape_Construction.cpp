#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/physics2012/internal/collide/bvcompressedmesh/hkpbvcompressedmeshshape_construction.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace {

NeighborsQuery::NeighborsQuery(unsigned int auiValue, hkArray<unsigned int, hkContainerHeapAllocator> &arArray) : m_queriedKey(auiValue),
                               m_neighbors(arArray) {}

void NeighborsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &arNodeContext) {
    if (arNodeContext.m_node->getData() != m_queriedKey)
        m_neighbors.pushBack(arNodeContext.m_node->getData());
}

}  // namespace
