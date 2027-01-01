#pragma once

template <int T> struct BSIntToType;
namespace BSTLocklessQueue { template <class T, int U, int V> class PtrMultiProdCons; template <class T, int U> class PtrSingleProdCons; }

namespace BSTLocklessQueue {

template <class T, int U>
class PtrSingleProdCons {
public:
    PtrSingleProdCons();
    void Clear();
    bool IsEmpty() const;
    int GetNumElements() const;
    void Add(T * element);
    bool TryAdd(T *);
    T * Next();
private:
    T * QueueA[U];
    volatile unsigned int uiQueueStart;
    volatile unsigned int uiQueueEnd;
};

template <class T, int U, int V>
class PtrMultiProdCons {
public:
    PtrMultiProdCons();
    void Clear();
    bool IsEmpty() const;
    int GetNumElements() const;
    void Sync(BSIntToType<0>);
    void Sync(BSIntToType<1>);
    void Add(T * apElement);
    bool TryAdd(T * apElement);
    T * Next();
private:
    T * QueueA[U];
    volatile unsigned int uiQueueStart;
    volatile unsigned int uiQueueFetched;
    volatile unsigned int uiQueueEnd;
    volatile unsigned int uiQueueAlloced;
};

template <class T, class U, int V, int W>
class ObjQueueBase {
public:
    U * AllocObject();
    void FreeObject(U * apObj);
    void Produce(U * apObj);
    U * Consume();
    bool AllocAndProduce(const U & apObj);
    int GetNumQueuedElements() const;
    int GetNumFreeElements() const;
    unsigned int QObjectIndex(const U * apObj) const;
    // TODO ObjQueueBase: its parameters differ between instantiations
private:
    U ObjectA[V];
    T Queued;
    T Free;
};

template <class T, int U>
class ObjSingleProdCons : public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrSingleProdCons<T, DEPENDENT>, T, U, DEPENDENT> {
};

template <class T, int U, int V>
class ObjMultiProdCons : public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, DEPENDENT, 0>, T, U, 0> {
};

}  // namespace BSTLocklessQueue
