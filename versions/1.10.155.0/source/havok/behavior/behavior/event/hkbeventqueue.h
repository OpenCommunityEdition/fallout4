#pragma once
#include "havok/source/common/base/container/queue/hkqueue.h"

class hkbEvent;
class hkbEventProperty;
class hkbEventQueue;
class hkbNode;
class hkbSymbolIdMap;

class hkbEventQueue {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbEventQueue(int);
    hkbEventQueue();
    bool isEmpty() const;
    int getSize() const;
    void enqueueWithInternalId(const hkbEventProperty &, hkbNode *, const hkbSymbolIdMap *);
    void enqueueWithInternalId(hkbEvent, const hkbSymbolIdMap *);
    void enqueueWithExternalId(hkbEvent);
    void enqueueAll(hkbEventQueue &);
    const hkbEvent dequeue();
    bool contains(const hkbEvent);
    void clear();
private:
    hkQueue<hkbEvent> m_queue;  // 0x0
};
