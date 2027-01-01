#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/scenedata/graph/hkxnode.h"
#include "havok/common/scenedata/scene/hkxscene.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkResult hkxScene::getFullPathToNode(const hkxNode *apHkxNode, hkArray<const hkxNode *, hkContainerHeapAllocator> &arArray) const {
    return m_rootNode->getPathToNode(apHkxNode, arArray);
}
