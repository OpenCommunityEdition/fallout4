#include "havok/behavior/utilities/generator/listener/hkbposestoringgeneratoroutputlistener.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

hkbPoseStoringGeneratorOutputListener::hkbPoseStoringGeneratorOutputListener() : m_dirty(true),
    m_nodeToIndexMap(new hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator>) {
}

void hkbPoseStoringGeneratorOutputListener::recomputeNodeToIndexMap() {
    m_nodeToIndexMap->clear();
    if (m_storedPoses.getSize()) {
        m_nodeToIndexMap->reserve(m_storedPoses.getSize());
        for (int i = 0; i < m_storedPoses.getSize(); ++i)
            m_nodeToIndexMap->insert(m_storedPoses[i]->m_node, i);
    }
    m_dirty = false;
}
