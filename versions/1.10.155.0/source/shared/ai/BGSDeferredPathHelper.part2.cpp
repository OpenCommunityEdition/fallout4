#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x14000c5a0
// BGSDeferredPathHelper::BuildDeferredPath   bgsdeferredpathhelper.cpp:27
namespace f4m_14000c5a0 {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPathingCell;

class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLoc);
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    ~BSPathingLocation();

    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    volatile long uiRefCount;
    BSPathingStart Start;
};

extern void BSActorPathingMessageQueue_scalar_deleting_destructor(class BSActorPathingMessageQueue*, unsigned) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class BSActorPathingMessageQueue {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void IncRef() { _InterlockedIncrement(&refs); }
    void DecRef() {
        if (_InterlockedDecrement(&refs) == 0)
            BSActorPathingMessageQueue_scalar_deleting_destructor(this, 1);
    }
    struct Messages {
        unsigned capacity;
        __declspec(align(8)) char localMessages[24];
        BSTArrayBase count;
        Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
    };
    struct QueueLock : BSSpinLock {
        QueueLock() {
            owningThread = 0;
            lockCount = 0;
        }
    };
    BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

    long refs;
    Messages MessagesA;
    QueueLock MessagesALock;
};

class Actor {
public:
    bool CalculatePredictedPathLocation(float afLookAheadTime, BSPathingLocation& arOutPredictedLocation);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspPathingRequest);
};

class BSPathManager {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                   const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>& aspMessageQueue,
                   bool abQueueIfPossible);
};

extern unsigned DAT_1458cd0c8;
extern char DAT_1458cd0a8[];
extern unsigned char* BSPathManager_ctor(char* pStorage) throw();
extern void QInstance_2_destroy_instance() throw();
static inline BSPathManager* GetPathManager() throw() {
    if (!(DAT_1458cd0c8 & 1)) {
        DAT_1458cd0c8 |= 1;
        BSPathManager_ctor(DAT_1458cd0a8);
        atexit(QInstance_2_destroy_instance);
    }
    return reinterpret_cast<BSPathManager*>(DAT_1458cd0a8);
}

class BGSDeferredPathHelper {
public:
    bool BuildDeferredPath(Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                           float afLookAheadTime, bool abUseStartLocation);

    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    bool bPathBuilt;
};

// src: PC_PDB_2019 0x14000c5a0
bool BGSDeferredPathHelper::BuildDeferredPath(Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                                              float afLookAheadTime, bool abUseStartLocation)
{
    BSPathingLocation originalStart(aspRequest->Start.Location);
    BSPathingLocation predictedStart(aspRequest->Start.Location);
    bool bResult;
    if (abUseStartLocation || (afLookAheadTime > 0.0f && arActor.CalculatePredictedPathLocation(afLookAheadTime, predictedStart))) {
        BSPathingRequest* pRequest = aspRequest.pObject;
        const unsigned char uiClientData = pRequest->Start.Location.uiClientData;
        pRequest->Start.Location = predictedStart;
        pRequest->Start.Location.uiClientData = uiClientData;
        if (!spMessageQueue.pObject)
            spMessageQueue = new BSActorPathingMessageQueue();
        if (GetPathManager()->BuildPath(aspRequest, spMessageQueue, true)) {
            bPathBuilt = true;
            spRequest = aspRequest.pObject;
            bResult = true;
            goto done;
        }
    }
    {
        BSPathingRequest* pRequest = aspRequest.pObject;
        const unsigned char uiClientData = pRequest->Start.Location.uiClientData;
        pRequest->Start.Location = originalStart;
        pRequest->Start.Location.uiClientData = uiClientData;
        bResult = arActor.SetPathfindingGoal(aspRequest);
    }
done:
    return bResult;
}
}   // namespace f4m_14000c5a0

// @f4 0x14000dd90
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:380
namespace f4m_14000dd90 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14000dd90 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14000dd90 {
    uint8_t pad00[0x18];
    StreamRequest_14000dd90* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_14000dd90** ppSlot;
    Entry_14000dd90* pEntry;
};

struct LightLock_14000dd90 {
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

struct AutoLightLock_14000dd90 {
    LightLock_14000dd90* pLock;
    explicit AutoLightLock_14000dd90(LightLock_14000dd90& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14000dd90() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest_14000dd90* BSTLocklessQueue_PtrMultiProdCons_Next(void* queue);
extern void BSResource_Streamer_ScheduleRequest(void* streamer, BSResource::StreamRequest_14000dd90* req);

namespace BSResource {

struct Streamer_14000dd90 {
    StreamRequest_14000dd90* aTable[0x2000];
    uint8_t padTable[0x40000];
    uint8_t kQueue[0x38400];
    LightLock_14000dd90 kLock;
    uint8_t padLock[0x94];
    StreamRequest_14000dd90* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest_14000dd90** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x14000dd90
bool Streamer_14000dd90::ConsumeToSchedule(StreamRequest_14000dd90** appDeadHead) {
    AutoLightLock_14000dd90 guard(kLock);
    bool bScheduled = false;

    for (StreamRequest_14000dd90* pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next(kQueue)) {
        _mm_mfence();
        Entry_14000dd90* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x1fff);
                uint32_t slot = 0x2000;
                uint32_t probes = 0x2000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest_14000dd90* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x1fff;
                    --probes;
                } while (slot == 0x2000);
                bScheduled = true;
                StreamRequest_14000dd90** ppSlot = &aTable[slot];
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
}   // namespace f4m_14000dd90

// @f4 0x14000df10
// BSTArray<BSActorPathingMessage,BSTSmallArrayHeapAllocator<24> >::DestructItems   bstarray.inl:1452
namespace f4m_14000df10 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution*);
class BSPathingSolution {
    long refCount;
public:
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            BSPathingSolution_dtor(this);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(this, false);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() { T* solution = ptr; if (solution) solution->DecRef(); }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;

};

template<> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
    BSPathingRequest* ptr;
public:
    ~BSTSmartPointer() {
        BSPathingRequest* request = ptr;
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }
};

class BSActorPathingMessage {
    unsigned type;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> solution;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14000df10
void BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSActorPathingMessage* first = static_cast<BSActorPathingMessage*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BSActorPathingMessage();
}
}   // namespace f4m_14000df10

// @f4 0x14000e040
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_14000e040 {
// src: PC_PDB_2019 0x14000e040 (BSResource::EntryDBBase<BSModelDB traits>::ForceLoadEntry)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

// load option bits of the model database arguments; the defaults are set by the constructor
struct ArgsFlags_14000e040
{
    ArgsFlags_14000e040()
    {
        flag0 = true;
        flag1 = false;
        flag2 = true;
        flag3 = true;
        flag4 = false;
        flag5 = true;
    }

    bool flag0 : 1;
    bool flag1 : 1;
    bool flag2 : 1;
    bool flag3 : 1;
    bool flag4 : 1;
    bool flag5 : 1;
};

struct CArgs_14000e040
{
    CArgs_14000e040() :
        lodMult(0),
        loadLevel(0)
    {
    }

    uint32_t lodMult;
    uint32_t loadLevel;
    ArgsFlags_14000e040 flags;
    BSFixedString texturePath;
};

struct Entry_14000e040;

void* BSResource_Streamer_PopMatchingEntry(void* streamer, Entry_14000e040* entry, CArgs_14000e040& args);
bool BSResource_EntryDBBase_LoadEntryFromQueue(void* db, Entry_14000e040* entry, const CArgs_14000e040& args, bool deferred);

void BSResource_EntryDBBase_ForceLoadEntry(uint8_t* self, Entry_14000e040* entry)
{
    CArgs_14000e040 args;
    if (BSResource_Streamer_PopMatchingEntry(self + 0x100, entry, args))
        BSResource_EntryDBBase_LoadEntryFromQueue(self, entry, args, false);
}
}   // namespace f4m_14000e040

// @f4 0x14000e330
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> > >::LoadEntryFromQueue   bsresourceentrydb.h:653
namespace f4m_14000e330 {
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
        uint64_t s = static_cast<uint64_t>(uiStep + (BUCKETS - 1U));
        Buckets[s % BUCKETS].Push(apEntry);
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

class NiNode;

namespace BSModelDB {
struct DBTraits {
    typedef NiPointer<NiNode> DataType;
    struct ArgsType {
        int32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bFlags;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData,
        uint32_t& arUserFlags);
};
}  // namespace BSModelDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[69792];
    EntryBucketQueue<EntryType, 512> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x14000e330
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs& arArgs,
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
        BSModelDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data, apEntry->UserFlags);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace f4m_14000e330

// @f4 0x14000ebd0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,BSResource::EntryDB<BS   bsresourcestreamer.h:298
namespace f4m_14000ebd0 {
class NiNode;
template <class T> class NiPointer { public: T* m_pObject; };
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSModelDB { struct DBTraits {}; }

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
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSModelDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSModelDB::DBTraits> {
public:
    uint8_t unk00[0x88700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x10200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* DAT_1458cd0a0;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = DAT_1458cd0a0;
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
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x10000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x10200];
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

// src: PC_PDB_2019 0x14000ebd0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 4096>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 4096>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 4096>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace f4m_14000ebd0
