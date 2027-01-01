#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/tracker/hkmemorytracker.h"

class hkTrackerTypeInit;

class hkTrackerTypeInit {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkTrackerTypeInit);
    hkTrackerTypeInit(const hkMemoryTracker::TypeDefinition &);
    static void registerTypes(hkMemoryTracker *);
protected:
    static hkTrackerTypeInit *s_initLinkedList;
    const hkMemoryTracker::TypeDefinition &m_definition;
    hkTrackerTypeInit *m_next;
};
