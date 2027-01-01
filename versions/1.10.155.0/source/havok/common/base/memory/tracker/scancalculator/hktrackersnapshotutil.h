#pragma once
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"

class hkMemoryAllocator;
class hkTrackerLayoutCalculator;
class hkTrackerScanSnapshot;
class hkTrackerSnapshot;

class hkTrackerSnapshotUtil {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    static hkTrackerScanSnapshot *createSnapshot(const hkTrackerSnapshot &, hkTrackerLayoutCalculator *);
    static hkTrackerScanSnapshot *createSnapshot(hkMemoryAllocator *);
    static hkTrackerScanSnapshot *createSnapshot();
};
