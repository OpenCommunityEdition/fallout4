#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427b6740
// BSPrecomputedVisibility::BSVisDB::InitSDM   bsvisdb.cpp:76
namespace f4m_1427b6750 {
extern __declspec(thread) uint32_t etMemContextS;

struct Scope1427b6750 {
    Scope1427b6750(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope1427b6750() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB1427b6750 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1427b6750* DAT_145975e20;
extern uint32_t DAT_14671ed74;
extern char DAT_14671ed80[];
EntryDB1427b6750* BSResource_EntryDB_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB1427b6750* db);

static inline void Help_1()
{
    if (!DAT_145975e20)
        DAT_145975e20 = BSResource_EntryDB_ctor(DAT_14671ed80);
}

void BSPrecomputedVisibility_BSVisDB_InitSDM()
{
    Scope1427b6750 scope(9);
    void* root = 0;
    Help_1();
    BSResource_GetLocationRoot(&root, false);
    DAT_145975e20->root = root;
    BSResource_RegisterDBForExtension(DAT_14671ed74, DAT_145975e20);
}
}   // namespace f4m_1427b6750

// @f4 0x1427b8f50
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:380
namespace f4m_1427b8f60 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1427b8f60 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1427b8f60 {
    uint8_t pad00[0x18];
    StreamRequest_1427b8f60* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1427b8f60** ppSlot;
    Entry_1427b8f60* pEntry;
};

struct LightLock_1427b8f60 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1427b8f60 {
    LightLock_1427b8f60* pLock;
    explicit AutoLightLock_1427b8f60(LightLock_1427b8f60& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1427b8f60() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_1427b8f60* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_1427b8f60* req);

namespace BSResource {

struct Streamer_1427b8f60 {
    StreamRequest_1427b8f60* aTable[0x80];
    uint8_t padTable[0x1000];
    uint8_t kQueue[0x1000];
    LightLock_1427b8f60 kLock;
    uint8_t padLock[0x94];
    StreamRequest_1427b8f60* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_1427b8f60** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1427b8f60
bool Streamer_1427b8f60::ConsumeToSchedule(StreamRequest_1427b8f60** appDeadHead) {
    AutoLightLock_1427b8f60 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_1427b8f60* pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
        _mm_mfence();
        Entry_1427b8f60* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x7f);
                uint32_t slot = 0x80;
                uint32_t probes = 0x80;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_1427b8f60* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x7f;
                    --probes;
                } while (slot == 0x80);
                bScheduled = true;
                StreamRequest_1427b8f60** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace f4m_1427b8f60

// @f4 0x1427b9400
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::EmptyLoadQueue   bsresourceentrydb.h:976
namespace f4m_1427b9410 {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer { public: T* p; };
namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        uint64_t unk00;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>, 64> streamer;
    uint8_t unk101[9728 - 0x101];
    EntryBucketQueue<EntryT, 32> loadQueue;

    void EmptyLoadQueue_1427b9410();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>::EmptyLoadQueue_1427b9410() {
    typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>::CArgs ArgsT;
    ArgsT args;
    while (EntryT* entry = streamer.PopBestRequest(args)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace f4m_1427b9410

// @f4 0x1427b98c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_1427b98d0 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource

namespace BSPrecomputedVisibility {
class CellVisibilityData;
namespace BSVisDB {
struct DBTraits {
    typedef BSTSmartPointer<CellVisibilityData> DataType;
    struct ArgsType {
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BSVisDB
}  // namespace BSPrecomputedVisibility

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[1184];
    EntryBucketQueue<EntryType, 32> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1427b98d0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSPrecomputedVisibility::BSVisDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_1427b98d0

// @f4 0x1427b9b40
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:598
namespace f4m_1427b9b50 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1427b9b50 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1427b9b50 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1427b9b50* pLeft;
    StreamRequest_1427b9b50* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1427b9b50** ppSlot;
    Entry_1427b9b50* pEntry;
};

struct LightLock_1427b9b50 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1427b9b50 {
    LightLock_1427b9b50* pLock;
    explicit AutoLightLock_1427b9b50(LightLock_1427b9b50& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1427b9b50() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1427b9b50 {
    const char* pData;
    BSFixedString_1427b9b50& operator=(const BSFixedString_1427b9b50& rhs);
};

struct CArgs_1427b9b50 {
    uint64_t pad0;
    BSFixedString_1427b9b50 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1427b9b50** appDeadHead);
extern BSResource::StreamRequest_1427b9b50* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1427b9b50** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1427b9b50* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1427b9b50*& arpDeadHead);

inline BSResource::BSFixedString_1427b9b50& BSResource::BSFixedString_1427b9b50::operator=(const BSResource::BSFixedString_1427b9b50& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1427b9b50 {
    uint8_t pad00[0x400];
    StreamRequest_1427b9b50 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1427b9b50 aArgs[64];
    LightLock_1427b9b50 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1427b9b50* pBestNode;
    StreamRequest_1427b9b50* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1427b9b50* PopBestRequest(CArgs_1427b9b50* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1427b9b50
Entry_1427b9b50* Streamer_1427b9b50::PopBestRequest(CArgs_1427b9b50* apArgs) {
    Entry_1427b9b50* pResult = 0;
    StreamRequest_1427b9b50* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1427b9b50 guard(kLock);
            StreamRequest_1427b9b50* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1427b9b50* right = pReq->pRight;
                    StreamRequest_1427b9b50* cur = pReq;
                    StreamRequest_1427b9b50* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1427b9b50* parent = (StreamRequest_1427b9b50*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1427b9b50*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1427b9b50** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1427b9b50* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1427b9b50

// @f4 0x1427b9dd0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:626
namespace f4m_1427b9de0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1427b9de0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1427b9de0 {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest_1427b9de0* pLeft;
    StreamRequest_1427b9de0* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest_1427b9de0** ppSlot;
    Entry_1427b9de0* pEntry;
};

struct LightLock_1427b9de0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1427b9de0 {
    LightLock_1427b9de0* pLock;
    explicit AutoLightLock_1427b9de0(LightLock_1427b9de0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1427b9de0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_1427b9de0 {
    const char* pData;
    BSFixedString_1427b9de0& operator=(const BSFixedString_1427b9de0& rhs);
};

struct CArgs_1427b9de0 {
    uint64_t pad0;
    BSFixedString_1427b9de0 str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_1427b9de0** appDeadHead);
extern BSResource::StreamRequest_1427b9de0* BSResource_Streamer_PruneHeadProcessed(void* streamer, BSResource::StreamRequest_1427b9de0** appDeadHead);
extern void* BSFixedString_op_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_1427b9de0* pReq);
extern void BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_1427b9de0*& arpDeadHead);

inline BSResource::BSFixedString_1427b9de0& BSResource::BSFixedString_1427b9de0::operator=(const BSResource::BSFixedString_1427b9de0& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_1427b9de0 {
    uint8_t pad00[0x400];
    StreamRequest_1427b9de0 aRequests[1];
    uint8_t padMid[0x1bc0];
    CArgs_1427b9de0 aArgs[64];
    LightLock_1427b9de0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1427b9de0* pBestNode;
    StreamRequest_1427b9de0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1427b9de0* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1427b9de0* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1427b9de0
Entry_1427b9de0* Streamer_1427b9de0::PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs_1427b9de0* apArgs) {
    Entry_1427b9de0* pResult = 0;
    StreamRequest_1427b9de0* pDeadHead = 0;

    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    do {
        {
            AutoLightLock_1427b9de0 guard(kLock);
            StreamRequest_1427b9de0* pReq = BSResource_Streamer_PruneHeadProcessed(this, &pDeadHead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= auiPriority) {
                pResult = pReq->pEntry;
                apArgs->str = aArgs[(uint32_t)(pReq - aRequests)].str;
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest_1427b9de0* right = pReq->pRight;
                    StreamRequest_1427b9de0* cur = pReq;
                    StreamRequest_1427b9de0* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest_1427b9de0* parent = (StreamRequest_1427b9de0*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest_1427b9de0*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove(pReq);
                StreamRequest_1427b9de0** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest_1427b9de0* oldHead = pDeadHead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pDeadHead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead));

    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1427b9de0

// @f4 0x1427ba360
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:289
namespace f4m_1427ba370 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* DAT_145975e20;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145975e20;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1427ba370
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace f4m_1427ba370

// @f4 0x1427ba410
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSPrecomputedVisi   bsresourcestreamer.h:298
namespace f4m_1427ba420 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer { public: T* pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> {
public:
    uint8_t unk00[0x2700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x600];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>* DAT_145975e20;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_145975e20;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x400];
    ReqT aRequests[M];
    uint8_t unkGap1[0x600];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1427ba420
template <>
void BSResource::Streamer<BSResource::TargetHandle, 64>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 64>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_1427ba420
