#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerrefptrlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"

unsigned __int64 hkTrackerRefPtrLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                       hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    return 8;
}
