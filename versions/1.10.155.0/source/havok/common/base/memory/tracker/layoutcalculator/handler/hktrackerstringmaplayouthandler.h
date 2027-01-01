#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/tracker/layoutcalculator/hktrackerlayoutcalculator.h"

class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeNode;
struct hkContainerTempAllocator;
struct hkTrackerLayoutBlock;
template <class T, class Allocator> class hkArray;

class hkTrackerStringMapLayoutHandler : public hkTrackerLayoutHandler {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkTrackerStringMapLayoutHandler);
    virtual void getReferences(hkTrackerLayoutBlock *, const void *, const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *, hkArray<const hkTrackerLayoutBlock *, hkContainerTempAllocator> &);
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode *, hkTrackerLayoutCalculator *);
};
