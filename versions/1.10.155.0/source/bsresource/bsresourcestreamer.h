#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstlocklessqueue.h"

template <class T, class U, class V> class BSTIntrusiveRBTree;
template <class T, template <class> class U> class BSAutoLock;
template <class T> struct BSAutoLockDefaultPolicy;
template <int T> struct BSIntToType;
namespace BSResource { template <class T, int U> struct StreamerTraits; }
namespace BSTLocklessQueue { template <class T, int U, int V> class ObjMultiProdCons; }

namespace BSResource {

template <class T, int U>
struct StreamerTraits {
    struct StreamRequest {
        StreamRequest();
        ~StreamRequest();
        void SetKey(unsigned __int64 aStreamKey, unsigned int aPriority, unsigned int aID);
        void SetPriority(unsigned int aPriority);
        unsigned int QPriority() const;
        unsigned __int64 KeyHigh;
        unsigned __int64 KeyLow;
        typename BSResource::StreamerTraits<T, U>::StreamRequest * pLeft;
        typename BSResource::StreamerTraits<T, U>::StreamRequest * pRight;
        typename BSResource::StreamerTraits<T, U>::StreamRequest ** ppRoot;
        unsigned __int64 ParentAndBlack;
        typename BSResource::StreamerTraits<T, U>::StreamRequest ** ppTableSlot;
        typename T::ObjectType * pEntry;
    };
    struct StreamRequestKey {
        StreamRequestKey(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs);
        StreamRequestKey(const typename BSResource::StreamerTraits<T, U>::StreamRequest * arRhs);
        typename BSResource::StreamerTraits<T, U>::StreamRequestKey operator=(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs);
        bool operator==(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs) const;
        bool operator!=(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs) const;
        bool operator>(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs) const;
        bool operator<(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs) const;
        bool operator<=(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey &) const;
        bool operator>=(const typename BSResource::StreamerTraits<T, U>::StreamRequestKey & arRhs) const;
        const typename BSResource::StreamerTraits<T, U>::StreamRequest * pReq;
    };
    struct RBTNodeAccess {
        static bool IsBlack(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static bool IsRed(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static void SetBlack(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, bool abBlack);
        static void SetRed(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, bool abRed);
        static typename BSResource::StreamerTraits<T, U>::StreamRequest * QParent(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static void SetParent(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, typename BSResource::StreamerTraits<T, U>::StreamRequest * apParent);
        static typename BSResource::StreamerTraits<T, U>::StreamRequest * QLeftChild(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static typename BSResource::StreamerTraits<T, U>::StreamRequest * QRightChild(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static void SetLeftChild(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, typename BSResource::StreamerTraits<T, U>::StreamRequest * apChild);
        static void SetRightChild(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, typename BSResource::StreamerTraits<T, U>::StreamRequest * apChild);
        static typename BSResource::StreamerTraits<T, U>::StreamRequest ** QRootPtr(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static void SetRootPtr(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, typename BSResource::StreamerTraits<T, U>::StreamRequest ** appRoot);
        static typename BSResource::StreamerTraits<T, U>::StreamRequestKey QMaxKeyValue();
        static const typename BSResource::StreamerTraits<T, U>::StreamRequestKey QKey(const typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
        static const unsigned __int64 BlackBitMaskC;
    };
    typedef T HandleType;
    typedef typename T::ObjectType EntryType;
    // TODO typedef typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs ArgsType
    typedef BSTIntrusiveRBTree<typename BSResource::StreamerTraits<T, U>::StreamRequest, typename BSResource::StreamerTraits<T, U>::StreamRequestKey, typename BSResource::StreamerTraits<T, U>::RBTNodeAccess> SchedTree;
    typedef BSTLocklessQueue::ObjMultiProdCons<typename BSResource::StreamerTraits<T, U>::StreamRequest, U, 0> QueueType;
    static const typename BSResource::StreamerTraits<T, U>::StreamRequest MaxKeyValue;
};

template <class T, int U>
class Streamer {
public:
    typedef BSResource::StreamerTraits<T, U> TraitsType;
    typedef typename T::ObjectType EntryType;
    typedef T HandleType;
    // TODO typedef typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs ArgsType
    typedef BSTIntrusiveRBTree<typename BSResource::StreamerTraits<T, U>::StreamRequest, typename BSResource::StreamerTraits<T, U>::StreamRequestKey, typename BSResource::StreamerTraits<T, U>::RBTNodeAccess> SchedTree;
    typedef BSTLocklessQueue::ObjMultiProdCons<typename BSResource::StreamerTraits<T, U>::StreamRequest, U, 0> QueueType;
    typedef typename T::MyDB DBType;
    typedef BSAutoLock<BSNonReentrantSpinLock, BSAutoLockDefaultPolicy> AutoLockType;
private:
    static unsigned int EntryToTableIndex(const typename T::ObjectType * apEntry);
    void TableInsert(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
    void TableRemove(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
    typename BSResource::StreamerTraits<T, U>::StreamRequest * TableFind(const typename T::ObjectType * apEntry);
    typename BSResource::StreamerTraits<T, U>::StreamRequestKey QRescheduleKeyAtPriority(unsigned int aPriority);
    bool QProcessed(const typename T::ObjectType * apEntry);
    typename BSResource::StreamerTraits<T, U>::StreamRequest * PruneHeadProcessed(typename BSResource::StreamerTraits<T, U>::StreamRequest ** appDeadHead);
    void ReleaseRequest(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
    void ReleaseRequestList(typename BSResource::StreamerTraits<T, U>::StreamRequest *& apHead);
    void ScheduleRequestList(typename BSResource::StreamerTraits<T, U>::StreamRequest *& apHead);
    void ScheduleRequest(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
    void UnscheduleRequest(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq);
    void UnscheduleRequest(typename BSResource::StreamerTraits<T, U>::StreamRequest * apReq, typename BSResource::StreamerTraits<T, U>::StreamRequest * apSucc);
    // TODO AcquireEntry: typename T::ObjectType * AcquireEntry(typename BSResource::StreamerTraits<T, U>::StreamRequest *, typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs &)
    bool ConsumeToSchedule(typename BSResource::StreamerTraits<T, U>::StreamRequest ** appDeadHead);
    static void MaybePrefetch(typename T::ObjectType * apEntry, unsigned int aPriority);
    static void MaybePrefetch(typename T::ObjectType *, unsigned int, BSIntToType<1>);
    static void MaybePrefetch(typename T::ObjectType *, unsigned int, BSIntToType<0>);
    static typename BSResource::StreamerTraits<T, U>::StreamRequest * QTombstone();
public:
    Streamer();
    ~Streamer();
    // TODO Request: bool Request(typename T::ObjectType *, unsigned int, const typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs &)
    void Reschedule(unsigned int aOld, unsigned int aNew);
    void RescheduleEntry(typename T::ObjectType * apEntry, unsigned int aNew);
    // TODO PopBestRequest: typename T::ObjectType * PopBestRequest(typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs &)
    // TODO PopRequestIfSameOrBetter: typename T::ObjectType * PopRequestIfSameOrBetter(unsigned int, typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs &)
    // TODO PopMatchingEntry: typename T::ObjectType * PopMatchingEntry(const typename T::ObjectType *, typename BSResource::EntryDBTraits<DEPENDENT, typename T::MyDB>::CArgs &)
private:
    static const unsigned int TableSizeC;
    static const unsigned int TableMaskC;
    // TODO pTableA: its type differs between instantiations, such as BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, 1024>::StreamRequest * [2048]
    // TODO CArgsA: its type differs between instantiations, such as ?
    BSTLocklessQueue::ObjMultiProdCons<typename BSResource::StreamerTraits<T, U>::StreamRequest, U, 0> Queue;
    BSNonReentrantSpinLock SchedProtect;
    typename BSResource::StreamerTraits<T, U>::StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    typename BSResource::StreamerTraits<T, U>::StreamRequest * pRoot;
    typename BSResource::StreamerTraits<T, U>::StreamRequest * pLowest;
    typename BSResource::StreamerTraits<T, U>::StreamRequest * pTombstone;
    unsigned int TableActive;
};

}  // namespace BSResource
