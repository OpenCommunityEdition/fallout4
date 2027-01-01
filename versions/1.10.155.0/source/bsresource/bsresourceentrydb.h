#pragma once
#include "bscore/bstsingleton.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrycache.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bssystem/bsfixedstring.h"

template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T> struct BSIntToType;
namespace BSResource { class IEntryDB; class Location; class Stream; struct DAP; struct EntryBase; struct ID; template <class T, class U, class V, int W> struct EntryCacheTraits; template <class T, class U> class Entry; template <class T, class U> class RHandleType; template <class T, class U> struct EntryDBTraits; template <class T> class EntryDB; template <class T> struct EntryDBBase; template <class T> struct EntryQueue; }
namespace BSResource { namespace Hash { template <class T> struct HPol; }}

namespace BSResource {

class IEntryDB {
public:
    struct NotifyLoadDone {
        virtual ~NotifyLoadDone();
        virtual void operator()() = 0;
    };
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify();
    protected:
        virtual bool DoOnNotify() = 0;
        virtual void DoOnFinalize() = 0;
    public:
        PostFlushNotify();
        bool TryAbort();
        void Aborted();
    private:
        unsigned int State;  // 0x8
        BSResource::IEntryDB::PostFlushNotify * pNext;  // 0x10
    };
    typedef void (*OnRequestQueuedCB)();
    typedef bool (*OnWaitHandleCB)();
    virtual ~IEntryDB();
    virtual void CancelLoads() = 0;
    virtual void FlushReleases() = 0;
private:
    virtual bool DoLoadIfSameOrBetter(unsigned int) = 0;
    virtual void DoMergeLoadsFromTo(unsigned int, unsigned int) = 0;
    virtual unsigned int UserFlush(BSResource::IEntryDB::NotifyLoadDone *, unsigned int) = 0;
    static void NoOpRequestQueuedCB();
    static void (*& QRequestQueuedCB())();
public:
    IEntryDB();
    void RegisterPostFlushNotify(BSResource::IEntryDB::PostFlushNotify * apNotify, unsigned int aPriority);
    BSResource::ErrorCode GetOrCreateStream(const char * apNameText, BSResource::Location & arLocation, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream);
    BSResource::ErrorCode GetStream(const BSResource::ID & arID, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream) const;
    bool ExistsIn(const BSResource::ID & arID) const;
    BSResource::ErrorCode Refresh(const BSResource::ID &, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &);
    void MergePrioritiesFromTo(unsigned int auiFrom, unsigned int auiTo);
    void FlushPostFlushNotify(unsigned int aPriority);
    unsigned int FlushLoads(BSResource::IEntryDB::NotifyLoadDone * apNotify, unsigned int auiMaxPriority);
    bool LoadIfSameOrBetter(unsigned int aPriority, bool abSignalPostFlushIfEmpty);
    static void (*SetRequestQueuedCB(void (*apCB)()))();
    static bool (*SetThreadOnWaitHandleCB(bool (*apCB)()))();
    static bool QIsPrimaryLoadingThread();
    static void SetPrimaryLoadingThreadID(unsigned int aThreadID);
    static bool QIsPrimaryLoadingThreadActive();
    static void SetPrimaryLoadingThreadActive(bool abActive);
    static bool QCanRequestWait();
protected:
    static void OnRequestQueued();
    static bool OnWaitHandle();
private:
    static unsigned int PrimaryLoadingThreadID;
    static bool bPrimaryLoadingThreadActive;
    BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8> PostFlushNotifyQueue;  // 0x8
};

struct EntryDBBaseUtil {
    enum RequestAction {
        RA_NONE,
        RA_LOAD,
    };
    enum LoadFromQueueAction {
        LFQA_NONE,
        LFQA_RELEASE,
        LFQA_LOAD,
    };
    enum TryFailAction {
        TFA_NONE,
        TFA_RELEASE,
    };
    EntryDBBaseUtil(bool abAllowDeadLoadSkipping);
    BSResource::ErrorCode RequestEntryAction(BSResource::EntryBase * apEntry, BSResource::EntryDBBaseUtil::RequestAction & arResult, unsigned int aPriority) const;
    BSResource::ErrorCode DemandEntryAction(const char * apNameText, BSResource::EntryBase * apEntry, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, BSResource::EntryDBBaseUtil::RequestAction & arResult, bool abSearchIfNoStream) const;
    static void PostDemandEntryAction(BSResource::EntryBase * apEntry);
    static BSResource::ErrorCode GetOrCreateEntryStream(BSResource::EntryBase * apEntry, const char * apNameText, BSResource::Location * apSearchLocation, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspResult);
    BSResource::EntryDBBaseUtil::LoadFromQueueAction LoadEntryFromQueueAction(const char * apNameText, BSResource::EntryBase * apEntry, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & arspStream, bool abSkipIfBusy);
    static BSResource::EntryDBBaseUtil::LoadFromQueueAction PostLoadEntryFromQueueAction(BSResource::EntryBase * apEntry);
    static bool ReleaseEntryAction(BSResource::EntryBase * apEntry);
    static BSResource::ErrorCode RequestUserCreateAction(BSResource::EntryBase * apEntry, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & aStream);
    static BSResource::ErrorCode RequestUserCreateAction(BSResource::EntryBase * apEntry);
    static BSResource::EntryDBBaseUtil::RequestAction DemandUserCreateAction(BSResource::EntryBase * apEntry);
    static BSResource::EntryDBBaseUtil::TryFailAction TryFailEntryAction(BSResource::EntryBase * apEntry);
    static BSResource::EntryDBBaseUtil::TryFailAction ForceWaitAction(BSResource::EntryBase * apEntry, BSResource::IEntryDB & arIEntryDB);
    static bool WaitForEntry(BSResource::EntryBase * apEntry, bool abFlush, unsigned int auiMaxPriority, BSResource::IEntryDB & arIEntryDB);
    unsigned int PriorityToResourcePriority(unsigned int aPriority) const;
protected:
    ~EntryDBBaseUtil();
public:
    BSResource::Location * pRootLocation;  // 0x0
    unsigned int ResourcePriorityBase;  // 0x8
    bool bAllowDeadLoadSkipping;  // 0xc
};

template <class T>
struct FactorySetsFlags {
};

template <class T>
struct FactorySkipDeadLoads {
};

template <class T>
struct FactoryHasUserFlush {
};

template <class T>
struct FactoryPrefetchOnReschedule {
};

template <class T, class U>
class RHandleType {
public:
    typedef T ObjectType;
    typedef BSResource::RHandleType<T, U> MyType;
    typedef U MyDB;
private:
    static void Release(T * apEntry);
    static T * Acquire(T * const & arpEntry);
public:
    T * GetPtr() const;
    RHandleType(BSResource::RHandleType<T, U> && apRhs);
    RHandleType(const BSResource::RHandleType<T, U> & apRhs);
    RHandleType(T * apRhs);
    RHandleType();
    ~RHandleType();
    BSResource::RHandleType<T, U> & operator=(BSResource::RHandleType<T, U> && apRhs);
    BSResource::RHandleType<T, U> & operator=(const BSResource::RHandleType<T, U> & apRhs);
    BSResource::RHandleType<T, U> & operator=(T * apRhs);
    T & operator*() const;
    T * operator->() const;
    bool operator!() const;
    typedef void (*ConversionType0)();
    operator ConversionType0() const;
    bool operator==(const T * apRhs);
    bool operator==(const BSResource::RHandleType<T, U> & apRhs);
    bool operator!=(const T * apRhs);
    bool operator!=(const BSResource::RHandleType<T, U> & apRhs);
private:
    T * pEntry;
};

template <class T, class U>
struct EntryDBTraits {
    struct CArgs {
        CArgs(const typename BSResource::EntryDBTraits<T, U>::CArgs & arRhs);
        CArgs(BSFixedString && aNameText, const typename T::ArgsType & arUserArgs);
        CArgs();
        ~CArgs();
        const typename BSResource::EntryDBTraits<T, U>::CArgs & operator=(const typename BSResource::EntryDBTraits<T, U>::CArgs & arRhs);
        typename T::ArgsType UserArgs;
        BSFixedString NameText;
    };
    typedef T FactoryType;
    typedef typename T::ArgsType UserArgsType;
    typedef typename T::StorageType StorageType;
    typedef BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, U>::CArgs> EntryType;
    typedef BSResource::EntryQueue<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, U>::CArgs> > QueueType;
    typedef typename U::ReleaseQueueType ReleaseQueueType;
    typedef BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, U>::CArgs>, U> HandleType;
    typedef typename U::StreamerType StreamerType;
};

template <class T>
struct EntryDBBase : protected BSResource::EntryDBBaseUtil, private T::FactoryType {
    typedef BSResource::EntryDBBase<T> DBType;
    typedef typename T::UserArgsType UserArgsType;
    typedef typename T::CArgs CArgsType;
    typedef typename T::StorageType StorageType;
    typedef BSResource::Entry<typename T::StorageType, typename T::CArgs> EntryType;
    typedef BSResource::EntryQueue<BSResource::Entry<typename T::StorageType, typename T::CArgs> > QueueType;
    typedef typename T::StreamerType StreamerType;
    typedef typename T::ReleaseQueueType ReleaseQueueType;
    typedef BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > HandleType;
    typedef typename T::FactoryType FactoryType;
    typedef BSResource::REntryCache<BSResource::EntryCacheTraits<typename T::StorageType, typename T::CArgs, BSResource::DAP, 64> > ECType;
private:
    EntryDBBase(const BSResource::EntryDBBase<T> &);
protected:
    EntryDBBase();
    ~EntryDBBase();
    void SetResourcePriorityBase(unsigned int aResourcePriorityBase);
    unsigned int PriorityToResourcePriority(unsigned int aPriority) const;
    unsigned int CallUserFlush(BSResource::IEntryDB::NotifyLoadDone *, unsigned int, BSIntToType<1>);
    unsigned int CallUserFlush(BSResource::IEntryDB::NotifyLoadDone *, unsigned int, BSIntToType<0>);
private:
    void QueueRelease(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry);
public:
    void Release(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry);
    BSResource::ErrorCode QueueToStreamer(const char * apNameText, BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, unsigned int aPriority, const typename T::UserArgsType & arUserArgs);
private:
    void ReleaseEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, unsigned int auiStep);
    void CallFactoryCreate(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const typename T::UserArgsType &, BSResource::Entry<typename T::StorageType, typename T::CArgs> *, BSIntToType<1>);
    void CallFactoryCreate(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const typename T::UserArgsType &, BSResource::Entry<typename T::StorageType, typename T::CArgs> *, BSIntToType<0>);
    bool CallWaitForEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> *, bool, unsigned int, BSResource::IEntryDB &, BSIntToType<1>);
    bool CallWaitForEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> *, bool, unsigned int, BSResource::IEntryDB &, BSIntToType<0>);
    bool LoadEntryFromQueue(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, const typename T::CArgs & arArgs, bool abSkipIfBusy);
    BSResource::ErrorCode RequestEntry(const char * apNameText, BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, unsigned int aPriority, const typename T::UserArgsType & arUserArgs);
protected:
    BSResource::ErrorCode DemandEntry(const char * apNameText, BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, const typename T::UserArgsType & arUserArgs, bool abSearchIfNoStream);
    void ForceLoadEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, BSResource::IEntryDB & arIEntryDB);
    void ForceLoadEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry);
    bool GetEntry(const BSResource::ID & arNameID, BSResource::Entry<typename T::StorageType, typename T::CArgs> *& arpEntry, bool abCreateIfNotExist);
    bool CachedGetAt(const BSResource::ID & arNameID, BSResource::Entry<typename T::StorageType, typename T::CArgs> *& arpEntry, bool abAllowFoundIfBusy);
    void OnWaitForEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, bool abFlush, unsigned int auiMaxPriority, BSResource::IEntryDB & arEntryDB);
public:
    BSResource::ErrorCode Request(const char * apNameText, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, bool abCreateIfNotExist, unsigned int aPriority, const typename T::UserArgsType & arUserArgs);
    BSResource::ErrorCode Request(const BSResource::ID & apNameText, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, bool abCreateIfNotExist, unsigned int aPriority, const typename T::UserArgsType & arUserArgs);
private:
    BSResource::ErrorCode Request(const char * apNameText, const BSResource::ID & arNameID, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, bool abCreateIfNotExist, unsigned int aPriority, const typename T::UserArgsType & arUserArgs);
public:
    BSResource::ErrorCode Demand(const char * apNameNext, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, bool abCreateIfNotExist, const typename T::UserArgsType & arUserArgs);
    BSResource::ErrorCode Demand(const BSResource::ID & apNameNext, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, bool abCreateIfNotExist, const typename T::UserArgsType & arUserArgs);
private:
    BSResource::ErrorCode Demand(const char * apNameText, const BSResource::ID & arNameID, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult, bool abCreateIfNotExist, const typename T::UserArgsType & arUserArgs);
protected:
    void FlushLoadQueue();
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy);
    void FlushReleaseQueue();
    void EmptyLoadQueue();
public:
    BSResource::ResourceState PollState(const BSResource::ID & arNameID);
    BSResource::ErrorCode RegisterAt(const BSResource::ID & arNameID, const typename T::StorageType & arData, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename T::CArgs>, BSResource::EntryDB<typename T::FactoryType> > & arResult);
    unsigned int QCachedSize() const;
    void SetRootLocation(BSResource::Location * apRootLocation);
    void MergeLoadQueueBucketsFromTo(unsigned int auiFrom, unsigned int auiTo);
    void RescheduleEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry, unsigned int auiNew);
    void ClearCache();
    void Uncache(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry);
    void CancelEntry(BSResource::Entry<typename T::StorageType, typename T::CArgs> * apEntry);
private:
    BSResource::EntryDBBase<T> & operator=(const BSResource::EntryDBBase<T> &);
protected:
    static const bool bParamC;
private:
    BSResource::REntryCache<BSResource::EntryCacheTraits<typename T::StorageType, typename T::CArgs, BSResource::DAP, 64> > ECache;
    typename T::StreamerType EStreamer;
    typename T::ReleaseQueueType ReleaseQueue;
};

template <class T>
class EntryDB : public BSResource::IEntryDB, public BSResource::EntryDBBase<BSResource::EntryDBTraits<T, BSResource::EntryDB<T> > >, public BSTSingletonSDM<BSResource::EntryDB<T>, BSTSingletonSDMOpStaticBuffer> {
public:
    typedef T MyTraits;
    typedef BSResource::EntryDB<T> MyType;
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<T, BSResource::EntryDB<T> > > BaseType;
    typedef typename T::ArgsType UserArgsType;
    typedef BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs> EntryType;
    typedef typename T::StorageType StorageType;
    typedef T FactoryType;
    typedef BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > HandleType;
private:
    virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo);
    virtual bool DoLoadIfSameOrBetter(unsigned int aPriority);
    virtual unsigned int UserFlush(BSResource::IEntryDB::NotifyLoadDone * apNotify, unsigned int aMaxPriority);
    EntryDB(const BSResource::EntryDB<T> &);
public:
    EntryDB();
    virtual ~EntryDB();
    void SetResourcePriorityBase(unsigned int aResourcePriorityBase);
    unsigned int PriorityToResourcePriority(unsigned int aPriority) const;
    unsigned int QSize() const;
    BSResource::ErrorCode Request(const char * apNameText, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult, bool abCreateIfNotExist, unsigned int aPriority, const typename T::ArgsType & aArgs);
    BSResource::ErrorCode Request(const BSResource::ID & apNameText, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult, bool abCreateIfNotExist, unsigned int aPriority, const typename T::ArgsType & aArgs);
    BSResource::ErrorCode RequestUserCreate(const BSResource::ID & arID, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult);
    BSResource::ErrorCode RequestBypassStreamLookup(const BSResource::ID & arID, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult, unsigned int aPriority, const typename T::ArgsType & aArgs, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & aspUseStream);
    BSResource::ErrorCode WaitFor(const BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arHandle, bool abFlush, unsigned int auiMaxPriority);
    BSResource::ErrorCode Force(const BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arHandle);
    BSResource::ErrorCode Demand(BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > &, const typename T::ArgsType &);
    BSResource::ErrorCode Demand(const char * apNameText, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult, bool abCreateIfNotExist, const typename T::ArgsType & aArgs);
    BSResource::ErrorCode Demand(const BSResource::ID & apNameText, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult, bool abCreateIfNotExist, const typename T::ArgsType & aArgs);
    bool CachedGetAt(const BSResource::ID & arNameID, BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arResult, bool abAllowFoundIfBusy);
    void Reschedule(const BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arHandle, unsigned int auiNew);
    virtual void CancelLoads();
    void FlushReleases(bool abFullQueue);
    virtual void FlushReleases();
    void ClearCache();
    void Forget(BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arHandle);
    void Cancel(BSResource::RHandleType<BSResource::Entry<typename T::StorageType, typename BSResource::EntryDBTraits<T, BSResource::EntryDB<T> >::CArgs>, BSResource::EntryDB<T> > & arHandle);
private:
    BSResource::EntryDB<T> & operator=(const BSResource::EntryDB<T> &);
};

namespace Hash {

template <class T>
struct HPol {
private:
    HPol(const BSResource::Hash::HPol<T> &);
public:
    HPol();
    ~HPol();
    static unsigned int Hash(const T & aKey);
private:
    const BSResource::Hash::HPol<T> & operator=(const BSResource::Hash::HPol<T> &);
};

}  // namespace Hash

}  // namespace BSResource
