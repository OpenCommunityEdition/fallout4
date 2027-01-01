#pragma once
#include "bscore/bstsmallarray.h"
#include "bsmain/iomanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class QueuedFile;
template <class T, int U> class BSQueuedResourceCollection;
template <class T> class BSAutoQueuedResourceCollection;
template <class T> struct BSTSmartPointerGamebryoRefCount;
namespace BSResource { template <class T, class U> class Entry; }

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
    void SetWarnOnError(bool abTF);
    bool QWarnOnError() const;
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

template <class T, int U>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    struct HandleEntry {
        HandleEntry(typename BSQueuedResourceCollection<T, U>::HandleEntry && aRhs);
        HandleEntry(BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<typename T::FactoryType, T>::CArgs>, T> && amHandle, BSFixedString && amName);
        HandleEntry();
        typename BSQueuedResourceCollection<T, U>::HandleEntry & operator=(typename BSQueuedResourceCollection<T, U>::HandleEntry &&);
        ~HandleEntry();
        BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<typename T::FactoryType, T>::CArgs>, T> Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
    typedef BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<typename T::FactoryType, T>::CArgs>, T> HandleType;
    typedef BSTSmallArray<typename BSQueuedResourceCollection<T, U>::HandleEntry, U> HandleCollection;
protected:
    virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<typename T::FactoryType, T>::CArgs>, T> &, const BSFixedString &, BSResource::ErrorCode);
private:
    BSQueuedResourceCollection(const BSQueuedResourceCollection<T, U> &);
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile * apParent, bool abPausable);
    BSQueuedResourceCollection();
    void Add(BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<typename T::FactoryType, T>::CArgs>, T> && amHandle);
    void Add(BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<typename T::FactoryType, T>::CArgs>, T> && amHandle, bool abBusy, BSFixedString && amName);
    virtual void GenerateKey();
protected:
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
    BSTSmallArray<typename BSQueuedResourceCollection<T, U>::HandleEntry, U> & QRequestedHandles();
    const BSTSmallArray<typename BSQueuedResourceCollection<T, U>::HandleEntry, U> & QRequestedHandles() const;
    virtual void DoRegisterPostFlush();
    virtual unsigned int DoGetBusyHandleCount();
    virtual void DoClearHandles();
    void ForceLoad();
    virtual void DoForceLoad();
private:
    BSQueuedResourceCollection<T, U> & operator=(const BSQueuedResourceCollection<T, U> &);
    BSTSmallArray<typename BSQueuedResourceCollection<T, U>::HandleEntry, U> HandlesA;
    unsigned int BusyList;
};

template <class T>
class BSAutoQueuedResourceCollection {
public:
    typedef BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> PointerType;
    // TODO typedef BSResource::RHandleType<BSResource::Entry<DEPENDENT, BSResource::EntryDBTraits<DEPENDENT, BSResource::EntryDB<DEPENDENT> >::CArgs>, BSResource::EntryDB<DEPENDENT> > HandleType
    virtual ~BSAutoQueuedResourceCollection();
private:
    BSAutoQueuedResourceCollection(const BSAutoQueuedResourceCollection<T> &);
    BSAutoQueuedResourceCollection(const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &);
public:
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile * apParent);
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> & operator->();
    // TODO operator*: DEPENDENT & operator*()
    IO_TASK_PRIORITY QPriority() const;
    QueuedFile * QParent() const;
private:
    BSAutoQueuedResourceCollection<T> & operator=(const BSAutoQueuedResourceCollection<T> &);
protected:
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile * pParent;
    IO_TASK_PRIORITY ePriority;
};
