#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerpadspulayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkTrackerPadSpuLayoutHandler::getReferences(hkTrackerLayoutBlock *apTrackerLayoutBlock, const void *apBuffer,
                                                 const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                 hkTrackerLayoutCalculator *apTrackerLayoutCalculator,
                                                 hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &arArray) {
    apTrackerLayoutCalculator->getReferencesRecursive(apTrackerLayoutBlock, apBuffer, apTrackerTypeTreeNode->m_contains, arArray);
}

unsigned __int64 hkTrackerPadSpuLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                       hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    return 8;
}
