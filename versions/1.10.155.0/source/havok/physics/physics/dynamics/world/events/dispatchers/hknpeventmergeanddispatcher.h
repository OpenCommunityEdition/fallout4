#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/event/hknpcollideevents.h"
#include "havok/physics/physics/dynamics/world/events/hknpeventdispatcher.h"

class hkCommand;
class hknpWorld;
struct hkContainerHeapAllocator;

class hknpEventMergeAndDispatcher : public hknpEventDispatcher {
public:
    struct TriggerEventWithCount {
        TriggerEventWithCount(const hknpTriggerEvent &event, int count) : m_event(event), m_count(count) {}
        hknpTriggerEvent m_event;
        int m_count;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hknpEventMergeAndDispatcher);
    hknpEventMergeAndDispatcher(hknpWorld *);
    virtual void exec(const hkCommand &);
    virtual void flushRemainingEvents();
protected:
    hkArray<TriggerEventWithCount, hkContainerHeapAllocator> m_triggerEvents;
};
