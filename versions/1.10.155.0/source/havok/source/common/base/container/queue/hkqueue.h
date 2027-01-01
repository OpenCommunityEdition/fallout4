#pragma once

class hkBool;

template <class T>
class hkQueue {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkQueue(int);
    hkQueue();
    ~hkQueue();
    void setCapacity(int);
    // TODO enqueue: void enqueue(const DEPENDENT &)
    // TODO enqueueInFront: void enqueueInFront(const DEPENDENT &)
    // TODO dequeue: void dequeue(DEPENDENT &)
    // TODO peek: void peek(DEPENDENT &)
    void clear();
    hkBool isEmpty() const;
    int getSize() const;
    int getCapacity() const;
    // TODO getData: const DEPENDENT * getData()
    // TODO getElement: const DEPENDENT & getElement(int)
    int _getHead() const;
    int _getTail() const;
private:
    void increaseCapacity();
    void releaseMemory();
    // TODO m_data: its type differs between instantiations, such as ?
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};
