#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcesdirectory.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSResource/BSResourceEntryDB.h"

namespace BSResource {

class Location;
template <class FactoryType> class EntryDB;
template <class Traits> struct EntryDBBase;

// What the loading threads know of a database of entries, which are the resources of one kind: models, textures, animations.
class IEntryDB {
public:
    // Called after each entry that FlushLoads has loaded.
    struct NotifyLoadDone {
    public:
        virtual ~NotifyLoadDone() {}
        virtual void operator()() = 0;
    };

    // Called once all entries of a priority are loaded.
    class PostFlushNotify {
        template <class T> friend struct EntryQueue;

    public:
        PostFlushNotify();
        virtual ~PostFlushNotify();

        bool TryAbort();
        void Aborted();

    protected:
        virtual bool DoOnNotify() = 0;
        virtual void DoOnFinalize() = 0;

    private:
        unsigned int State;
        PostFlushNotify *pNext;
    };

    typedef void (*OnRequestQueuedCB)();
    typedef bool (*OnWaitHandleCB)();

    virtual ~IEntryDB();

    virtual void CancelLoads() = 0;
    virtual void FlushReleases() = 0;

private:
    virtual bool DoLoadIfSameOrBetter(unsigned int aPriority) = 0;
    virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo) = 0;
    virtual unsigned int UserFlush(NotifyLoadDone *apNotify, unsigned int aMaxPriority) = 0;

    static void NoOpRequestQueuedCB() {}
    static OnRequestQueuedCB &QRequestQueuedCB() {
        static OnRequestQueuedCB instance = NoOpRequestQueuedCB;
        return instance;
    }

public:
    IEntryDB();

    void RegisterPostFlushNotify(PostFlushNotify *apNotify, unsigned int aPriority);

    ErrorCode GetOrCreateStream(const char *apNameText, Location &arLocation, BSTSmartPointer<Stream> &arspStream);
    ErrorCode GetStream(const ID &arID, BSTSmartPointer<Stream> &arspStream) const;
    bool ExistsIn(const ID &arID) const;
    ErrorCode Refresh(const ID &arID, const BSTSmartPointer<Stream> &aspStream);

    void MergePrioritiesFromTo(unsigned int auiFrom, unsigned int auiTo);
    void FlushPostFlushNotify(unsigned int aPriority);
    unsigned int FlushLoads(NotifyLoadDone *apNotify, unsigned int auiMaxPriority);
    bool LoadIfSameOrBetter(unsigned int aPriority, bool abSignalPostFlushIfEmpty);

    static OnRequestQueuedCB SetRequestQueuedCB(OnRequestQueuedCB apCB);
    static OnWaitHandleCB SetThreadOnWaitHandleCB(OnWaitHandleCB apCB);

    static bool QIsPrimaryLoadingThread();
    static void SetPrimaryLoadingThreadID(unsigned int aThreadID);
    static bool QIsPrimaryLoadingThreadActive() { return bPrimaryLoadingThreadActive; }
    static void SetPrimaryLoadingThreadActive(bool abActive) { bPrimaryLoadingThreadActive = abActive; }
    static bool QCanRequestWait();

protected:
    static void OnRequestQueued() { QRequestQueuedCB()(); }
    static bool OnWaitHandle();

private:
    static unsigned int PrimaryLoadingThreadID;
    static bool bPrimaryLoadingThreadActive;
#ifdef BETAVERSION
    static bool bDisplayStallHazardWarning;
#endif

    EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;
#ifdef BETAVERSION
public:
    static bool QDisplayStallHazardWarning() { return bDisplayStallHazardWarning; }
    static void SetDisplayStallHazardWarning(bool);
#endif
};

// The changes of the state of an entry, which are the same for all databases.
struct EntryDBBaseUtil {
public:
    enum RequestAction {
        RA_NONE,
        RA_LOAD
    };
    enum LoadFromQueueAction {
        LFQA_NONE,
        LFQA_RELEASE,
        LFQA_LOAD
    };
    enum TryFailAction {
        TFA_NONE,
        TFA_RELEASE
    };

    EntryDBBaseUtil(bool abAllowDeadLoadSkipping) :
        pRootLocation(0), ResourcePriorityBase(8), bAllowDeadLoadSkipping(abAllowDeadLoadSkipping) {}

    ErrorCode RequestEntryAction(EntryBase *apEntry, RequestAction &arResult, unsigned int aPriority) const;
    ErrorCode DemandEntryAction(const char *apNameText, EntryBase *apEntry, BSTSmartPointer<Stream> &arspStream, RequestAction &arResult,
                                bool abSearchIfNoStream) const;
    static void PostDemandEntryAction(EntryBase *apEntry);
    static ErrorCode GetOrCreateEntryStream(EntryBase *apEntry, const char *apNameText, Location *apSearchLocation,
                                            BSTSmartPointer<Stream> &arspResult);
    LoadFromQueueAction LoadEntryFromQueueAction(const char *apNameText, EntryBase *apEntry, BSTSmartPointer<Stream> &arspStream,
                                                 bool abSkipIfBusy);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase *apEntry);
    static bool ReleaseEntryAction(EntryBase *apEntry);
    static ErrorCode RequestUserCreateAction(EntryBase *apEntry, const BSTSmartPointer<Stream> &aStream);
    static ErrorCode RequestUserCreateAction(EntryBase *apEntry);
    static RequestAction DemandUserCreateAction(EntryBase *apEntry);
    static TryFailAction TryFailEntryAction(EntryBase *apEntry);
    static TryFailAction ForceWaitAction(EntryBase *apEntry, IEntryDB &arIEntryDB);
    static bool WaitForEntry(EntryBase *apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB &arIEntryDB);

    unsigned int PriorityToResourcePriority(unsigned int aPriority) const { return (aPriority << 8) | ResourcePriorityBase; }

protected:
    ~EntryDBBaseUtil() {}

public:
    Location *pRootLocation;
    unsigned int ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

// What a factory can do is seen from its members; the other values are set by a specialization beside the factory.

// Whether its Create has a reference to the user flags of the entry as the last parameter.
template <class FactoryType>
struct FactorySetsFlags {
private:
    typedef char Yes;
    struct No {
        char c[2];
    };
    static Yes Test(void (*)(BSTSmartPointer<Stream> &, const char *, const typename FactoryType::ArgsType &,
                             typename FactoryType::StorageType &, unsigned int &));
    static No Test(...);

public:
    enum { Value = sizeof(Test(&FactoryType::Create)) == sizeof(Yes) };
};

// Whether it loads entries itself when a flush asks for them.
template <class FactoryType>
struct FactoryHasUserFlush {
private:
    typedef char Yes;
    struct No {
        char c[2];
    };
    template <unsigned int (*)(IEntryDB::NotifyLoadDone *, unsigned int)> struct Check;
    template <class T> static Yes Test(Check<&T::UserFlush> *);
    template <class T> static No Test(...);

public:
    enum { Value = sizeof(Test<FactoryType>(0)) == sizeof(Yes) };
};

// Whether it can wait for an entry itself.
template <class FactoryType>
struct FactoryHasUserWaitFor {
private:
    typedef char Yes;
    struct No {
        char c[2];
    };
    template <bool (*)(EntryBase *, unsigned int)> struct Check;
    template <class T> static Yes Test(Check<&T::UserWaitForEntry> *);
    template <class T> static No Test(...);

public:
    enum { Value = sizeof(Test<FactoryType>(0)) == sizeof(Yes) };
};

// Whether an entry that nobody wants any more when its turn comes is not loaded.
template <class FactoryType>
struct FactorySkipDeadLoads {
    enum { Value = 0 };
};

// How many requests can wait for the loading threads.
template <class FactoryType>
struct FactoryRequestQueueSize {
    enum { Value = 512 };
};

// How many calls of FlushReleases an entry without references outlives.
template <class FactoryType>
struct FactoryReleaseSteps {
    enum { Value = 32 };
};

// Holds a reference to an entry.
template <class T, class DB>
class RHandleType {
public:
    typedef T ObjectType;
    typedef RHandleType<T, DB> MyType;
    typedef DB MyDB;

private:
    static void Release(T *apEntry) {
        if (apEntry)
            MyDB::QInstance().Release(apEntry);
    }

    static T *Acquire(T *const &arpEntry) {
        T *pres = arpEntry;
        const_cast<T *&>(arpEntry) = 0;
        return pres;
    }

public:
    friend T *GetPtr(const RHandleType<T, DB> &arHandle) { return arHandle.pEntry; }
    T *GetPtr() const { return pEntry; }

    RHandleType() : pEntry(0) {}
    // Takes over the reference of its caller.
    RHandleType(T *apRhs) : pEntry(apRhs) {}
    // Like an auto_ptr, takes the reference of the other handle: see Entry::Replicate for another one.
    RHandleType(const RHandleType<T, DB> &arRhs) : pEntry(Acquire(arRhs.pEntry)) {}
    RHandleType(RHandleType<T, DB> &&arRhs) : pEntry(arRhs.pEntry) { arRhs.pEntry = 0; }
    ~RHandleType() { Release(pEntry); }

    RHandleType<T, DB> &operator=(T *apRhs) {
        if (apRhs != pEntry) {
            T *ptmp = pEntry;
            pEntry = apRhs;
            Release(ptmp);
        }
        return *this;
    }

    RHandleType<T, DB> &operator=(const RHandleType<T, DB> &arRhs) {
        if (arRhs.pEntry != pEntry) {
            T *ptmp = pEntry;
            pEntry = Acquire(arRhs.pEntry);
            Release(ptmp);
        }
        return *this;
    }

    RHandleType<T, DB> &operator=(RHandleType<T, DB> &&arRhs) {
        if (arRhs.pEntry != pEntry) {
            T *ptmp = pEntry;
            pEntry = arRhs.pEntry;
            arRhs.pEntry = ptmp;
        }
        return *this;
    }

    T &operator*() const { return *pEntry; }
    T *operator->() const {
        BSASSERT(383, pEntry, "Null pointer");
        return pEntry;
    }
    bool operator!() const { return pEntry == 0; }
    operator BSTSmartPointerPrivate::IfHelperType() const { return !*this ? 0 : &BSTSmartPointerPrivate::IfHelperDummy; }

    bool operator==(const RHandleType<T, DB> &arRhs) { return pEntry == arRhs.pEntry; }
    bool operator!=(const RHandleType<T, DB> &arRhs) { return pEntry != arRhs.pEntry; }
    bool operator==(const T *apRhs) { return pEntry == apRhs; }
    bool operator!=(const T *apRhs) { return pEntry != apRhs; }

private:
    T *pEntry;
};

// A database, and its factory: the struct that has the arguments and the data of an entry, and creates and destroys it.
// Handles name these traits, and need no definition of the factory for it: so there are no types here that come from it.
template <class Factory, class DB>
struct EntryDBTraits {
public:
    typedef Factory FactoryType;
    typedef DB DatabaseType;

    // What a request keeps until it is its turn.
    struct CArgs {
    public:
        CArgs() {}
        CArgs(BSFixedString &&aNameText, const typename Factory::ArgsType &arUserArgs) : UserArgs(arUserArgs), NameText(aNameText) {}
        CArgs(const CArgs &arRhs) : UserArgs(arRhs.UserArgs), NameText(arRhs.NameText) {}
        ~CArgs() {}

        const CArgs &operator=(const CArgs &arRhs) {
            UserArgs = arRhs.UserArgs;
            NameText = arRhs.NameText;
            return *this;
        }

        typename Factory::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

// The entries of a database, by name; the requests to load them; and those without references, which are released after some time.
template <class Traits>
struct EntryDBBase : protected EntryDBBaseUtil, private Traits::FactoryType {
public:
    typedef EntryDBBase<Traits> DBType;
    typedef typename Traits::FactoryType FactoryType;
    typedef typename FactoryType::ArgsType UserArgsType;
    typedef typename FactoryType::StorageType StorageType;
    typedef typename Traits::CArgs CArgsType;
    typedef Entry<StorageType, CArgsType> EntryType;
    typedef EntryQueue<EntryType> QueueType;
    typedef EntryBucketQueue<EntryType, FactoryReleaseSteps<FactoryType>::Value> ReleaseQueueType;
    typedef RHandleType<EntryType, typename Traits::DatabaseType> HandleType;
    typedef Streamer<HandleType, FactoryRequestQueueSize<FactoryType>::Value> StreamerType;
    typedef REntryCache<EntryCacheTraits<StorageType, CArgsType, DAP, 64> > ECType;

private:
    EntryDBBase(const EntryDBBase<Traits> &);
    EntryDBBase<Traits> &operator=(const EntryDBBase<Traits> &);

protected:
    EntryDBBase() : EntryDBBaseUtil(bParamC) {}
    ~EntryDBBase() {}

    void SetResourcePriorityBase(unsigned int aResourcePriorityBase) { ResourcePriorityBase = aResourcePriorityBase; }
    unsigned int PriorityToResourcePriority(unsigned int aPriority) const { return EntryDBBaseUtil::PriorityToResourcePriority(aPriority); }

    unsigned int CallUserFlush(IEntryDB::NotifyLoadDone *, unsigned int, BSIntToType<0>) { return 0; }
    unsigned int CallUserFlush(IEntryDB::NotifyLoadDone *apNotify, unsigned int aMaxPriority, BSIntToType<1>) {
        return FactoryType::UserFlush(apNotify, aMaxPriority);
    }

private:
    void QueueRelease(EntryType *apEntry) { ReleaseQueue.Push(apEntry, FactoryReleaseSteps<FactoryType>::Value - 1); }

public:
    // Gives a reference back.
    void Release(EntryType *apEntry) {
        if (ReleaseEntryAction(apEntry))
            QueueRelease(apEntry);
    }

    ErrorCode QueueToStreamer(const char *apNameText, EntryType *apEntry, unsigned int aPriority, const UserArgsType &arUserArgs);

private:
    void ReleaseEntry(EntryType *apEntry, unsigned int auiStep);

    void CallFactoryCreate(BSTSmartPointer<Stream> &arspCurr, const char *apNameText, const UserArgsType &arUserArgs, EntryType *apEntry,
                           BSIntToType<0>) {
        FactoryType::Create(arspCurr, apNameText, arUserArgs, apEntry->Data);
    }
    void CallFactoryCreate(BSTSmartPointer<Stream> &arspCurr, const char *apNameText, const UserArgsType &arUserArgs, EntryType *apEntry,
                           BSIntToType<1>) {
        FactoryType::Create(arspCurr, apNameText, arUserArgs, apEntry->Data, apEntry->UserFlags);
    }

    bool CallWaitForEntry(EntryType *apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB &arEntryDB, BSIntToType<0>) {
        return WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
    }
    bool CallWaitForEntry(EntryType *apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB &arEntryDB, BSIntToType<1>) {
        return FactoryType::UserWaitForEntry(apEntry, auiMaxPriority) || WaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB);
    }

    bool LoadEntryFromQueue(EntryType *apEntry, const CArgsType &arArgs, bool abSkipIfBusy);
    ErrorCode RequestEntry(const char *apNameText, EntryType *apEntry, HandleType &arResult, unsigned int aPriority,
                           const UserArgsType &arUserArgs);

protected:
    ErrorCode DemandEntry(const char *apNameText, EntryType *apEntry, HandleType &arResult, const UserArgsType &arUserArgs,
                          bool abSearchIfNoStream);
    void ForceLoadEntry(EntryType *apEntry);
    void ForceLoadEntry(EntryType *apEntry, IEntryDB &arIEntryDB);
    bool GetEntry(const ID &arNameID, EntryType *&arpEntry, bool abCreateIfNotExist);
    bool CachedGetAt(const ID &arNameID, EntryType *&arpEntry, bool abAllowFoundIfBusy);
    void OnWaitForEntry(EntryType *apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB &arEntryDB);

private:
    ErrorCode Request(const char *apNameText, const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority,
                      const UserArgsType &arUserArgs);
    ErrorCode Demand(const char *apNameText, const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist,
                     const UserArgsType &arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);
    void FlushLoadQueue();
    void FlushReleaseQueue() {
        ReleaseQueue.Process([this](EntryType *apEntry, unsigned int auiStep) { ReleaseEntry(apEntry, auiStep); });
    }
    void EmptyLoadQueue();

public:
    // A request is loaded in the background: EC_BUSY is the answer as long as it is not there.
    ErrorCode Request(const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority,
                      const UserArgsType &arUserArgs) {
        return Request(0, arNameID, arResult, abCreateIfNotExist, aPriority, arUserArgs);
    }
    ErrorCode Request(const char *apNameText, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority,
                      const UserArgsType &arUserArgs) {
        return Request(apNameText, ID(apNameText), arResult, abCreateIfNotExist, aPriority, arUserArgs);
    }

    template <class FunctorType>
    ErrorCode DirectoryForEachStream(unsigned int auiDirectoryID, const FunctorType &arFunctor);
    template <class FunctorType>
    ErrorCode DirectoryForEachID(unsigned int auiDirectoryID, const FunctorType &arFunctor);

    // A demand is loaded before the call returns.
    ErrorCode Demand(const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist, const UserArgsType &arUserArgs) {
        return Demand(0, arNameID, arResult, abCreateIfNotExist, arUserArgs);
    }
    ErrorCode Demand(const char *apNameNext, HandleType &arResult, bool abCreateIfNotExist, const UserArgsType &arUserArgs) {
        return Demand(apNameNext, ID(apNameNext), arResult, abCreateIfNotExist, arUserArgs);
    }

    ResourceState PollState(const ID &arNameID);
    ErrorCode RegisterAt(const ID &arNameID, const StorageType &arData, HandleType &arResult);

    template <class FunctorType>
    void CachedForEach(const FunctorType &aFunctor) {
        HandleType h;
        ECache.ForEach([&aFunctor, &h](const ID &aKey, EntryType *apEntry) -> BSContainer::ForEachResult {
            h = apEntry;
            return aFunctor(aKey, h);
        });
    }
    template <class FunctorType>
    void CachedForEach(FunctorType &aFunctor) {
        HandleType h;
        ECache.ForEach([&aFunctor, &h](const ID &aKey, EntryType *apEntry) -> BSContainer::ForEachResult {
            h = apEntry;
            return aFunctor(aKey, h);
        });
    }

    unsigned int QCachedSize() const { return ECache.QSize(); }
    void SetRootLocation(Location *apRootLocation) { pRootLocation = apRootLocation; }
    void MergeLoadQueueBucketsFromTo(unsigned int auiFrom, unsigned int auiTo) { EStreamer.Reschedule(auiFrom, auiTo); }
    void RescheduleEntry(EntryType *apEntry, unsigned int auiNew) { EStreamer.RescheduleEntry(apEntry, auiNew); }
    void ClearCache() { ECache.Clear(); }
    void Uncache(EntryType *apEntry) { ECache.Remove(apEntry); }
    void CancelEntry(EntryType *apEntry) {
        if (TryFailEntryAction(apEntry) == TFA_RELEASE)
            QueueRelease(apEntry);
    }

protected:
    static const bool bParamC = FactorySkipDeadLoads<FactoryType>::Value != 0;

    __declspec(align(128)) ECType ECache;
    __declspec(align(128)) StreamerType EStreamer;
    __declspec(align(128)) ReleaseQueueType ReleaseQueue;
};

template <class Traits>
ErrorCode EntryDBBase<Traits>::QueueToStreamer(const char *apNameText, EntryType *apEntry, unsigned int aPriority,
                                               const UserArgsType &arUserArgs) {
    CArgsType cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode eresult = EC_BUSY;
    bool bdone = EStreamer.Request(apEntry, aPriority, cargs);
    while (!bdone) {
        // The queue is full: this thread loads what is more urgent, or else this entry itself.
        if (PopIfSameOrBetter(popPriority, true)) {
            bdone = EStreamer.Request(apEntry, aPriority, cargs);
        } else {
            LoadEntryFromQueue(apEntry, cargs, false);
            eresult = (apEntry->QCtrl() & RS_MASK) == RS_AVAILABLE ? EC_NONE : EC_NOT_EXIST;
            bdone = true;
        }
    }
    return eresult;
}

template <class Traits>
void EntryDBBase<Traits>::ReleaseEntry(EntryType *apEntry, unsigned int auiStep) {
    EntryCacheTryReleaseResult eresult = ECache.TryRelease(apEntry, FactoryType::IsReleasable, false);
    if (eresult == ECTRR_SUCCESS || eresult == ECTRR_NOT_FOUND) {
        FactoryType::Destroy(apEntry->Data);
        ECache.Destroy(apEntry);
    } else {
        ReleaseQueue.PushAbsolute(apEntry, auiStep - 1);
    }
}

template <class Traits>
bool EntryDBBase<Traits>::LoadEntryFromQueue(EntryType *apEntry, const CArgsType &arArgs, bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char *pnameText = arArgs.NameText;
    bool bresult = false;
    LoadFromQueueAction eaction = LoadEntryFromQueueAction(pnameText, apEntry, pcurr, abSkipIfBusy);
    if (eaction == LFQA_RELEASE) {
        QueueRelease(apEntry);
    } else if (eaction == LFQA_LOAD) {
        BSFixedString streamName;
        if (!pnameText && pcurr->GetName(streamName))
            pnameText = streamName;
        CallFactoryCreate(pcurr, pnameText, arArgs.UserArgs, apEntry, BSIntToType<FactorySetsFlags<FactoryType>::Value>());
        if (PostLoadEntryFromQueueAction(apEntry) == LFQA_RELEASE)
            QueueRelease(apEntry);
        bresult = true;
    }
    return bresult;
}

template <class Traits>
ErrorCode EntryDBBase<Traits>::RequestEntry(const char *apNameText, EntryType *apEntry, HandleType &arResult, unsigned int aPriority,
                                            const UserArgsType &arUserArgs) {
    RequestAction eaction = RA_NONE;
    ErrorCode eresult = RequestEntryAction(apEntry, eaction, aPriority);
    arResult = apEntry;
    if (eaction == RA_LOAD)
        eresult = QueueToStreamer(apNameText, apEntry, aPriority, arUserArgs);
    BSASSERT(705, (apEntry->QCtrl() & RS_REQUEST_COUNT_MASK) > 0, "Invalid refcount");
    return eresult;
}

template <class Traits>
ErrorCode EntryDBBase<Traits>::DemandEntry(const char *apNameText, EntryType *apEntry, HandleType &arResult,
                                           const UserArgsType &arUserArgs, bool abSearchIfNoStream) {
    BSTSmartPointer<Stream> pcurr;
    RequestAction eaction = RA_NONE;
    ErrorCode eresult = DemandEntryAction(apNameText, apEntry, pcurr, eaction, abSearchIfNoStream);
    arResult = apEntry;
    if (eaction == RA_LOAD) {
        const char *pnameText = apNameText;
        BSFixedString streamName;
        if ((!pnameText || !*pnameText) && pcurr->GetName(streamName))
            pnameText = streamName;
        CallFactoryCreate(pcurr, pnameText, arUserArgs, apEntry, BSIntToType<FactorySetsFlags<FactoryType>::Value>());
        PostDemandEntryAction(apEntry);
    }
    return eresult;
}

template <class Traits>
void EntryDBBase<Traits>::ForceLoadEntry(EntryType *apEntry) {
    CArgsType cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs))
        LoadEntryFromQueue(apEntry, cargs, false);
}

template <class Traits>
void EntryDBBase<Traits>::ForceLoadEntry(EntryType *apEntry, IEntryDB &arIEntryDB) {
    CArgsType cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs))
        LoadEntryFromQueue(apEntry, cargs, false);
    else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_RELEASE)
        QueueRelease(apEntry);
}

template <class Traits>
bool EntryDBBase<Traits>::GetEntry(const ID &arNameID, EntryType *&arpEntry, bool abCreateIfNotExist) {
    EntryType *pentry;
    if (abCreateIfNotExist) {
        pentry = ECache.Acquire(arNameID);
    } else {
        pentry = ECache.AcquireIfExist(arNameID);
        if (!pentry) {
            SDirectory2::ReaderHandle hr(SDirectory2::GetReader());
            if (SDirectory2::Exists(hr, arNameID)) {
                auto createStream = [&hr](EntryType &arEntry) { SDirectory2::Retrieve(hr, arEntry.pStream); };
                pentry = ECache.Acquire(arNameID, createStream);
            }
        }
    }
    arpEntry = pentry;
    return pentry != 0;
}

template <class Traits>
bool EntryDBBase<Traits>::CachedGetAt(const ID &arNameID, EntryType *&arpEntry, bool abAllowFoundIfBusy) {
    EntryType *pentry = abAllowFoundIfBusy ? ECache.AcquireIfAvailOrBusy(arNameID) : ECache.AcquireIfAvail(arNameID);
    arpEntry = pentry;
    return pentry != 0;
}

template <class Traits>
void EntryDBBase<Traits>::OnWaitForEntry(EntryType *apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB &arEntryDB) {
    if (!CallWaitForEntry(apEntry, abFlush, auiMaxPriority, arEntryDB, BSIntToType<FactoryHasUserWaitFor<FactoryType>::Value>()))
        ForceLoadEntry(apEntry, arEntryDB);
}

template <class Traits>
ErrorCode EntryDBBase<Traits>::Request(const char *apNameText, const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist,
                                       unsigned int aPriority, const UserArgsType &arUserArgs) {
    EntryType *pentry = 0;
    ErrorCode eresult = EC_NOT_EXIST;
    if (GetEntry(arNameID, pentry, abCreateIfNotExist)) {
        // The handle has a reference to the same entry already: it gives that back first, and gets the new one.
        if (arResult == pentry)
            arResult = 0;
        eresult = RequestEntry(apNameText, pentry, arResult, aPriority, arUserArgs);
    }
    return eresult;
}

template <class Traits>
ErrorCode EntryDBBase<Traits>::Demand(const char *apNameText, const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist,
                                      const UserArgsType &arUserArgs) {
    EntryType *pentry = 0;
    ErrorCode eresult = EC_NOT_EXIST;
    if (GetEntry(arNameID, pentry, abCreateIfNotExist)) {
        if (arResult == pentry)
            arResult = 0;
        eresult = DemandEntry(apNameText, pentry, arResult, arUserArgs, abCreateIfNotExist);
    }
    return eresult;
}

// Loads the next entry if it is as urgent as that. False if there is none.
template <class Traits>
bool EntryDBBase<Traits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) {
    CArgsType cargs;
    EntryType *pentry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool bresult = pentry != 0;
    if (bresult && !LoadEntryFromQueue(pentry, cargs, abSkipIfBusy)) {
        pentry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
        while (pentry && !LoadEntryFromQueue(pentry, cargs, abSkipIfBusy))
            pentry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    }
    return bresult;
}

template <class Traits>
void EntryDBBase<Traits>::EmptyLoadQueue() {
    CArgsType cargs;
    while (EntryType *pentry = EStreamer.PopBestRequest(cargs))
        CancelEntry(pentry);
}

template <class Traits>
template <class FunctorType>
ErrorCode EntryDBBase<Traits>::DirectoryForEachStream(unsigned int auiDirectoryID, const FunctorType &arFunctor) {
    ID id;
    BSTSmartPointer<Stream> spstream;
    ErrorCode eresult = EC_NOT_EXIST;
    SDirectory2::ReaderHandle hr(SDirectory2::GetReader());
    SDirectory2::Goto(hr, ID(auiDirectoryID, 0, 0));
    while (SDirectory2::Next(hr, id, spstream) && id.QDir() == auiDirectoryID) {
        arFunctor(id, spstream);
        eresult = EC_NONE;
    }
    return eresult;
}

template <class Traits>
template <class FunctorType>
ErrorCode EntryDBBase<Traits>::DirectoryForEachID(unsigned int auiDirectoryID, const FunctorType &arFunctor) {
    ID id;
    SDirectory2::ReaderHandle hr(SDirectory2::GetReader());
    SDirectory2::Goto(hr, ID(auiDirectoryID, 0, 0));
    while (SDirectory2::Next(hr, id) && id.QDir() == auiDirectoryID)
        arFunctor(id, hr);
    return EC_NONE;
}

template <class Traits>
ResourceState EntryDBBase<Traits>::PollState(const ID &arNameID) {
    ResourceState eresult = ECache.PollState(arNameID);
    if (eresult == RS_NOT_SEEN) {
        if (SDirectory2::Exists(SDirectory2::GetReader(), arNameID))
            eresult = RS_NON_EXISTENT;
    }
    return eresult;
}

template <class Traits>
ErrorCode EntryDBBase<Traits>::RegisterAt(const ID &arNameID, const StorageType &arData, HandleType &arResult) {
    EntryType *pentry = ECache.AcquireFresh(arNameID);
    arResult = pentry;
    pentry->SetData(arData);
    PostDemandEntryAction(pentry);
    return EC_NONE;
}

// A database of the resources that FactoryType creates.
template <class Factory>
class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Factory, EntryDB<Factory> > >, public ::BSTSingletonSDM<EntryDB<Factory> > {
public:
    typedef Factory MyTraits;
    typedef EntryDB<Factory> MyType;
    typedef EntryDBBase<EntryDBTraits<Factory, EntryDB<Factory> > > BaseType;
    typedef typename BaseType::UserArgsType UserArgsType;
    typedef typename BaseType::EntryType EntryType;
    typedef typename BaseType::StorageType StorageType;
    typedef typename BaseType::FactoryType FactoryType;
    typedef typename BaseType::HandleType HandleType;

private:
    virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo) { this->MergeLoadQueueBucketsFromTo(auiFrom, auiTo); }
    virtual bool DoLoadIfSameOrBetter(unsigned int aPriority) { return this->PopIfSameOrBetter(aPriority, true); }
    virtual unsigned int UserFlush(NotifyLoadDone *apNotify, unsigned int aMaxPriority) {
        return this->CallUserFlush(apNotify, aMaxPriority, BSIntToType<FactoryHasUserFlush<Factory>::Value>());
    }

    EntryDB(const EntryDB<Factory> &);
    EntryDB<Factory> &operator=(const EntryDB<Factory> &);

public:
    EntryDB() {}
    virtual ~EntryDB() {
        CancelLoads();
        FlushReleases(true);
    }

    void SetResourcePriorityBase(unsigned int aResourcePriorityBase) { BaseType::SetResourcePriorityBase(aResourcePriorityBase); }
    unsigned int PriorityToResourcePriority(unsigned int aPriority) const { return BaseType::PriorityToResourcePriority(aPriority); }
    unsigned int QSize() const { return this->QCachedSize(); }

    ErrorCode Request(const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority, const UserArgsType &aArgs);
    ErrorCode Request(const char *apNameText, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority,
                      const UserArgsType &aArgs);
    // For an entry that the caller will create itself, with DemandUserCreate.
    ErrorCode RequestUserCreate(const ID &arID, HandleType &arResult);
    ErrorCode RequestBypassStreamLookup(const ID &arID, HandleType &arResult, unsigned int aPriority, const UserArgsType &aArgs,
                                        const BSTSmartPointer<Stream> &aspUseStream);

    ErrorCode WaitFor(const HandleType &arHandle, bool abFlush, unsigned int auiMaxPriority);
    ErrorCode Force(const HandleType &arHandle);

    ErrorCode Demand(const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist, const UserArgsType &aArgs) {
        return BaseType::Demand(arNameID, arResult, abCreateIfNotExist, aArgs);
    }
    ErrorCode Demand(const char *apNameText, HandleType &arResult, bool abCreateIfNotExist, const UserArgsType &aArgs) {
        return BaseType::Demand(apNameText, arResult, abCreateIfNotExist, aArgs);
    }
    ErrorCode Demand(HandleType &arHandle, const UserArgsType &aArgs);
    template <class FunctorType>
    bool DemandUserCreate(const HandleType &arHandle, const FunctorType &arCreate);

    bool CachedGetAt(const ID &arNameID, HandleType &arResult, bool abAllowFoundIfBusy);
    void Reschedule(const HandleType &arHandle, unsigned int auiNew);

    virtual void CancelLoads() { this->EmptyLoadQueue(); }
    virtual void FlushReleases() { this->FlushReleaseQueue(); }
    void FlushReleases(bool abFullQueue);
    void ClearCache() { BaseType::ClearCache(); }
    void Forget(HandleType &arHandle);
    void Cancel(HandleType &arHandle);
};

template <class Factory>
ErrorCode EntryDB<Factory>::Request(const ID &arNameID, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority,
                                    const UserArgsType &aArgs) {
    ErrorCode eresult = BaseType::Request(arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (eresult == EC_BUSY)
        OnRequestQueued();
    return eresult;
}

template <class Factory>
ErrorCode EntryDB<Factory>::Request(const char *apNameText, HandleType &arResult, bool abCreateIfNotExist, unsigned int aPriority,
                                    const UserArgsType &aArgs) {
    ErrorCode eresult = BaseType::Request(apNameText, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (eresult == EC_BUSY)
        OnRequestQueued();
    return eresult;
}

template <class Factory>
ErrorCode EntryDB<Factory>::RequestUserCreate(const ID &arID, HandleType &arResult) {
    ErrorCode eresult = EC_UNSUPPORTED;
    EntryType *pentry;
    if (this->GetEntry(arID, pentry, true)) {
        if (arResult == pentry)
            arResult = 0;
        eresult = this->RequestUserCreateAction(pentry);
    }
    arResult = pentry;
    return eresult;
}

template <class Factory>
ErrorCode EntryDB<Factory>::RequestBypassStreamLookup(const ID &arID, HandleType &arResult, unsigned int aPriority,
                                                      const UserArgsType &aArgs, const BSTSmartPointer<Stream> &aspUseStream) {
    ErrorCode eresult = EC_UNSUPPORTED;
    EntryType *pentry;
    if (this->GetEntry(arID, pentry, true)) {
        if (arResult == pentry)
            arResult = 0;
        eresult = this->RequestUserCreateAction(pentry, aspUseStream);
        if (eresult == EC_NOT_EXIST) {
            pentry->Replicate();
            eresult = this->QueueToStreamer(0, pentry, aPriority, aArgs);
        }
    }
    arResult = pentry;
    return eresult;
}

template <class Factory>
ErrorCode EntryDB<Factory>::WaitFor(const HandleType &arHandle, bool abFlush, unsigned int auiMaxPriority) {
    EntryType *pentry = GetPtr(arHandle);
    ErrorCode eresult = EC_NOT_EXIST;
    if (pentry) {
        this->OnWaitForEntry(pentry, abFlush, auiMaxPriority, *this);
        unsigned int state = pentry->QCtrl() & RS_MASK;
        if (state == RS_AVAILABLE || state == RS_RELEASING)
            eresult = EC_NONE;
    }
    return eresult;
}

template <class Factory>
ErrorCode EntryDB<Factory>::Force(const HandleType &arHandle) {
    EntryType *pentry = GetPtr(arHandle);
    ErrorCode eresult = EC_NONE;
    unsigned int state = pentry->QCtrl() & RS_MASK;
    if (state == RS_SEARCHING || state == RS_LOADING) {
        this->ForceLoadEntry(pentry);
        state = pentry->QCtrl() & RS_MASK;
        if (state != RS_AVAILABLE && state != RS_RELEASING)
            eresult = EC_NOT_EXIST;
    }
    return eresult;
}

template <class Factory>
template <class FunctorType>
bool EntryDB<Factory>::DemandUserCreate(const HandleType &arHandle, const FunctorType &arCreate) {
    if (arHandle && this->DemandUserCreateAction(GetPtr(arHandle)) == EntryDBBaseUtil::RA_LOAD) {
        StorageType data;
        arCreate(data);
        arHandle->SetData(data);
        this->PostDemandEntryAction(GetPtr(arHandle));
        return true;
    }
    return false;
}

template <class Factory>
bool EntryDB<Factory>::CachedGetAt(const ID &arNameID, HandleType &arResult, bool abAllowFoundIfBusy) {
    EntryType *pentry;
    bool bresult = BaseType::CachedGetAt(arNameID, pentry, abAllowFoundIfBusy);
    if (arResult == pentry)
        arResult = 0;
    arResult = pentry;
    return bresult;
}

template <class Factory>
void EntryDB<Factory>::Reschedule(const HandleType &arHandle, unsigned int auiNew) {
    EntryType *pentry = GetPtr(arHandle);
    if (pentry)
        this->RescheduleEntry(pentry, auiNew);
}

template <class Factory>
void EntryDB<Factory>::FlushReleases(bool abFullQueue) {
    if (abFullQueue) {
        for (unsigned int i = 0; i < FactoryReleaseSteps<Factory>::Value; ++i)
            this->FlushReleaseQueue();
    } else {
        this->FlushReleaseQueue();
    }
}

template <class Factory>
void EntryDB<Factory>::Forget(HandleType &arHandle) {
    this->Uncache(GetPtr(arHandle));
    arHandle = 0;
}

template <class Factory>
void EntryDB<Factory>::Cancel(HandleType &arHandle) {
    if (GetPtr(arHandle)) {
        this->CancelEntry(GetPtr(arHandle));
        arHandle = 0;
    }
}

namespace Hash {

template <class T>
struct HPol {
private:
    HPol(const HPol<T> &);
    const HPol<T> &operator=(const HPol<T> &);

public:
    HPol() {}
    ~HPol() {}

    static unsigned int Hash(const T &aKey) { return static_cast<unsigned int>(aKey); }
};

}  // namespace Hash

}  // namespace BSResource
