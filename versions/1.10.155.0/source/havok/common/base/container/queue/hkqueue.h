#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

template <class T>
class hkQueue {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQueue);
    hkQueue(int capacity);
    hkQueue();
    ~hkQueue();
    void setCapacity(int capacity);
    void enqueue(const T &e);
    void enqueueInFront(const T &e);
    void dequeue(T &data);
    void peek(T &data) const;
    void clear();
    hkBool isEmpty() const;
    int getSize() const;
    int getCapacity() const;
    const T *getData() const;
    const T &getElement(int i) const;
    int _getHead() const;
    int _getTail() const;
private:
    void increaseCapacity();
    void releaseMemory();
    T *m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

#include "havok/common/base/container/queue/hkqueue.inl"
