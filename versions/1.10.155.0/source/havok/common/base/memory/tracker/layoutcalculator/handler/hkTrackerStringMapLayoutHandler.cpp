#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringmaplayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"

unsigned __int64 hkTrackerStringMapLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                          hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    return 24;
}
