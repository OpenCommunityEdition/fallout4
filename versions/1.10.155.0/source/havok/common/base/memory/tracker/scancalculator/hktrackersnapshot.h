#pragma once
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/memory/system/util/hkmemorysnapshot.h"

class hkBool;
class hkMemoryAllocator;
class hkMemorySystem;
class hkTrackerSnapshot;
struct hkResult;

class hkTrackerSnapshot {
public:
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    hkResult init(hkMemorySystem *, hkDefaultMemoryTracker *);
    hkResult checkConsistent() const;
    const hkDefaultMemoryTracker::ClassAlloc * findClassAllocation(const void *) const;
    const hkMemorySnapshot::Allocation * findAllocationForClassAllocation(const hkDefaultMemoryTracker::ClassAlloc &);
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> & getClassAllocs();
    const hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> & getClassAllocs() const;
    void orderClassAllocs();
    const hkMemorySnapshot & getRawSnapshot() const;
    void swap(hkTrackerSnapshot &);
    const char * getMemorySystemStatistics() const;
    hkBool operator==(const hkTrackerSnapshot &) const;
    hkBool operator!=(const hkTrackerSnapshot &) const;
    hkTrackerSnapshot(const hkTrackerSnapshot &);
    hkTrackerSnapshot(hkMemoryAllocator *);
    hkTrackerSnapshot();
    ~hkTrackerSnapshot();
protected:
    hkMemoryAllocator * m_mem;  // 0x0
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;  // 0x8
    hkMemorySnapshot m_rawSnapshot;  // 0x18
    hkArrayBase<char> m_memSysStatistics;  // 0x78
};
