#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerstringptrlayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"

unsigned __int64 hkTrackerStringPtrLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                          hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    return 8;
}
