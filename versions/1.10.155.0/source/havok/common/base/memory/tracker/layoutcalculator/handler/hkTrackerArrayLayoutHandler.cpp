#include "havok/common/base/memory/tracker/layoutcalculator/handler/hktrackerarraylayouthandler.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"
#include "havok/common/base/reflection/typetree/hktrackertypetreenode.h"
#include "havok/common/base/types/hkbasetypes.h"

unsigned __int64 hkTrackerArrayLayoutHandler::getSize(const hkTrackerTypeTreeNode *apTrackerTypeTreeNode,
                                                      hkTrackerLayoutCalculator *apTrackerLayoutCalculator) {
    if (apTrackerTypeTreeNode->m_name == "hkInplaceArray")
        return apTrackerLayoutCalculator->calcTypeSize(apTrackerTypeTreeNode->m_contains) * apTrackerTypeTreeNode->m_contains->m_next->m_dimension + 16;
    apTrackerTypeTreeNode->m_name == "hkSmallArray";
    return 16;
}
