#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerflagslayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkTrackerFlagsLayoutHandler::getReferences(hkTrackerLayoutBlock *apTrackerLayoutBlock, const void *apBuffer,
                                                const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                hkTrackerLayoutCalculator *apTrackerLayoutCalculator,
                                                hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &arArray) {}

unsigned __int64 hkTrackerFlagsLayoutHandler::getSize(const hkTrackerTypeTreeNode *node, hkTrackerLayoutCalculator *calc) {
    const hkTrackerTypeTreeNode *pType = node->m_contains->m_next;
    return calc->calcTypeSize(pType);
}
