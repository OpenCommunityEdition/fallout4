#pragma once
#include "havok/common/base/memory/tracker/hkmemorytracker.h"

class hkTrackerTypeInit;

class hkTrackerTypeInit {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkTrackerTypeInit(const hkMemoryTracker::TypeDefinition &);
    static void registerTypes(hkMemoryTracker *);
protected:
    static hkTrackerTypeInit * s_initLinkedList;
    const hkMemoryTracker::TypeDefinition & m_definition;  // 0x0
    hkTrackerTypeInit * m_next;  // 0x8
};
