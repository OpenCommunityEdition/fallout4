#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/common/base/container/queue/hkqueue.h"

class hkbEvent;
class hkbEventProperty;
class hkbEventQueue;
class hkbNode;
class hkbSymbolIdMap;

class hkbEventQueue {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbEventQueue);
    hkbEventQueue(int);
    hkbEventQueue() {}
    bool isEmpty() const { return m_queue.getSize() == 0; }
    int getSize() const { return m_queue.getSize(); }
    void enqueueWithInternalId(const hkbEventProperty &, hkbNode *, const hkbSymbolIdMap *);
    void enqueueWithInternalId(hkbEvent, const hkbSymbolIdMap *);
    void enqueueWithExternalId(hkbEvent aHkbEvent) { m_queue.enqueue(aHkbEvent); }
    void enqueueAll(hkbEventQueue &);
    const hkbEvent dequeue();
    bool contains(const hkbEvent);
    void clear() { m_queue.clear(); }
private:
    hkQueue<hkbEvent> m_queue;  // 0x0
};
