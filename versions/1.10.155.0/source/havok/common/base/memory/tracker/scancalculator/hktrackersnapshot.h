#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/system/util/hkmemorysnapshot.h"
#include "havok/common/base/memory/tracker/default/hkdefaultmemorytracker.h"

class hkBool;
class hkMemoryAllocator;
class hkMemorySystem;
class hkTrackerSnapshot;
struct hkResult;

class hkTrackerSnapshot {
public:
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    hkResult init(hkMemorySystem *, hkDefaultMemoryTracker *);
    hkResult checkConsistent() const;
    const hkDefaultMemoryTracker::ClassAlloc *findClassAllocation(const void *) const;
    const hkMemorySnapshot::Allocation *findAllocationForClassAllocation(const hkDefaultMemoryTracker::ClassAlloc &);
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> &getClassAllocs();
    const hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> &getClassAllocs() const;
    void orderClassAllocs();
    const hkMemorySnapshot &getRawSnapshot() const;
    void swap(hkTrackerSnapshot &);
    const char *getMemorySystemStatistics() const;
    hkBool operator==(const hkTrackerSnapshot &) const;
    hkBool operator!=(const hkTrackerSnapshot &) const;
    hkTrackerSnapshot(const hkTrackerSnapshot &);
    hkTrackerSnapshot(hkMemoryAllocator *);
    hkTrackerSnapshot();
    ~hkTrackerSnapshot();
protected:
    hkMemoryAllocator *m_mem;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
    hkMemorySnapshot m_rawSnapshot;
    hkArrayBase<char> m_memSysStatistics;
};
