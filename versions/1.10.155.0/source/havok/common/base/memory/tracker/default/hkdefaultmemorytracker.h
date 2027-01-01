#pragma once
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

class hkClass;
class hkMemoryAllocator;
struct hkDefaultMemoryTrackerAllocator;
template <class T, class U> class hkArray;

struct hkDefaultMemoryTrackerAllocator {
    hkMemoryAllocator & get(void *);
    static hkMemoryAllocator * s_allocator;
};

class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    struct ClassAlloc {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkBool operator==(const hkDefaultMemoryTracker::ClassAlloc &) const;
        hkBool operator!=(const hkDefaultMemoryTracker::ClassAlloc &) const;
        const char * m_typeName;  // 0x0
        unsigned __int64 m_size;  // 0x8
        void * m_ptr;  // 0x10
        int m_flags;  // 0x18
    };
    typedef hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator> ClassAllocMapType;
    typedef hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator> DeletedMap;
    typedef hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator> CreatedMap;
    typedef hkArray<void *, hkDefaultMemoryTrackerAllocator> AllocArrayType;
    typedef hkStringMap<const hkMemoryTracker::TypeDefinition *, hkDefaultMemoryTrackerAllocator> NameTypeMap;
    static void * operator new(unsigned __int64, void *);
    static void operator delete(void *, unsigned __int64);
    static void operator delete(void *, void *);
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *);
    virtual void onDeleteReferencedObject(void *);
    virtual void onNewObject(const char *, unsigned __int64, void *);
    virtual void onDeleteObject(void *);
    virtual void onNewRaw(const char *, unsigned __int64, void *);
    virtual void onDeleteRaw(void *);
    virtual void addTypeDefinition(const hkMemoryTracker::TypeDefinition &);
    virtual void clearTypeDefinitions();
    virtual const hkMemoryTracker::TypeDefinition * findTypeDefinition(const char *);
    virtual unsigned __int64 getTypeDefinitions(const hkMemoryTracker::TypeDefinition **);
    const hkDefaultMemoryTracker::ClassAlloc * findClassAlloc(void *) const;
    void setAssertRemoveAlloc(const hkDefaultMemoryTracker::ClassAlloc *);
    const hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator> & getClassAllocations() const;
    virtual const hkClass * getClassType() const;
    hkBool isTrackingEnabled() const;
    void setTrackingEnabled(hkBool);
    void clearTrackingHistory();
    const hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator> & getDeletedMap() const;
    const hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator> & getCreatedMap() const;
    hkCriticalSection & getCriticalSection();
    hkDefaultMemoryTracker(hkMemoryAllocator *);
protected:
    hkDefaultMemoryTracker::ClassAlloc * _addClassAlloc(const char *, unsigned __int64, void *, int);
    void _removeClassAlloc(void *);
    hkBool m_trackingEnabled;  // 0x8
    hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator> m_deletedMap;  // 0x10
    hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator> m_createdMap;  // 0x20
    hkFreeList m_classAllocFreeList;  // 0x30
    hkPointerMap<void *, hkDefaultMemoryTracker::ClassAlloc *, hkDefaultMemoryTrackerAllocator> m_classAllocMap;  // 0xa0
    hkStringMap<const hkMemoryTracker::TypeDefinition *, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;  // 0xb0
    const hkDefaultMemoryTracker::ClassAlloc * m_assertOnRemove;  // 0xc8
    hkCriticalSection m_criticalSection;  // 0xd0
};
