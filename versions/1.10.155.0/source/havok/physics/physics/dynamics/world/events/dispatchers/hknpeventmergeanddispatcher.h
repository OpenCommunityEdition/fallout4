#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"

class hkCommand;
class hknpWorld;
struct hkContainerHeapAllocator;

class hknpEventMergeAndDispatcher : public hknpEventDispatcher {
public:
    struct TriggerEventWithCount {
        TriggerEventWithCount(const hknpTriggerEvent &, int);
        hknpTriggerEvent m_event;  // 0x0
        int m_count;  // 0x1c
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpEventMergeAndDispatcher(hknpWorld *);
    virtual void exec(const hkCommand &);
    virtual void flushRemainingEvents();
protected:
    hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount, hkContainerHeapAllocator> m_triggerEvents;  // 0x58
};
