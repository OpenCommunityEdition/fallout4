#pragma once
#include "havok/common/base/memory/tracker/scancalculator/hktrackerscansnapshot.h"

class hkOstream;
struct hkContainerHeapAllocator;
template <class T, class U, class V> class hkPointerMap;
template <class T, class U> class hkPointerMultiMap;

class hkVdbStreamReportUtil {
public:
    typedef hkPointerMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *, hkContainerHeapAllocator> ParentMap;
    typedef hkPointerMultiMap<const hkTrackerScanSnapshot::Block *, const hkTrackerScanSnapshot::Block *> ChildMultiMap;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void generateReport(const hkTrackerScanSnapshot *, hkOstream &);
};
