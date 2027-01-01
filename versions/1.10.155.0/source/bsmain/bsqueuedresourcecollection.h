#pragma once
#include "bscore/bstsmallarray.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceutil.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

// A task that waits until the resources that it requested are loaded.
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify {
protected:
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush() = 0;
    virtual void DoClearHandles() = 0;
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY) = 0;
    virtual unsigned int DoGetBusyHandleCount() = 0;
    virtual void DoForceLoad() = 0;
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile * apParent, bool abPausable);
    BSQueuedResourceCollectionBase();
    QueuedFile * QParent() const;
    virtual void Cancel(BS_TASK_STATE aePreviousState, void * apTaskOwner);
    virtual void Requeue(IO_TASK_PRIORITY aeNewPriority);
    void SetWarnOnError(bool abTF) { bWarnOnError = abTF; }
    bool QWarnOnError() const { return bWarnOnError; }
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
protected:
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual bool DoOnNotify();
    virtual void DoOnFinalize();
    virtual void DoOnTaskFinished();
    bool RunRequeueOrPoll();
    bool RunRequeueOrForce();
private:
    virtual bool TryCompleteTask();
protected:
    unsigned int uiBusyCount;  // 0x78
    IO_TASK_PRIORITY ePreviousPriority;  // 0x7c
    bool bWarnOnError;  // 0x80
};

// Which files the tasks for a database read: part of the keys by which the tasks are sorted.
template <class DB>
struct BSResourceDBToIOFileIndex {
    static const IO_FILE_INDEX Result = IO_FILE_INDEX_MISC;
};

// The resources of one database. Those that are still loading are linked through their NextBusy.
template <class DB, int SMALL_SIZE>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    typedef typename DB::HandleType HandleType;

    struct HandleEntry {
    public:
        HandleEntry() : NextBusy(0xffffffff) {}
        HandleEntry(HandleType &&amHandle, BSFixedString &&amName) :
            Handle(std::move(amHandle)), Name(std::move(amName)), NextBusy(0xffffffff) {}
        HandleEntry(HandleEntry &&aRhs) : Handle(std::move(aRhs.Handle)), Name(std::move(aRhs.Name)), NextBusy(aRhs.NextBusy) {
            aRhs.NextBusy = 0xffffffff;
        }
        ~HandleEntry() {}

        HandleEntry &operator=(HandleEntry &&aRhs) {
            Handle = std::move(aRhs.Handle);
            Name = std::move(aRhs.Name);
            NextBusy = aRhs.NextBusy;
            return *this;
        }

        HandleType Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };

    typedef BSTSmallArray<HandleEntry, SMALL_SIZE> HandleCollection;

    BSQueuedResourceCollection() : BusyList(0xffffffff) {}
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent, bool abPausable) :
        BSQueuedResourceCollectionBase(aePriority, apParent, abPausable), BusyList(0xffffffff) {}

    void Add(HandleType &&amHandle, bool abBusy, BSFixedString &&amName) {
        if (amHandle) {
            unsigned int index = HandlesA.Add(HandleEntry(std::move(amHandle), std::move(amName)));
            if (abBusy) {
                ++uiBusyCount;
                HandlesA[index].NextBusy = BusyList;
                BusyList = index;
            }
        }
    }
    void Add(HandleType &&amHandle) { Add(std::move(amHandle), BSResource::QBusy(amHandle), BSFixedString()); }

    virtual void GenerateKey() {
        SetKey(BSResourceDBToIOFileIndex<DB>::Result, GetNextOffset(), GetPriority(), GetNextCounter());
    }

private:
    // Calls the functor with each resource that is still loading. Those that it returns true for do not count as busy any more.
    template <class FunctorType>
    unsigned int ProcessBusyHandles(const FunctorType &aFunctor) {
        unsigned int *curr = &BusyList;
        while (*curr != 0xffffffff) {
            if (BSResource::QBusy(HandlesA[*curr].Handle) && !aFunctor(HandlesA[*curr].Handle)) {
                curr = &HandlesA[*curr].NextBusy;
            } else {
                *curr = HandlesA[*curr].NextBusy;
                --uiBusyCount;
            }
        }
        return uiBusyCount;
    }

protected:
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority) {
        return ProcessBusyHandles([aeNewPriority](const HandleType &aHandle) -> bool {
            DB::QInstance().Reschedule(aHandle, aeNewPriority);
            return false;
        });
    }

    HandleCollection &QRequestedHandles() { return HandlesA; }
    const HandleCollection &QRequestedHandles() const { return HandlesA; }

    virtual void DoRegisterPostFlush() { DB::QInstance().RegisterPostFlushNotify(this, GetPriority()); }
    virtual unsigned int DoGetBusyHandleCount() {
        return ProcessBusyHandles([](const HandleType &) { return false; });
    }
    virtual void DoClearHandles() { HandlesA.Clear(true); }

    virtual void OnErrorImpl(const HandleType &, const BSFixedString &, BSResource::ErrorCode) {}

    void ForceLoad() {
        ProcessBusyHandles([](const HandleType &aHandle) -> bool {
            DB::QInstance().Force(aHandle);
            return true;
        });
        uiBusyCount = 0;
    }
    virtual void DoForceLoad() { ForceLoad(); }

private:
    BSQueuedResourceCollection(const BSQueuedResourceCollection<DB, SMALL_SIZE> &);
    BSQueuedResourceCollection<DB, SMALL_SIZE> &operator=(const BSQueuedResourceCollection<DB, SMALL_SIZE> &);

    HandleCollection HandlesA;
    unsigned int BusyList;
};

// Makes its collection when the first resource is added, and queues it at the end of the scope.
template <class CollectionType>
class BSAutoQueuedResourceCollection {
public:
    typedef BSTSmartPointer<CollectionType, BSTSmartPointerGamebryoRefCount> PointerType;
    typedef typename CollectionType::HandleType HandleType;

    template <class TaskType>
    BSAutoQueuedResourceCollection(TaskType *apCollection) :
        spCollection(apCollection), pParent(0), ePriority(static_cast<IO_TASK_PRIORITY>(apCollection->GetPriority())) {}
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent) : pParent(apParent), ePriority(aePriority) {}

    const PointerType &operator->() {
        if (!spCollection)
            spCollection = new CollectionType(ePriority, pParent);
        return spCollection;
    }

    CollectionType &operator*() {
        if (!spCollection)
            spCollection = new CollectionType(ePriority, pParent);
        return *spCollection;
    }

    virtual ~BSAutoQueuedResourceCollection() {
        if (spCollection)
            spCollection->QueueMe();
    }

    IO_TASK_PRIORITY QPriority() const { return ePriority; }
    QueuedFile *QParent() const { return pParent; }

private:
    BSAutoQueuedResourceCollection(const BSAutoQueuedResourceCollection<CollectionType> &);
    BSAutoQueuedResourceCollection<CollectionType> &operator=(const BSAutoQueuedResourceCollection<CollectionType> &);

protected:
    PointerType spCollection;
    QueuedFile *pParent;
    IO_TASK_PRIORITY ePriority;
};
