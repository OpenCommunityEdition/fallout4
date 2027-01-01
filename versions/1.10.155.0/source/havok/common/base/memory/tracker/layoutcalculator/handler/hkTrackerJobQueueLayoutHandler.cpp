#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerjobqueuelayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"

unsigned __int64 hkTrackerJobQueueLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                         hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    return 848;
}

unsigned __int64 hkTrackerJobQueueDynamicDataLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                                    hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    return 544;
}
