#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"

class BSTArrayHeapAllocator;
class IDDQueueCollection;
class IGCQueue;
struct BSTObjectArenaHeapAlloc;
template <class T, class U, class V, class W> class CleanupQueue;
template <class T, int U> class QueueWithOverflow;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace QueueInternals {

template <class T, int U>
struct ClearItem {
    static void Run(T & arItem);
};

}  // namespace QueueInternals

template <class T, int U>
class QueueWithOverflow {
    QueueWithOverflow(const QueueWithOverflow<T, U> &);
public:
    QueueWithOverflow();
    void Push(const T & aItem);
    bool Pop(T & arItem);
    bool HasItems() const;
    unsigned int ItemCount() const;
private:
    QueueWithOverflow<T, U> & operator=(const QueueWithOverflow<T, U> &);
    BSTLocklessQueue::ObjMultiProdCons<T, U, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

template <class T>
class DoNothingCleanupPolicy {
    // TODO CleanupItem: bool CleanupItem(const DEPENDENT &)
};

enum ProcessResult {
    Success,
    Discard,
    EmptyQueue,
};

template <class T>
class DoNothingProcessPolicy {
    // TODO Push: bool Push(const DEPENDENT &)
    // TODO ProcessNow: ProcessResult ProcessNow(const DEPENDENT &, DEPENDENT &)
    // TODO PopProcessedItem: ProcessResult PopProcessedItem(DEPENDENT &)
public:
    bool HasItems() const;
    unsigned int ItemCount() const;
    unsigned int QueueSize() const;
};

template <class T>
class DoNothingPostCleanupPolicy {
    // TODO Push: bool Push(const DEPENDENT &)
    // TODO Pop: bool Pop(DEPENDENT &)
};

class IGCQueue {
public:
    virtual ~IGCQueue();
    virtual bool PumpQueue() = 0;
    virtual const char * GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection> {
protected:
    virtual bool IsDeletingDefferred() const = 0;
public:
    IDDQueueCollection();
    ~IDDQueueCollection();
    void RegisterQueue(IGCQueue & arQueueToAdd);
    void UnregisterQueue(IGCQueue & arQueueToRemove);
protected:
    BSTArray<IGCQueue *, BSTArrayHeapAllocator> QueuesToPumpA;  // 0x8
};

template <class T, class U, class V, class W>
class CleanupQueue : public IGCQueue, public BSTSingletonSDM<CleanupQueue<T, U, V, W>, BSTSingletonSDMOpStaticBuffer> {
    CleanupQueue(const CleanupQueue<T, U, V, W> &);
public:
    CleanupQueue();
    virtual ~CleanupQueue();
private:
    CleanupQueue<T, U, V, W> & operator=(const CleanupQueue<T, U, V, W> &);
    // TODO Add: void Add(const DEPENDENT &)
    // TODO CleanupNow: void CleanupNow(const DEPENDENT &)
    virtual bool PumpQueue();
    virtual const char * GetName() const;
    virtual bool HasItems() const;
    virtual unsigned int ItemCount() const;
    virtual unsigned int QueueSize() const;
    virtual void PostCleanup();
    bool ProcessNextItem();
    bool CleanNextItem();
    // TODO ItemQueue: its type differs between instantiations, such as ?
    // TODO ItemCleanupPolicy: its type differs between instantiations, such as DoNothingCleanupPolicy<AnimationQueuePolicy>
    // TODO ItemProcessPolicy: its type differs between instantiations, such as DoNothingProcessPolicy<AnimationQueuePolicy>
    // TODO ItemPostCleanupPolicy: its type differs between instantiations, such as DoNothingPostCleanupPolicy<AnimationQueuePolicy>
};
