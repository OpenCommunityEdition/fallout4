#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"

class BSSpinLock;
class BSTArrayHeapAllocator;
template <class T, template <class> class U> class BSAutoLock;
template <class T> class BSTArrayIterator;
template <class T> class BSTEventSink;
template <class T> class BSTEventSource;
template <class T> struct BSAutoLockDefaultPolicy;

enum BSEventNotifyControl {
    Continue,
    Stop,
};

template <class T>
struct BSTEventSourceLockTypeTraits {
    typedef BSSpinLock LockType;
};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};

template <class T>
class BSTEventSource {
public:
    typedef BSTArray<BSTEventSink<T> *, BSTArrayHeapAllocator> SinkArray;
    typedef BSTArrayIterator<BSTEventSink<T> *> Iterator;
    typedef BSSpinLock LockType;
    typedef BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> AutoLockType;
    BSTEventSource();
    void RegisterSink(BSTEventSink<T> * pSink);
    void UnregisterSink(BSTEventSink<T> * pSink);
    void Notify(const T & arEvent);
protected:
    unsigned int QNumSinks() const;
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T> *, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T> *, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T> *, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};
