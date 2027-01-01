#pragma once
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include <type_traits>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/IDeferredDeleter.h"

namespace QueueInternals {

// Empties the place of an item that was taken: smart pointers must let go of their object, plain data stays as it is.
template <class T, int bHasDestructor>
struct ClearItem {
    static void Run(T &arItem) {}
};

template <class T>
struct ClearItem<T, 1> {
    static void Run(T &arItem) { arItem = T(); }
};

}

// A queue without locks for Size items. More of them go into a list with a lock.
template <class T, int Size>
class QueueWithOverflow {
public:
    QueueWithOverflow() {}

    void Push(const T &aItem) {
        if (!ItemQueue.AllocAndProduce(aItem)) {
            BSAutoLock<BSSpinLock> lock(OverflowLock);
            OverflowA.Add(aItem);
        }
    }

    bool Pop(T &arItem) {
        bool bPopped = false;
        T *pItem = ItemQueue.Consume();
        if (pItem) {
            arItem = *pItem;
            QueueInternals::ClearItem<T, std::is_class<T>::value>::Run(*pItem);
            ItemQueue.FreeObject(pItem);
            bPopped = true;
        } else {
            BSAutoLock<BSSpinLock> lock(OverflowLock);
            if (!OverflowA.QEmpty()) {
                arItem = OverflowA.QFront();
                OverflowA.ClearFront(true);
                bPopped = true;
            }
        }
        return bPopped;
    }

    bool HasItems() const {
        bool bHasItems = ItemQueue.GetNumQueuedElements() > 0;
        if (!bHasItems)
            bHasItems = !OverflowA.QEmpty();
        return bHasItems;
    }
    unsigned int ItemCount() const { return ItemQueue.GetNumQueuedElements() + OverflowA.QSize(); }

private:
    QueueWithOverflow(const QueueWithOverflow<T, Size> &);
    QueueWithOverflow<T, Size> &operator=(const QueueWithOverflow<T, Size> &);

    BSTLocklessQueue::ObjMultiProdCons<T, Size, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;
};

// The three steps of a CleanupQueue. An item is processed, then cleaned up, then its remains are dealt with by PostCleanup. These
// policies are for queues that only let go of the item.
template <class QueuePolicy>
class DoNothingCleanupPolicy {
public:
    bool CleanupItem(const typename QueuePolicy::ItemType &aItem) { return true; }
};

enum ProcessResult {
    Success,
    Discard,
    EmptyQueue,
};

template <class QueuePolicy>
class DoNothingProcessPolicy {
public:
    bool Push(const typename QueuePolicy::ItemType &aItem) { return false; }
    ProcessResult ProcessNow(const typename QueuePolicy::ItemType &aItem, typename QueuePolicy::ItemType &arProcessedItem) const {
        arProcessedItem = aItem;
        return Success;
    }
    ProcessResult PopProcessedItem(typename QueuePolicy::ItemType &arItem) { return EmptyQueue; }

    bool HasItems() const { return false; }
    unsigned int ItemCount() const { return 0; }
    unsigned int QueueSize() const { return 0; }
};

template <class QueuePolicy>
class DoNothingPostCleanupPolicy {
public:
    bool Push(const typename QueuePolicy::ItemType &aItem) { return false; }
    bool Pop(typename QueuePolicy::ItemType &arItem) { return false; }
};

class IGCQueue {
public:
    virtual ~IGCQueue() {}

    // Takes one item a step further. False when there was nothing to do.
    virtual bool PumpQueue() = 0;
    virtual const char *GetName() const = 0;
    virtual bool HasItems() const = 0;
    virtual unsigned int ItemCount() const = 0;
    virtual unsigned int QueueSize() const = 0;
    virtual void PostCleanup() = 0;
};

// All the queues. The game's deferred deleter derives from it and pumps them, a little each frame.
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection> {
protected:
    virtual bool IsDeletingDefferred() const = 0;

public:
    IDDQueueCollection() {}
    ~IDDQueueCollection() {
        BSASSERT(467, QueuesToPumpA.QEmpty(), "Precondition: Should have removed all queues by now!");
        QueuesToPumpA.Clear(true);
    }

    void RegisterQueue(IGCQueue &arQueueToAdd);
    void UnregisterQueue(IGCQueue &arQueueToRemove);

    template <class T, class Queue>
    void AddToQueue(const T &aItem, Queue &arQueue) {
        if (IsDeletingDefferred())
            arQueue.Add(aItem);
        else
            arQueue.CleanupNow(aItem);
    }

protected:
    template <class Queue>
    void DeleteAllFromQueue(Queue &arQueue) {
        IGCQueue &rQueue = arQueue;
        while (rQueue.PumpQueue())
            ;
    }

    BSTArray<IGCQueue *, BSTArrayHeapAllocator> QueuesToPumpA;
};

// Objects of one kind that wait for their deletion. QueuePolicy has their type (ItemType), iQueueSize,
// iMemContext and QName.
template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue, public BSTSingletonSDM<CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy> > {
    typedef typename QueuePolicy::ItemType ItemType;
    friend class IDDQueueCollection;

public:
    CleanupQueue();
    virtual ~CleanupQueue();

private:
    CleanupQueue(const CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy> &);
    CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy> &
    operator=(const CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy> &);

    void Add(const ItemType &aItem);
    void CleanupNow(const ItemType &aItem);

    virtual bool PumpQueue();
    virtual const char *GetName() const { return QueuePolicy::QName(); }
    virtual bool HasItems() const { return ItemQueue.HasItems() || ItemProcessPolicy.HasItems(); }
    virtual unsigned int ItemCount() const { return ItemQueue.ItemCount() + ItemProcessPolicy.ItemCount(); }
    virtual unsigned int QueueSize() const { return QueuePolicy::iQueueSize + ItemProcessPolicy.QueueSize(); }
    virtual void PostCleanup();

    bool ProcessNextItem();
    bool CleanNextItem();

    QueueWithOverflow<ItemType, QueuePolicy::iQueueSize> ItemQueue;
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

#define CLEANUP_QUEUE_TEMPLATE \
    template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
#define CLEANUP_QUEUE CleanupQueue<QueuePolicy, CleanupPolicy, ProcessPolicy, PostCleanupPolicy>

CLEANUP_QUEUE_TEMPLATE
CLEANUP_QUEUE::CleanupQueue() {
    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().RegisterQueue(*this);
}

CLEANUP_QUEUE_TEMPLATE
CLEANUP_QUEUE::~CleanupQueue() {
    while (ProcessNextItem())
        ;
    while (CleanNextItem())
        ;
    if (IDDQueueCollection::QInitialized())
        IDDQueueCollection::QInstance().UnregisterQueue(*this);
}

CLEANUP_QUEUE_TEMPLATE
void CLEANUP_QUEUE::Add(const ItemType &aItem) {
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(QueuePolicy::iMemContext), true, BS_FILE, 542);
    if (!ItemProcessPolicy.Push(aItem))
        ItemQueue.Push(aItem);
}

CLEANUP_QUEUE_TEMPLATE
void CLEANUP_QUEUE::CleanupNow(const ItemType &aItem) {
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(QueuePolicy::iMemContext), true, BS_FILE, 554);
    ItemType processedItem;
    if (ItemProcessPolicy.ProcessNow(aItem, processedItem) == Success) {
        if (!ItemCleanupPolicy.CleanupItem(processedItem))
            ItemQueue.Push(processedItem);
    }
}

CLEANUP_QUEUE_TEMPLATE
bool CLEANUP_QUEUE::PumpQueue() {
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(QueuePolicy::iMemContext), true, BS_FILE, 568);
    bool bRetVal = ProcessNextItem();
    bRetVal = CleanNextItem() || bRetVal;
    return bRetVal;
}

CLEANUP_QUEUE_TEMPLATE
void CLEANUP_QUEUE::PostCleanup() {
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(QueuePolicy::iMemContext), true, BS_FILE, 611);
    ItemType item;
    while (ItemPostCleanupPolicy.Pop(item))
        ItemQueue.Push(item);
}

CLEANUP_QUEUE_TEMPLATE
bool CLEANUP_QUEUE::ProcessNextItem() {
    ItemType processedItem;
    ProcessResult eResult = ItemProcessPolicy.PopProcessedItem(processedItem);
    if (eResult == Success)
        ItemQueue.Push(processedItem);
    return eResult != EmptyQueue;
}

CLEANUP_QUEUE_TEMPLATE
bool CLEANUP_QUEUE::CleanNextItem() {
    ItemType item;
    bool bPopped = ItemQueue.Pop(item);
    if (bPopped && !ItemCleanupPolicy.CleanupItem(item))
        ItemPostCleanupPolicy.Push(item);
    return bPopped;
}

#undef CLEANUP_QUEUE
#undef CLEANUP_QUEUE_TEMPLATE
