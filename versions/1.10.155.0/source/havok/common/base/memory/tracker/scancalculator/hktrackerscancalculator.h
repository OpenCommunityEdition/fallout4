#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTrackerLayoutCalculator;
class hkTrackerScanSnapshot;
class hkTrackerSnapshot;

class hkTrackerScanCalculator {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTrackerScanCalculator);
    hkTrackerScanSnapshot *createSnapshot(const hkTrackerSnapshot *, hkTrackerLayoutCalculator *);
protected:
    hkTrackerScanSnapshot *_createSnapshot(const hkTrackerSnapshot *, hkTrackerLayoutCalculator *);
    hkTrackerScanSnapshot *m_scanSnapshot;
};
