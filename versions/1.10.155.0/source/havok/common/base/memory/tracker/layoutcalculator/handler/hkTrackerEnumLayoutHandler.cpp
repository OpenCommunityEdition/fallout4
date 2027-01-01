#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerenumlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkTrackerEnumLayoutHandler::getReferences(hkTrackerLayoutBlock *apTrackerLayoutBlock, const void *apBuffer,
                                               const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                               hkTrackerLayoutCalculator *apTrackerLayoutCalculator,
                                               hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &arArray) {}
