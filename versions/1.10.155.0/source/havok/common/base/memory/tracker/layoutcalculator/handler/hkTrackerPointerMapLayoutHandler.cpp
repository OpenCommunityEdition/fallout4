#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerpointermaplayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"

unsigned __int64 hkTrackerPointerMapLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                           hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    apTrackerTypeTreeNode->m_name == "hkPointerMultiMap";
    return 16;
}
