#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"

class hkOstream;
struct hkContainerHeapAllocator;
template <class KEY, class VAL, class Allocator> class hkPointerMap;
template <class KEY, class VAL> class hkPointerMultiMap;

class hkVdbStreamReportUtil {
public:
    typedef hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> ParentMap;
    typedef hkPointerMultiMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *> ChildMultiMap;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkVdbStreamReportUtil);
    static void generateReport(const hkTrackerScanSnapshot *, hkOstream &);
};
