#pragma once
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/freelist/hkfreelist.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkMemoryAllocator;
struct hkDefaultMemoryTrackerAllocator;
template <class T, class Allocator> class hkArray;

struct hkDefaultMemoryTrackerAllocator {
    hkMemoryAllocator &get(void *) { return *s_allocator; }
    static hkMemoryAllocator *s_allocator;
};

extern const hkClass hkDefaultMemoryTrackerClass;

class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    struct ClassAlloc {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ClassAlloc);
        hkBool operator==(const ClassAlloc &) const;
        hkBool operator!=(const ClassAlloc &) const;
        const char *m_typeName;
        unsigned __int64 m_size;
        void *m_ptr;
        int m_flags;
    };
    typedef hkPointerMap<void *, ClassAlloc *, hkDefaultMemoryTrackerAllocator> ClassAllocMapType;
    typedef hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator> DeletedMap;
    typedef hkPointerMap<void *, ClassAlloc *, hkDefaultMemoryTrackerAllocator> CreatedMap;
    typedef hkArray<void *, hkDefaultMemoryTrackerAllocator> AllocArrayType;
    typedef hkStringMap<const hkMemoryTracker::TypeDefinition *, hkDefaultMemoryTrackerAllocator> NameTypeMap;
    HK_DECLARE_PLACEMENT_ALLOCATOR();
    virtual void onNewReferencedObject(const char *, unsigned __int64, void *);
    virtual void onDeleteReferencedObject(void *);
    virtual void onNewObject(const char *, unsigned __int64, void *);
    virtual void onDeleteObject(void *);
    virtual void onNewRaw(const char *, unsigned __int64, void *);
    virtual void onDeleteRaw(void *);
    virtual void addTypeDefinition(const hkMemoryTracker::TypeDefinition &);
    virtual void clearTypeDefinitions();
    virtual const hkMemoryTracker::TypeDefinition *findTypeDefinition(const char *);
    virtual unsigned __int64 getTypeDefinitions(const hkMemoryTracker::TypeDefinition **);
    const ClassAlloc *findClassAlloc(void *) const;
    void setAssertRemoveAlloc(const ClassAlloc *);
    const hkPointerMap<void *, ClassAlloc *, hkDefaultMemoryTrackerAllocator> &getClassAllocations() const;
    virtual const hkClass *getClassType() const { return &hkDefaultMemoryTrackerClass; }
    hkBool isTrackingEnabled() const;
    void setTrackingEnabled(hkBool);
    void clearTrackingHistory();
    const hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator> &getDeletedMap() const;
    const hkPointerMap<void *, ClassAlloc *, hkDefaultMemoryTrackerAllocator> &getCreatedMap() const;
    hkCriticalSection &getCriticalSection();
    hkDefaultMemoryTracker(hkMemoryAllocator *);
protected:
    ClassAlloc *_addClassAlloc(const char *, unsigned __int64, void *, int);
    void _removeClassAlloc(void *);
    hkBool m_trackingEnabled;
    hkPointerMap<void *, int, hkDefaultMemoryTrackerAllocator> m_deletedMap;
    hkPointerMap<void *, ClassAlloc *, hkDefaultMemoryTrackerAllocator> m_createdMap;
    hkFreeList m_classAllocFreeList;
    hkPointerMap<void *, ClassAlloc *, hkDefaultMemoryTrackerAllocator> m_classAllocMap;
    hkStringMap<const hkMemoryTracker::TypeDefinition *, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;
    const ClassAlloc *m_assertOnRemove;
    hkCriticalSection m_criticalSection;
};
