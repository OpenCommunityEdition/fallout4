#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <atomic>
#include "BSSpinLock.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"

// @f4 0x141c9cb50
// BSMaterialDB::DBTraits::Destroy   bsmaterialdb.cpp:99
namespace f4m_141c9cb60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSShaderData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSMaterialDB_DBTraits_Destroy(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[0]);
    if (ptr != nullptr) {
        BSShaderData_dtor(ptr);
        HeapFree(ptr);
        self[0] = nullptr;
        return;
    }
    self[0] = nullptr;
}
}   // namespace f4m_141c9cb60

// @f4 0x141c9cbd0
// BSMaterialDB::DBTraits::IsReleasable   bsmaterialdb.cpp:106
namespace f4m_141c9cbe0 {
// Always true (a trivial override).
bool BSMaterialDB_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace f4m_141c9cbe0

// @f4 0x141c9cc90
// BSMaterialDB::KillSDM   bsmaterialdb.cpp:127
namespace f4m_141c9cca0 {
// BSMaterialDB_KillSDM: shuts the job manager down. Stops it, posts 32 stop requests to its queue so
// every worker wakes up and exits, releases its two thread-local slots, then destroys the manager
// in place and clears the global pointer.

class JobManager;

extern JobManager* DAT_1458cf070;
extern unsigned int DAT_145efe564;
extern unsigned int DAT_145efe574;

struct JobQueue
{
    void BSResource_EntryBucketQueue_Process(void** a_job);
};

void BSResource_UnregisterDBExtension(unsigned int a_slot, void** a_value);

class JobManager
{
public:
    virtual ~JobManager();
    virtual void Stop();

    struct WorkerPool
    {
        unsigned char pad000000[0x100600];
        JobQueue queue;
    };

    unsigned char pad008[0xf8];
    WorkerPool pool;
};

void BSMaterialDB_KillSDM()
{
    DAT_1458cf070->Stop();
    JobManager::WorkerPool* pool = &DAT_1458cf070->pool;
    void* stopJob = pool;
    JobQueue* queue = &pool->queue;
    for (unsigned __int64 i = 32; i != 0; --i) {
        queue->BSResource_EntryBucketQueue_Process(&stopJob);
    }
    void* value;
    BSResource_UnregisterDBExtension(DAT_145efe564, &value);
    BSResource_UnregisterDBExtension(DAT_145efe574, &value);
    if (DAT_1458cf070) {
        DAT_1458cf070->~JobManager();
        DAT_1458cf070 = 0;
    }
}
}   // namespace f4m_141c9cca0

// @f4 0x141c9cd30
// BSMaterialDB::ClearCache   bsmaterialdb.cpp:198
namespace f4m_141c9cd40 {
extern "C" void* DAT_1458cf070;
extern "C" void BSResource_REntryCache_Clear(void* self);
extern "C" void BSResource_EntryBucketQueue_Process(void* self, void* arg);

extern "C" void BSMaterialDB_ClearCache()
{
    uint8_t* base = static_cast<uint8_t*>(DAT_1458cf070);
    BSResource_REntryCache_Clear(base + 0x180);
    uint8_t* p = static_cast<uint8_t*>(DAT_1458cf070) + 0x100;
    uint64_t count = 0x20;
    uint8_t* it = p + 0x100600;
    do {
        BSResource_EntryBucketQueue_Process(it, &p);
        --count;
    } while (count != 0);
}
}   // namespace f4m_141c9cd40

// @f4 0x141c9cda0
// BSMaterialDB::Request   bsmaterialdb.cpp:164
namespace f4m_141c9cdb0 {
namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 6 };
struct ID
{
    uint32_t uiFile;
    uint32_t uiDir;
    uint32_t uiExt;
};
}

namespace BSMaterialDB {
struct DBTraits
{
    struct ArgsType
    {
        bool bIsInDataDir;
    };
};
struct RHandle;

BSResource::ErrorCode Request(const BSResource::ID& arNameID, RHandle& arResult, bool aAllowSearch, uint32_t aPriority);
}

struct MaterialEntryDB;
BSResource::ErrorCode BSResource_EntryDBBase_Request(MaterialEntryDB* apDB, const char* apName, const BSResource::ID& arID, BSMaterialDB::RHandle& arResult, bool abAllowSearch, uint32_t auiPriority, const BSMaterialDB::DBTraits::ArgsType& arArgs);

extern char* DAT_1458cf070;
extern uint32_t DAT_145efe574;
extern void (*DAT_1436d8c38)();

// src: PC_PDB_2019 0x141c9cdb0
BSResource::ErrorCode BSMaterialDB::Request(const BSResource::ID& arNameID, RHandle& arResult, bool aAllowSearch, uint32_t aPriority)
{
    DBTraits::ArgsType kArgs;
    kArgs.bIsInDataDir = arNameID.uiDir == DAT_145efe574;
    BSResource::ErrorCode eResult = BSResource_EntryDBBase_Request((MaterialEntryDB*)(DAT_1458cf070 + 0x100), 0, arNameID, arResult, aAllowSearch, aPriority, kArgs);
    if (eResult == BSResource::RC_NOT_FOUND)
        DAT_1436d8c38();
    return eResult;
}
}   // namespace f4m_141c9cdb0

// @f4 0x141c9cfc0
// BSMaterialDB::Demand   bsmaterialdb.cpp:175
namespace f4m_141c9cfd0 {
class BSShaderData;

namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 1, RC_INVALID_NAME = 7 };
struct ID {
  unsigned int uiFile;
  unsigned int uiExt;
  unsigned int uiDir;
  ID(const char *apName);
};
struct EntryBase;
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize,
                        const char *apName, const char *apPrefix) throw();
} // namespace BSResource
using namespace BSResource;

struct MaterialEntry;
struct ArgsType {
  bool bDefault;
};
struct RHandle {
  MaterialEntry *pEntry;
};

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *apEntry) throw();
extern MaterialEntry *BSResource_REntryCache_AcquireIfAvailOrBusy(void *self, const ID &arID) throw();
extern void BSResource_REntryCache_Remove(void *self, const MaterialEntry *apEntry) throw();
extern void BSResource_EntryQueue_Push(void *self, MaterialEntry *apEntry) throw();
extern MaterialEntry *BSResource_REntryCache_Acquire(void *self, const ID &arID,
                                    void (&arFunctor)(const MaterialEntry &)) throw();
extern RHandle &BSResource_RHandleType_op_assign(RHandle *self, MaterialEntry *apRhs) throw();
extern ErrorCode BSResource_EntryDBBase_DemandEntry(void *self, const char *apNameText,
                               MaterialEntry *apEntry, RHandle &arResult,
                               const ArgsType &arUserArgs,
                               bool abSearchIfNoStream) throw();
extern void BSResource_REntryCache_NoOpFunctor(const MaterialEntry &);

struct EntryQueue {
  char pad[0x18];
};
struct ReleaseQueueSet {
  EntryQueue Buckets[32];
  volatile unsigned int uiStep;
  void Push(MaterialEntry *apEntry, unsigned int auiStepDelay) throw() {
    auiStepDelay += uiStep;
    auiStepDelay &= 31;
    BSResource_EntryQueue_Push(&Buckets[auiStepDelay], apEntry);
  }
};
struct MaterialEntryDB {
  char pad0[0x100];
  char kBase[0x80];  // +0x100
  char kCache[1];    // +0x180
  char pad181[0x100700 - 0x181];
  ReleaseQueueSet ReleaseQueueData;  // +0x100700
};
extern MaterialEntryDB *DAT_1458cf070;
extern unsigned int DAT_145efe574;

struct HandleType {
  MaterialEntry *pEntry;
  HandleType(MaterialEntry *apEntry) throw() : pEntry(apEntry) {}
  ~HandleType() throw() {
    if (pEntry) {
      MaterialEntry *released = pEntry;
      MaterialEntryDB *db = DAT_1458cf070;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction((EntryBase *)released))
        db->ReleaseQueueData.Push(released, 31);
    }
  }
};

static __forceinline bool AcquireIfAvailOrBusy(const ID &arID, HandleType &arHandle) throw() {
  MaterialEntry *p = BSResource_REntryCache_AcquireIfAvailOrBusy(DAT_1458cf070->kCache, arID);
  bool b = p != 0;
  arHandle.pEntry = p ? p : arHandle.pEntry;
  return b;
}
namespace BSMaterialDB {
// src: PC_PDB_2019 0x141c9cfd0
ErrorCode Demand(const char *apNameText, RHandle &arResult, bool abForceReload) {
  if (!apNameText || !*apNameText)
    return RC_INVALID_NAME;
  struct {
    char buffer[260];
    const char *pName;
  } name;
  name.pName = PrepareName(name.buffer, 260, apNameText, "materials\\");
  ID srcID(name.pName);
  if (abForceReload) {
    HandleType ctx(0);
    if (AcquireIfAvailOrBusy(srcID, ctx))
      BSResource_REntryCache_Remove(DAT_1458cf070->kCache, ctx.pEntry);
  }
  ArgsType args;
  args.bDefault = srcID.uiExt == DAT_145efe574;
  MaterialEntryDB *db = DAT_1458cf070;
  ErrorCode eResult = RC_NOT_FOUND;
  MaterialEntry *pEntry = BSResource_REntryCache_Acquire(db->kCache, srcID, BSResource_REntryCache_NoOpFunctor);
  if (pEntry) {
    if (arResult.pEntry == pEntry)
      BSResource_RHandleType_op_assign(&arResult, 0);
    eResult = BSResource_EntryDBBase_DemandEntry(db->kBase, 0, pEntry, arResult, args, true);
  }
  return eResult;
}
} // namespace BSMaterialDB
}   // namespace f4m_141c9cfd0

// @f4 0x141c9d200
// BSMaterialDB::QueuedHandles::QueuedHandles   bsmaterialdb.cpp:226
namespace f4m_141c9d210 {
// BSMaterialDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSMaterialDB_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSMaterialDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142e2e158[];
extern const void* const DAT_142e2e210[];
extern const void* const DAT_142e2e238[];
extern const void* const DAT_142e2e2f0[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSMaterialDB_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSMaterialDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSMaterialDB_QueuedHandles* ConstructBSMaterialDB_QueuedHandles(BSMaterialDB_QueuedHandles* handles, void* arg1, void* arg2)
{
    BSQueuedResourceCollectionBase_ctor(handles, arg1, arg2, false);
    handles->vtable = DAT_142e2e158;
    handles->postFlushNotifyVtable = DAT_142e2e210;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142e2e238;
    handles->postFlushNotifyVtable = DAT_142e2e2f0;
    return handles;
}
}   // namespace f4m_141c9d210

// @f4 0x141c9d270
// BSMaterialDB::QueuedHandles::~QueuedHandles   bsmaterialdb.cpp:229
namespace f4m_141c9d280 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSMaterialDB::QueuedHandles
extern void* DAT_142e2e238[];
extern void* DAT_142e2e2f0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSMaterialDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2e238;
        LockBase::vtable = DAT_142e2e2f0;
    }
    HandleArray handles;
};

void BSMaterialDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace f4m_141c9d280

// @f4 0x141c9d2e0
// BSMaterialDB::QueuedHandles::AddRequest   bsmaterialdb.cpp:238
namespace f4m_141c9d2f0 {
class BSShaderData;

namespace BSMaterialDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            bool bIsEffect;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        kError_None = 0,
        kError_NotExist = 1,
        kError_Busy = 6
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };

    struct EntryBase
    {
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase
    {
    };

    struct DAP
    {
    };

    template <class TTraits>
    class EntryDB;

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TCArgs, class TPolicy, int N>
    struct EntryCacheTraits
    {
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryType;

        template <class TFunctor>
        EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);
        EntryType* AcquireIfExist(const ID& arID);

        uint64_t unk00[0x20];
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            kAction_None = 0,
            kAction_Queue = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arAction, unsigned int auiPriority) const;
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class TEntryDBTraits>
    class EntryDBBase : public EntryDBBaseUtil
    {
    public:
        typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryType;

        ErrorCode QueueToStreamer(const char* apName, EntryType* apEntry, unsigned int auiPriority, const BSMaterialDB::DBTraits::ArgsType& arArgs);

        uint64_t unk00[0x10];
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        void* pFirst;
        void* pLast;
        void* pLock;
    };

    template <>
    class EntryDB<BSMaterialDB::DBTraits>
    {
    public:
        typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>> TraitsType;
        typedef Entry<BSShaderData*, TraitsType::CArgs> EntryType;
        typedef EntryCacheTraits<BSShaderData*, TraitsType::CArgs, DAP, 64> CacheTraitsType;

        uint64_t unk00[0x20];
        EntryDBBase<TraitsType> entryDB;
        REntryCache<CacheTraitsType> cache;
        uint64_t unk280[0x20090];
        // Inferred grouping (name ours): the 32 release queues and their cursor are used as one sub-object.
        struct ReleaseRing
        {
            EntryQueue<EntryType> queues[32];
            int32_t uiIndex;
        };
        ReleaseRing releaseRing;
    };

    namespace SDirectory2
    {
        class Cursor;
        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* apCursor);
        };
        struct ReaderHandlePolicy
        {
        };
    }
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() {}
    T* pPointer;
};

namespace BSResource
{
    namespace SDirectory2
    {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, const ID& arID);
    }
}

class lambda_c4e56dbcbaade9a534b420c52bf14714
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
typedef MaterialEntryDB::EntryType MaterialEntry;

extern uint32_t DAT_145efe574;
extern void BSResource_REntryCache_NoOpFunctor_2(const MaterialEntry& arEntry);
extern void (*DAT_1436d8c38)();
extern MaterialEntryDB* DAT_1458cf070;

BSFixedString* BSFixedString_ctor(BSFixedString* apSelf);
void BSFixedString_ctor_2(BSFixedString* apDest, BSFixedString* apSrc);
void BSFixedString_dtor(BSFixedString* apSelf);

template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer()
    {
        return (uiCapacity & 0x80000000u) ? static_cast<void*>(aLocal) : pData;
    }

    uint32_t uiCapacity;
    uint32_t uiPad04;
    union
    {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& arValue);

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(Allocator::QBuffer())[auiIndex];
    }
};

template <class TDB, int N>
class BSQueuedResourceCollection
{
public:
    struct HandleEntry
    {
        MaterialEntry* pEntry;
        BSFixedString name;
        uint32_t uiNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t ucPriority;
    uint64_t unk10[0x0d];
    uint32_t uiPendingCount;
    uint32_t unk7c;
    uint64_t unk80;
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>> handles;
    uint32_t uiPendingHead;
    uint32_t uiPadcc;
};

namespace BSMaterialDB
{
    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
    {
    public:
        void AddRequest(const BSResource::ID& arID, bool aAllowSearch);
    };

    // src: PC_PDB_2019 0x141c9d2f0
    void QueuedHandles::AddRequest(const BSResource::ID& arID, bool aAllowSearch)
    {
        MaterialEntryDB* pDB = DAT_1458cf070;
        uint32_t uiPriority = ucPriority;
        DBTraits::ArgsType args;
        args.bIsEffect = (arID.uiExt == DAT_145efe574);

        MaterialEntry* pEntry;
        if (aAllowSearch)
        {
            pEntry = pDB->cache.Acquire(arID, BSResource_REntryCache_NoOpFunctor_2);
        }
        else
        {
            pEntry = pDB->cache.AcquireIfExist(arID);
            if (!pEntry)
            {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
                if (BSResource::SDirectory2::Exists(*reader.pPointer, arID))
                {
                    lambda_c4e56dbcbaade9a534b420c52bf14714 functor;
                    functor.pReader = &reader;
                    pEntry = pDB->cache.Acquire(arID, functor);
                }
                BSResource::SDirectory2::HandlePolicy::ReleaseReader(reader.pPointer);
            }
        }

        if (!pEntry)
            return;

        BSFixedString pendingName;
        BSFixedString readyName;
        HandleEntry pendingEntry;
        HandleEntry readyEntry;

        BSResource::EntryDBBaseUtil::RequestAction action = BSResource::EntryDBBaseUtil::kAction_None;
        BSResource::ErrorCode err = pDB->entryDB.RequestEntryAction(pEntry, action, uiPriority);
        if (action == BSResource::EntryDBBaseUtil::kAction_Queue)
            err = pDB->entryDB.QueueToStreamer(nullptr, pEntry, uiPriority, args);

        if (err == BSResource::kError_Busy)
            DAT_1436d8c38();

        bool bHandled = false;
        switch (err)
        {
        case BSResource::kError_Busy:
        {
            BSFixedString* pName = BSFixedString_ctor(&pendingName);
            pendingEntry.pEntry = pEntry;
            BSFixedString_ctor_2(&pendingEntry.name, pName);
            pendingEntry.uiNext = 0xFFFFFFFFu;
            uint32_t uiIndex = handles.Add(static_cast<HandleEntry&&>(pendingEntry));
            BSFixedString_dtor(&pendingEntry.name);
            MaterialEntry* pReleased = pendingEntry.pEntry;
            if (pReleased)
            {
                pDB = DAT_1458cf070;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
                {
                    // Inferred: the ring is reached through one reference here (register assignment depends on it).
                    MaterialEntryDB::ReleaseRing& rRing = pDB->releaseRing;
                    uint32_t uiCurrent = static_cast<uint32_t>(rRing.uiIndex);
                    const uint32_t* pCurrent = &uiCurrent;
                    const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: keep ring-buffer wrap offset separate before bitmask
                    rRing.queues[rSlot & 0x1Fu].Push(pReleased);
                }
            }
            ++uiPendingCount;
            handles[uiIndex].uiNext = uiPendingHead;
            uiPendingHead = uiIndex;
            BSFixedString_dtor(&pendingName);
            bHandled = true;
            break;
        }
        case BSResource::kError_None:
        {
            BSFixedString* pName = BSFixedString_ctor(&readyName);
            readyEntry.pEntry = pEntry;
            BSFixedString_ctor_2(&readyEntry.name, pName);
            readyEntry.uiNext = 0xFFFFFFFFu;
            handles.Add(static_cast<HandleEntry&&>(readyEntry));
            BSFixedString_dtor(&readyEntry.name);
            MaterialEntry* pReleased = readyEntry.pEntry;
            if (pReleased)
            {
                pDB = DAT_1458cf070;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
                {
                    uint32_t uiCurrent = static_cast<uint32_t>(pDB->releaseRing.uiIndex);
                    const uint32_t* pCurrent = &uiCurrent;
                    const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: keep ring-buffer wrap offset separate before bitmask
                    pDB->releaseRing.queues[rSlot & 0x1Fu].Push(pReleased);
                }
            }
            BSFixedString_dtor(&readyName);
            bHandled = true;
            break;
        }
        }
        if (!bHandled)
        {
            MaterialEntryDB* pOwner = DAT_1458cf070;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                uint32_t uiCurrent = static_cast<uint32_t>(pOwner->releaseRing.uiIndex);
                const uint32_t* pCurrent = &uiCurrent;
                const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: preserve add 0x1f before mask
                pOwner->releaseRing.queues[rSlot & 0x1Fu].Push(pEntry);
            }
        }
    }
}
}   // namespace f4m_141c9d2f0

// @f4 0x141c9d7b0
// BSMaterialDB::QueuedHandles::OnErrorImpl   bsmaterialdb.cpp:291
namespace f4m_141c9d7c0 {
// Does nothing (an empty override or callback).
void BSMaterialDB_QueuedHandles_OnErrorImpl()
{
}
}   // namespace f4m_141c9d7c0

// @f4 0x141c9d7c0
// BSMaterialDB::QueuedHandles::TryCompleteTask   bsmaterialdb.cpp:298
namespace f4m_141c9d7d0 {
struct Object_141c9d7d0 {
    uint8_t unk00[0x78]; 
    uint32_t flag;       
};

void BSQueuedResourceCollection_ProcessBusyHandles(Object_141c9d7d0* self, void* arg);

bool BSMaterialDB_QueuedHandles_TryCompleteTask(Object_141c9d7d0* self)
{
    void* local;
    BSQueuedResourceCollection_ProcessBusyHandles(self, &local);
    self->flag = 0;
    return true;
}
}   // namespace f4m_141c9d7d0

// @f4 0x141c9d7f0
// BSMaterialDB::NameContext::NameContext   bsmaterialdb.cpp:37
namespace f4m_141c9d800 {
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSMaterialDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "materials\\");
	return apThis;
}
}   // namespace f4m_141c9d800

// @f4 0x141c9d830
// BSMaterialDB::NameContext::~NameContext   bsmaterialdb.cpp:39
namespace f4m_141c9d840 {
// Does nothing (an empty override or callback).
void BSMaterialDB_NameContext_dtor()
{
}
}   // namespace f4m_141c9d840

// @f4 0x141c9d840
// <lambda_f80d9ef277df4c444c2c5035a2cabcf0>::<lambda_f80d9ef277df4c444c2c5035a2cabcf0>   bsqueuedresourcecollection.h:216
namespace f4m_141c9d850 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_f80d9ef2_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141c9d850

// @f4 0x141c9d850
// <lambda_f80d9ef277df4c444c2c5035a2cabcf0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141c9d860 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f80d9ef2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c9d860

// @f4 0x141c9d8d0
// <lambda_256722035e1c1cca5d443f33bc9d91df>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141c9d8e0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_25672203_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141c9d8e0

// @f4 0x141c9d940
// <lambda_d3b361bb993d54b5d2a127a32ca01514>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141c9d950 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d3b361bb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141c9d950

// @f4 0x141c9d960
// <lambda_d3b361bb993d54b5d2a127a32ca01514>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141c9d970 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_d3b361bb(void* item)
{
    BSResource_EntryDB_Force(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_141c9d970

// @f4 0x141c9d9b0
// <lambda_a4564b34b0c2960e3b7e091236be102c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141c9d9c0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_a4564b34_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141c9d9c0

// @f4 0x141c9d9d0
// <lambda_a4564b34b0c2960e3b7e091236be102c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141c9d9e0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_a4564b34(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_141c9d9e0

// @f4 0x141c9da40
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:415
namespace f4m_141c9da50 {
// Shader entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x141c9da50

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ResourceID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct ShaderEntry;
struct ShaderEntryCache;

extern ShaderEntry DAT_1437892a8;
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* memory);
void BSResource_EntryBase_ctor(ShaderEntry* entry, const ResourceID& id);
ShaderEntry** BSResource_REntryCache_Search(const ShaderEntryCache* cache, const ResourceID& id, const ShaderEntry* tombstone);
ShaderEntry* BSResource_REntryCache_Create(ShaderEntryCache* cache, const ResourceID& id);
void BSResource_REntryCache_RemoveTombstones(ShaderEntryCache* cache);

struct ShaderEntry {
    ResourceID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t shaderData;
    uint64_t loadState;
    uint32_t flags;

    ShaderEntry* Construct(const ResourceID& arID)
    {
        BSResource_EntryBase_ctor(this, arID);
        shaderData = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(ShaderEntry** appTable, uint32_t auiSize, ShaderEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct ShaderEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    ShaderEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    ShaderEntry* BSResource_REntryCache_Acquire(const ResourceID& arID, void (&arFunctor)(const ShaderEntry&));
};

ShaderEntry* ShaderEntryCache::BSResource_REntryCache_Acquire(const ResourceID& arID, void (&arFunctor)(const ShaderEntry&))
{
    ShaderEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        ShaderEntry** ppEntry = BSResource_REntryCache_Search(this, arID, &DAT_1437892a8);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            ShaderEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &DAT_1437892a8;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            ShaderEntry** ppNewTable = static_cast<ShaderEntry**>(BSResource_DAP_Allocate(uiNewSize * sizeof(ShaderEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(ShaderEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                ShaderEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1437892a8)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(ShaderEntry));
            pEntry = pMemory ? static_cast<ShaderEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            BSResource_DAP_Deallocate(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace f4m_141c9da50

// @f4 0x141c9ddd0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:415
namespace f4m_141c9dde0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool BSResource_SDirectory2_Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class BSShaderData;
namespace BSMaterialDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<BSShaderData *,
                         EntryDBTraits<BSMaterialDB::DBTraits,
                                       EntryDB<BSMaterialDB::DBTraits>>::CArgs,
                         DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_c4e56dbcbaade9a534b420c52bf14714 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::BSResource_SDirectory2_Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry DAT_1437892a8;
ResourceEntry **BSResource_REntryCache_Search(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones(Cache *);

// src: PC_PDB_2019 0x141c9dde0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_c4e56dbcbaade9a534b420c52bf14714>(
    const ID &arID, const lambda_c4e56dbcbaade9a534b420c52bf14714 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search(this, arID, &DAT_1437892a8);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1437892a8;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &DAT_1437892a8)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_141c9dde0

// @f4 0x141c9e180
// BSResource::EntryBucketQueue<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,32>::Process<<lambda_bd0b21bd2c85eb   bsresourceentryqueue.h:275
namespace f4m_141c9e190 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry(sink->target, node, index);
    }
}
}   // namespace f4m_141c9e190

// @f4 0x141c9e270
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::ProcessBusyHandles<<lambda_256722035e1c1cca5d443f33bc9d91df> >   bsqueuedresourcecollection.h:192
namespace f4m_141c9e280 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_2(void*, void*, uint32_t);
}
extern void* DAT_1458cf070;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_2(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_2((char*)DAT_1458cf070 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141c9e280

// @f4 0x141c9e390
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::ProcessBusyHandles<<lambda_d3b361bb993d54b5d2a127a32ca01514> >   bsqueuedresourcecollection.h:192
namespace f4m_141c9e3a0 {
extern "C" void* DAT_1458cf070;
extern "C" void BSResource_EntryDB_Force(void* db, void* handle);

struct ResourceEntry_141c9e3a0 {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode_141c9e3a0 {
    ResourceEntry_141c9e3a0* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList_141c9e3a0 {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode_141c9e3a0* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode_141c9e3a0* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode_141c9e3a0*>(localStorage) : heapData;
    }

    uint32_t DrainPending_141c9e3a0();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c9e3a0
uint32_t QueuedResourceList_141c9e3a0::DrainPending_141c9e3a0() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry_141c9e3a0* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_Force(DAT_1458cf070, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace f4m_141c9e3a0

// @f4 0x141c9e540
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>   bsqueuedresourcecollection.h:134
namespace f4m_141c9e550 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSMaterialDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142e2e158[];
extern const void* const DAT_142e2e210[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor(BSQueuedResourceCollection_BSMaterialDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>
BSQueuedResourceCollection_BSMaterialDB* ConstructBSQueuedResourceCollection_BSMaterialDB(BSQueuedResourceCollection_BSMaterialDB* collection)
{
    BSQueuedResourceCollectionBase_ctor(collection);
    collection->vtable = DAT_142e2e158;
    collection->postFlushNotifyVtable = DAT_142e2e210;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_141c9e550

// @f4 0x141c9e590
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::   bstarray.inl:43
namespace f4m_141c9e5a0 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c9e5a0

// @f4 0x141c9e5c0
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::BSTObjectArena<B   bstobjectarena.h:145
namespace f4m_141c9e5d0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141c9e5d0

// @f4 0x141c9e670
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,2>::BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::Handle   bstsmallarray.inl:129
namespace f4m_141c9e680 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_141c9e680

// @f4 0x141c9e6a0
// BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DB   bsresourceentry.h:140
namespace f4m_141c9e6b0 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_141c9e6b0

// @f4 0x141c9e700
// BSResource::EntryDB<BSMaterialDB::DBTraits>::EntryDB<BSMaterialDB::DBTraits>   bsresourceentrydb.h:1385
namespace f4m_141c9e710 {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor(void* p);
extern "C" uint8_t DAT_142e2e118[];

struct _141c9e710_Derived;
extern "C" _141c9e710_Derived* DAT_1458cf070;

struct _141c9e710_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _141c9e710_Base0() { BSResource_IEntryDB_ctor(this); }
};

struct _141c9e710_Base1 {
    uint8_t pad[0x100980];
    _141c9e710_Base1() { BSResource_EntryDBBase_ctor(this); }
};

struct _141c9e710_Base2 {
    uint64_t val;
};

struct _141c9e710_Derived : public _141c9e710_Base0, public _141c9e710_Base1, public _141c9e710_Base2 {
    // src: reasoned name
    _141c9e710_Derived();
};

_141c9e710_Derived::_141c9e710_Derived() {
    _141c9e710_Base2* b = (_141c9e710_Base2*)((char*)this + 0x100a80);
    DAT_1458cf070 = b ? (_141c9e710_Derived*)((char*)b - 0x100a80) : 0;
    vtbl = DAT_142e2e118;
}
}   // namespace f4m_141c9e710

// @f4 0x141c9e770
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::Entry   bsresourceentrydb.h:486
namespace f4m_141c9e780 {
namespace BSMaterialDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    template <typename Traits, typename DB>
    struct EntryDBTraits
    {
    };

    template <typename Traits>
    class EntryDB
    {
    };

    struct ZeroHolder
    {
        volatile uint32_t value;
    };

    struct EntryBucketNode
    {
        uint32_t count;
        char pad04[4];
        void* pHead;
        void* pTail;
    };

    template <typename Traits>
    struct EntryDBBase
    {
        void* pRootLocation;                    // 0x000
        uint32_t resourcePriority;              // 0x008
        uint8_t allowDeadLoadSkipping;          // 0x00c
        char pad00d[0x080 - 0x00d];
        volatile uint32_t ctrlValue;            // 0x080
        char pad084[4];
        void* ppTable;                          // 0x088
        uint32_t tableSize;                     // 0x090
        uint32_t tombstoneCount;                // 0x094
        uint32_t active;                        // 0x098
        uint32_t maxActive;                     // 0x09c
        uint32_t misses;                        // 0x0a0
        char pad0a4[0x100 - 0x0a4];
        char streamer[0x100600 - 0x100];        // 0x100
        EntryBucketNode buckets[32];            // 0x100600
        volatile uint32_t step;                 // 0x100900

    protected:
        EntryDBBase();
    };
}

extern "C" void* BSResource_DAP_Allocate(uint32_t size);
extern "C" void BSResource_Streamer_ctor(void* self);
extern "C" void memset_f(void* dst, int value, uint32_t size);

// src: PC_PDB_2019 0x141c9e780
BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryDBBase()
{
    resourcePriority = 8;
    pRootLocation = nullptr;
    allowDeadLoadSkipping = 0;

    BSResource::ZeroHolder zero = { 0 };
    ctrlValue = zero.value;
    (void)ctrlValue;

    void* allocated = BSResource_DAP_Allocate(0x200);
    tableSize = 0x40;
    tombstoneCount = 0;
    active = 0;
    ppTable = allocated;
    maxActive = 0x10;
    misses = 0;
    memset_f(allocated, 0, 0x200);

    BSResource_Streamer_ctor(streamer);

    int i = 31;
    void** pHead = &buckets[0].pHead;
    do
    {
        ((uint32_t*)pHead)[-2] = 0;
        *pHead = nullptr;
        pHead[1] = pHead;
        pHead += 3;
    } while (--i >= 0);
    step = 0;
}
}   // namespace f4m_141c9e780

// @f4 0x141c9e850
// BSTLocklessQueue::ObjMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB
namespace f4m_141c9e860 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141c9e860

// @f4 0x141c9e870
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,B   bstlocklessqueue.h:386
namespace f4m_141c9e880 {
struct _141c9e880_Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    _141c9e880_Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct _141c9e880_Ring {
    void* buf[16384];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    _141c9e880_Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(_141c9e880_Ring* r, _141c9e880_Entry* e);

struct LockFreeEntryMap_141c9e880 {
    _141c9e880_Entry entries[8192];
    _141c9e880_Ring ring1;
    _141c9e880_Ring ring2;

    LockFreeEntryMap_141c9e880();
};

// Initializes the lock-free entry map and enqueues all 8192 free entries.
// src: reasoned name
LockFreeEntryMap_141c9e880::LockFreeEntryMap_141c9e880() {
    for (int i = 0; i < 8192; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add(&ring2, &entries[i]);
    }
}
}   // namespace f4m_141c9e880

// @f4 0x141c9ea50
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB   bstlocklessqueue.h:193
namespace f4m_141c9ea60 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace f4m_141c9ea60

// @f4 0x141c9ea90
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::REntryC   bsresourceentrycache.h:341
namespace f4m_141c9eaa0 {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable141c9eaa0 {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable141c9eaa0();
};

SlotTable141c9eaa0::SlotTable141c9eaa0()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace f4m_141c9eaa0

// @f4 0x141c9eaf0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:441
namespace f4m_141c9eb00 {
extern const uint32_t DAT_14384d894;    // the 0xDEADBEEF end-of-chain sentinel

struct Value_FUN_141b41ca0
{
    Value_FUN_141b41ca0();
    uint64_t value;
};

struct Block_FUN_141c9e880
{
    Block_FUN_141c9e880();
    char data[0xc0400];
};

// One slot of the slot table: an in-use flag and its value.
struct Slot_141c9eb00
{
    Slot_141c9eb00() : used(0) {}

    uint8_t used;
    Value_FUN_141b41ca0 value;  // 0x08
};

// A pair of indices (-1 when empty) and six pointers.
struct Range_141c9eb00
{
    Range_141c9eb00() : first(-1), last(-1), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0) {}

    int64_t first;
    int64_t last;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
};

// A chained hash table header; its owner points it at the shared sentinel.
struct Table_141c9eb00
{
    Table_141c9eb00() : size(0), free(0), entries(0), capacity(0) {}

    uint32_t size;
    void* free;                 // 0x08
    void* entries;              // 0x10
    const uint32_t* sentinel;   // 0x18
    uint32_t capacity;          // 0x20
};

class Pool_FUN_141c9eb00
{
public:
    Pool_FUN_141c9eb00();

    char buffer[0x20000];
    Block_FUN_141c9e880 block;      // 0x20000
    Slot_141c9eb00 slots[0x2000];   // 0xe0400
    uint32_t count;                 // 0x100400
    char pad100404[0x100440 - 0x100404];
    Range_141c9eb00 range;          // 0x100440
    Table_141c9eb00 table;          // 0x100480
};

Pool_FUN_141c9eb00::Pool_FUN_141c9eb00() : count(0)
{
    table.sentinel = &DAT_14384d894;
    range.first = 0;
    range.last = 0;
    memset(buffer, 0, sizeof(buffer));
}
}   // namespace f4m_141c9eb00

// @f4 0x141c9ebf0
// BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:436
namespace f4m_141c9ec00 {
void BSFixedString_ctor_3(void* string, void* other);

struct Entry_141c9ec00 {
    unsigned char flag;  // 00
    char unk01[7];
    char name[8];        // 08
};

// src: reasoned; sets the flag from *flag and copies the name; returns the entry. Name unknown.
Entry_141c9ec00* EntryDBTraits_CArgs_ctor(Entry_141c9ec00* entry, void* name, const unsigned char* flag)
{
    entry->flag = *flag;
    BSFixedString_ctor_3(entry->name, name);
    return entry;
}
}   // namespace f4m_141c9ec00

// @f4 0x141c9ec20
// BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs::CArgs   bsresourceentrydb.h:440
namespace f4m_141c9ec30 {
struct RefPtr {
    void* pointee;
};

void BSFixedString_ctor_3(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* EntryDBTraits_CArgs_ctor_2(FlaggedHolder* self, const FlaggedHolder* rhs)
{
    self->flag = rhs->flag;
    BSFixedString_ctor_3(&self->ref, &rhs->ref);
    return self;
}
}   // namespace f4m_141c9ec30

// @f4 0x141c9ec50
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:109
namespace f4m_141c9ec60 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_2(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    BSFixedString_ctor_2(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_141c9ec60

// @f4 0x141c9eca0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::HandleEntry   bsqueuedresourcecollection.h:104
namespace f4m_141c9ecb0 {
void BSFixedString_ctor_2(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_2(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	BSFixedString_ctor_2(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace f4m_141c9ecb0

// @f4 0x141c9ed30
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::~BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>
namespace f4m_141c9ed40 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner141c9ed40 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner141c9ed40();
};

// The members and the base are torn down.
Owner141c9ed40::~Owner141c9ed40()
{
}
}   // namespace f4m_141c9ed40

// @f4 0x141c9ed80
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::~BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB:   bstarray.inl:155
namespace f4m_141c9ed90 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c9ed90

// @f4 0x141c9eda0
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::~BSTObjectArena<   bstobjectarena.h:149
namespace f4m_141c9edb0 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace f4m_141c9edb0

// @f4 0x141c9eef0
// BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,2>::~BSTSmallArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::Handl
namespace f4m_141c9ef00 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c9ef00

// @f4 0x141c9ef20
// BSResource::EntryDB<BSMaterialDB::DBTraits>::~EntryDB<BSMaterialDB::DBTraits>   bsresourceentrydb.h:1388
namespace f4m_141c9ef30 {
// src: RTTI identifies BSResource::EntryDB<BSMaterialDB::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8;};
struct Pool;
struct Drain {void BSResource_EntryBucketQueue_Process(Pool**);};
struct Embedded {void* field0;void BSResource_REntryCache_Clear();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void BSResource_EntryDBBase_EmptyLoadQueue();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x100600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x100508);}
};
void BSResource_DAP_Deallocate(void*);void BSResource_IEntryDB_dtor(void*);
extern void* DAT_1458cf070;
extern const unsigned char DAT_142e2e118[];
namespace BSMaterialDB {struct DBTraits;}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSMaterialDB::DBTraits>::~EntryDB(){vtable=DAT_142e2e118;{Pool* current=&pool;current->BSResource_EntryDBBase_EmptyLoadQueue();Pool* context=current;for(unsigned __int64 i=32;i;--i)current->Drains().BSResource_EntryBucketQueue_Process(&context);DAT_1458cf070=0;StringEntry* end=current->StringEnd();for(int i=8191;i>=0;--i)(--end)->name.~BSFixedString();current->field80.BSResource_REntryCache_Clear();BSResource_DAP_Deallocate(current->allocation);}BSResource_IEntryDB_dtor(this);}
}   // namespace f4m_141c9ef30

// @f4 0x141c9efe0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::~EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::Entr   bsresourceentrydb.h:488
namespace f4m_141c9eff0 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct Cls_141c9eff0 {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
};

extern "C" void BSResource_EntryDBBase_dtor(Cls_141c9eff0* self)
{
    int edi = 0x1fff;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x100508;
    do {
        rbx -= 0x10;
        BSFixedString_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* rcx = self->unk88;
    BSResource_DAP_Deallocate(rcx);
}
}   // namespace f4m_141c9eff0

// @f4 0x141c9f070
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::~REntry   bsresourceentrycache.h:346
namespace f4m_141c9f080 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor(NiAVObject* object)
{
    BSResource_REntryCache_Clear(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace f4m_141c9f080

// @f4 0x141c9f090
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:449
namespace f4m_141c9f0a0 {
void BSFixedString_dtor(void* string);

struct Entry_141c9f0a0 {
    char name[0x10];
};

struct Table_141c9f0a0 {
    char unk00[0xe0408];
    Entry_141c9f0a0 entries[0x2000];  // e0408
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void BSResource_Streamer_dtor(Table_141c9f0a0* table)
{
    int i = 0x1fff;
    Entry_141c9f0a0* entry = table->entries + 0x2000;
    for (; i >= 0; --i) {
        --entry;
        BSFixedString_dtor(entry);
    }
}
}   // namespace f4m_141c9f0a0

// @f4 0x141c9f0d0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::~HandleEntry   bsqueuedresourcecollection.h:117
namespace f4m_141c9f0e0 {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

// A queued entry handle: the entry pointer, then its name.  // src: PDB 1.10.155
struct MaterialEntryHandle
{
    BSMaterialEntry* pEntry;  // 0x00
    BSFixedString Name;       // 0x08
};

extern BSMaterialDB* DAT_1458cf070;   // material entry database singleton
extern char BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSMaterialEntry* apEntry);                                   // release action
extern void BSResource_EntryQueue_Push(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);
extern void BSFixedString_dtor(BSFixedString* name);

// Destroys an entry handle: releases its name, then returns the entry to the release queue.
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::~HandleEntry
// src: PDB 1.10.155
void BSQueuedResourceCollection_HandleEntry_dtor(MaterialEntryHandle* handle)
{
    BSFixedString_dtor(&handle->Name);
    BSMaterialEntry* pEntry = handle->pEntry;
    if (pEntry != nullptr)
    {
        BSMaterialDB* pDB = DAT_1458cf070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            BSResource_EntryQueue_Push(&pDB->ReleaseQueue.Buckets[uiIndex], pEntry);
        }
    }
}
}   // namespace f4m_141c9f0e0

// @f4 0x141c9f130
// BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSMaterialDB::DBTrai   bsresourceentrydb.h:353
namespace f4m_141c9f140 {
// src: PC_PDB_2019 0x141c9f140

class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSShaderData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[65632];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* DAT_1458cf070;

namespace BSResource {

template <>
RHandleType<
    Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
    EntryDB<BSMaterialDB::DBTraits>
>& RHandleType<
    Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
    EntryDB<BSMaterialDB::DBTraits>
>::operator=(Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSMaterialDB::DBTraits>* db = DAT_1458cf070;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace f4m_141c9f140

// @f4 0x141c9f2f0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::`scalar deleting destructor'
namespace f4m_141c9f300 {
// src: PC_PDB_2019 0x141c9f300
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t slot08;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c9f300
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_destructor(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace f4m_141c9f300

// @f4 0x141c9f380
// BSResource::EntryDB<BSMaterialDB::DBTraits>::`scalar deleting destructor'
namespace f4m_141c9f390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryDB_dtor(void*, int);

void* BSResource_EntryDB_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c9f390

// @f4 0x141c9f3e0
// BSShaderData::`scalar deleting destructor'
namespace f4m_141c9f3f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSShaderData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSShaderData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSShaderData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c9f3f0

// @f4 0x141c9f440
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::`scalar deleting destructor'
namespace f4m_141c9f450 {
struct RefObject;
struct ObjectPool;
struct ReleaseManager;

// The holder's second member; only its destructor is called here.
struct Member
{
    void* unk00;
};

// One per-frame list of objects whose last reference was dropped (lock, head, tail).
struct ReleaseQueue
{
    int lock;
    void* head;
    void* tail;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(RefObject* obj);
void BSResource_EntryQueue_Push(ReleaseQueue* queue, RefObject* obj);
void BSFixedString_dtor(Member* member);
void MemoryManager_UpdateInitState(ObjectPool* pool, int* state);
void MemoryManager_Deallocate(ObjectPool* pool, void* mem, int flags);

extern ReleaseManager* DAT_1458cf070;
extern ObjectPool DAT_1438cc980;
extern int DAT_1438cce00;

struct Holder
{
    RefObject* obj;
    Member member;
    Holder* BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(unsigned int flags);
};

// Destroys the holder: tears down the member at +8, then drops the reference it holds; an object whose last
// reference goes is queued on the release manager's list for the previous of its 32 frames. With bit 0 of flags
// set, the holder's memory goes back to its pool (initialised on first use).
Holder* Holder::BSQueuedResourceCollection_HandleEntry_scalar_deleting_destructor(unsigned int flags)
{
    BSFixedString_dtor(&member);
    RefObject* object = obj;
    if (object)
    {
        ReleaseManager* manager = DAT_1458cf070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object))
        {
            char* base = (char*)manager;
            unsigned int previous = *(unsigned int*)(base + 0x100a00) + 31;
            const unsigned int* frame = &previous;
            BSResource_EntryQueue_Push((ReleaseQueue*)(base + 0x100700) + (*frame & 31), object);
        }
    }
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c9f450

// @f4 0x141c9f4f0
// BSMaterialDB::QueuedHandles::`scalar deleting destructor'
namespace f4m_141c9f500 {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSMaterialDB::QueuedHandles
extern void* DAT_142e2e238[];
extern void* DAT_142e2e2f0[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSMaterialDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = DAT_142e2e238;
        LockBase::vtable = DAT_142e2e2f0;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BSMaterialDB_QueuedHandles_scalar_deleting_destructor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141c9f500

// @f4 0x141c9f5b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:534
namespace f4m_141c9f5c0 {
struct _141c9f5c0_VolInt {
    volatile long v;
    _141c9f5c0_VolInt() {}
    explicit _141c9f5c0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9f5c0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9f5c0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailImpl(_141c9f5c0_Lock* self, void* arg);
}


struct _141c9f5c0_Lock {
    _141c9f5c0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9f5c0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9f5c0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9f5c0(void* arg);
};


void _141c9f5c0_Lock::WithReadLock_141c9f5c0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9f5c0

// @f4 0x141c9f660
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:254
namespace f4m_141c9f670 {
struct _141c9f670_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9f670_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1437892a8[];
_141c9f670_Key** BSResource_REntryCache_Search(void* self, const _141c9f670_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailable(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9f670(void* self, const _141c9f670_Key* key) {
    _141c9f670_Key** p = BSResource_REntryCache_Search(self, key, DAT_1437892a8);
    if (p && *p && *p != (_141c9f670_Key*)DAT_1437892a8) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9f670

// @f4 0x141c9f6e0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:548
namespace f4m_141c9f6f0 {
struct _141c9f6f0_VolInt {
    volatile long v;
    _141c9f6f0_VolInt() {}
    explicit _141c9f6f0_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9f6f0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9f6f0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl(_141c9f6f0_Lock* self, void* arg);
}


struct _141c9f6f0_Lock {
    _141c9f6f0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9f6f0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9f6f0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9f6f0(void* arg);
};


void _141c9f6f0_Lock::WithReadLock_141c9f6f0(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9f6f0

// @f4 0x141c9f790
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:275
namespace f4m_141c9f7a0 {
struct _141c9f7a0_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9f7a0_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1437892a8[];
_141c9f7a0_Key** BSResource_REntryCache_Search(void* self, const _141c9f7a0_Key* key, void* sentinel);
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9f7a0(void* self, const _141c9f7a0_Key* key) {
    _141c9f7a0_Key** p = BSResource_REntryCache_Search(self, key, DAT_1437892a8);
    if (p && *p && *p != (_141c9f7a0_Key*)DAT_1437892a8) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9f7a0

// @f4 0x141c9f810
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:562
namespace f4m_141c9f820 {
struct _141c9f820_VolInt {
    volatile long v;
    _141c9f820_VolInt() {}
    explicit _141c9f820_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9f820_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9f820_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_141c9f820_Lock* self, void* arg);
}


struct _141c9f820_Lock {
    _141c9f820_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9f820_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9f820_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9f820(void* arg);
};


void _141c9f820_Lock::WithReadLock_141c9f820(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9f820

// @f4 0x141c9f8c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:296
namespace f4m_141c9f8d0 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1437892a8;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1437892a8);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1437892a8 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_141c9f8d0

// @f4 0x141c9f940
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:92
namespace f4m_141c9f950 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace f4m_141c9f950

// @f4 0x141c9f9d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acquire   bsresourceentrycache.h:167
namespace f4m_141c9f9e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_141c9f9e0

// @f4 0x141c9fb50
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::Add   bstarray.inl:602
namespace f4m_141c9fb60 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown141c9fb60Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown141c9fb60Functor {
    const void* const* vtable;
    Unknown141c9fb60Allocator* allocator;
};

struct Unknown141c9fb60Field {
    void* unk00;
};

void BSFixedString_ctor_2(Unknown141c9fb60Field* field, Unknown141c9fb60Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown141c9fb60Item {
    Unknown141c9fb60Item(Unknown141c9fb60Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_2(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown141c9fb60Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown141c9fb60 {
public:
    Unknown141c9fb60Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown141c9fb60Item*>(items);
    }

    uint32_t BSTArray_Add(Unknown141c9fb60Item& item);

    Unknown141c9fb60Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown141c9fb60::BSTArray_Add(Unknown141c9fb60Item& item)
{
    Unknown141c9fb60Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown141c9fb60Item(static_cast<Unknown141c9fb60Item&&>(item));
    return index;
}
}   // namespace f4m_141c9fb60

// @f4 0x141c9fc00
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_141c9fc10 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_141c9fc10

// @f4 0x141c9fc70
// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry,BSTSmallArrayHeapAllocator<48> >::AddUninitialized   bstarray.inl:731
namespace f4m_141c9fc80 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141c9fc80

// @f4 0x141c9fcc0
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_141c9fcd0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141c9fcd0

// @f4 0x141c9fd30
// BSResource::EntryDB<BSMaterialDB::DBTraits>::CachedGetAt   bsresourceentrydb.h:1664
namespace f4m_141c9fd40 {
struct Node_141c9fd40;

// A counted pointer to a node.
struct NodePtr_141c9fd40
{
    void BSResource_RHandleType_op_assign(Node_141c9fd40* node); // assigns

    Node_141c9fd40* node;
};

struct List_141c9fd40
{
    Node_141c9fd40* BSResource_REntryCache_AcquireIfAvailOrBusy(Node_141c9fd40* from); // the next node
    Node_141c9fd40* BSResource_REntryCache_AcquireIfAvail(Node_141c9fd40* from); // the previous node
};

struct Owner_141c9fd40
{
    bool BSResource_EntryDB_CachedGetAt(Node_141c9fd40* from, NodePtr_141c9fd40* result, bool forward);

    uint8_t        unk000[0x180];
    List_141c9fd40 list; // 0x180
};

// Moves the result to the next or previous node from the given one; returns whether there was one.
bool Owner_141c9fd40::BSResource_EntryDB_CachedGetAt(Node_141c9fd40* from, NodePtr_141c9fd40* result, bool forward)
{
    Node_141c9fd40* node = forward ? list.BSResource_REntryCache_AcquireIfAvailOrBusy(from) : list.BSResource_REntryCache_AcquireIfAvail(from);
    bool found = node != NULL;
    if (result->node == node)
    {
        result->BSResource_RHandleType_op_assign(NULL);
    }
    result->BSResource_RHandleType_op_assign(node);
    return found;
}
}   // namespace f4m_141c9fd40

// @f4 0x141c9fda0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::CachedGetAt   bsresourceentrydb.h:830
namespace f4m_141c9fdb0 {
// BSResource_EntryDBBase_CachedGetAt: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool BSResource_EntryDBBase_CachedGetAt(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDBBase_CachedGetAt(void* key, FoundObject*& found, bool second)
{
    found = second ? table.BSResource_REntryCache_AcquireIfAvailOrBusy(key) : table.BSResource_REntryCache_AcquireIfAvail(key);
    return found != 0;
}
}   // namespace f4m_141c9fdb0

// @f4 0x141c9fdf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::CancelEntry   bsresourceentrydb.h:1227
namespace f4m_141c9fe00 {
struct EntryNode_141c9fe00 {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode_141c9fe00* apEntry);
extern "C" void BSResource_EntryQueue_Push(void* apQueue, EntryNode_141c9fe00* apEntry);

struct QueueSlot_141c9fe00 {
    EntryNode_141c9fe00* pHead;
    EntryNode_141c9fe00** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c9fe00* apEntry) {
        BSResource_EntryQueue_Push(this, apEntry);
    }
};

struct BucketQueue_141c9fe00 {
    QueueSlot_141c9fe00 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c9fe00* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_141c9fe00 {
    uint64_t aHeader[131264];
    BucketQueue_141c9fe00 CancelQueue;

    void CancelEntry(EntryNode_141c9fe00* apEntry);
};

// src: PC_PDB_2019 0x141c9fe00
void EntryDBBase_141c9fe00::CancelEntry(EntryNode_141c9fe00* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_141c9fe00

// @f4 0x141c9fe40
// BSResource::EntryDB<BSMaterialDB::DBTraits>::CancelLoads   bsresourceentrydb.h:1688
namespace f4m_141c9fe50 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue(void*);

void BSResource_EntryDB_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue(&apArg1->m100);
}
}   // namespace f4m_141c9fe50

// @f4 0x141c9ff20
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_141c9ff30 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_141c9ff30

// @f4 0x141ca0070
// BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB   bstlocklessqueue.h:202
namespace f4m_141ca0080 {
// BSTLocklessQueue_PtrMultiProdCons_Clear: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141ca0080 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141ca0080 {
    void BSTLocklessQueue_PtrMultiProdCons_Clear();

    uint64_t       table[0x4000];  // 0
    Bucket_141ca0080 buckets[4];    // 20000
};

void Object_141ca0080::BSTLocklessQueue_PtrMultiProdCons_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141ca0080

// @f4 0x141ca00b0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Clear   bsresourceentrycache.h:756
namespace f4m_141ca00c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_141ca00c0

// @f4 0x141ca0190
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_141ca01a0 {
// A block of queued pointers; the link to the next block follows the items.
struct QueueBlock
{
    void* items[128];  // 000
    QueueBlock* next;  // 400
};

// Block-linked FIFO of pointers: items are read from the head block and
// written to the tail block.
struct BlockQueue
{
    void* allocator;          // 00
    QueueBlock* head;         // 08
    QueueBlock** tailLink;    // 10
    QueueBlock* tail;         // 18
    QueueBlock* freeBlocks;   // 20
    void** writePos;          // 28
    void** readPos;           // 30
    int32_t count;            // 38

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
    void BSTObjectArena_ClearFront(bool releaseBlock);
};

// Drops the front item; once the head block is used up it is released to the
// allocator or kept on the free list.
void BlockQueue::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readPos;
    if (readPos >= head->items + 128) {
        QueueBlock* next = head->next;
        if (head == tail) {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        } else {
            readPos = next->items;
        }
        if (releaseBlock) {
            BSTObjectArenaScrapAlloc_Deallocate(head);
        } else {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141ca01a0

// @f4 0x141ca0230
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Create   bsresourceentrycache.h:770
namespace f4m_141ca0240 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_141ca0240

// @f4 0x141ca02b0
// BSResource::EntryDB<BSMaterialDB::DBTraits>::Demand   bsresourceentrydb.h:1604
namespace f4m_141ca02c0 {
// The owner whose +0x100 list is forwarded.  src: reasoned name
struct Owner {
    char pad00[0x100];
};

extern "C" void BSResource_EntryDBBase_Demand(void* self, uint32_t zero, void* a, void* b, uint8_t c, uint64_t d);

// Forwards the call to the +0x100 sub-object with a zero second argument.
// src: reasoned name
void BSResource_EntryDB_Demand(Owner* self, void* a, void* b, uint8_t c, uint64_t d)
{
    BSResource_EntryDBBase_Demand((char*)self + 0x100, 0, a, b, c, d);
}
}   // namespace f4m_141ca02c0

// @f4 0x141ca02e0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::Demand   bsresourceentrydb.h:914
namespace f4m_141ca02f0 {
struct FUN_141ca02f0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_2();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_op_assign(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry(FUN_141ca02f0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand(FUN_141ca02f0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor_2);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &args);
        }
        SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_DemandEntry(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_141ca02f0

// @f4 0x141ca03f0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::Demand   bsresourceentrydb.h:1078
namespace f4m_141ca0400 {
void BSResource_EntryDBBase_Demand(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_141ca0400

// @f4 0x141ca0420
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::DemandEntry   bsresourceentrydb.h:723
namespace f4m_141ca0430 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_op_assign(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSMaterialDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_op_assign(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        BSMaterialDB_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_141ca0430

// @f4 0x141ca05e0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::DoClearHandles   bsqueuedresourcecollection.h:237
namespace f4m_141ca05f0 {
void BSTArray_Clear(void*, bool);

void BSQueuedResourceCollection_DoClearHandles(void* apArg1)
{
    BSTArray_Clear((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_141ca05f0

// @f4 0x141ca05f0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::DoForceLoad   bsqueuedresourcecollection.h:260
namespace f4m_141ca0600 {
void BSQueuedResourceCollection_ProcessBusyHandles(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141ca0600

// @f4 0x141ca0610
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::DoGetBusyHandleCount   bsqueuedresourcecollection.h:234
namespace f4m_141ca0620 {
struct UnkTarget_141ca0620
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_141ca0620
{
    UnkTarget_141ca0620* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_141ca0620
{
    unsigned int capacity;  // 0x00
    UnkSlot_141ca0620* heapSlots;     // 0x08

    UnkSlot_141ca0620* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_141ca0620*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_141ca0620
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_141ca0620 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount(UnkSlotList_141ca0620* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_141ca0620* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_141ca0620

// @f4 0x141ca06b0
// BSResource::EntryDB<BSMaterialDB::DBTraits>::DoLoadIfSameOrBetter   bsresourceentrydb.h:1371
namespace f4m_141ca06c0 {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter(self + 0x100, a, 1); }
}   // namespace f4m_141ca06c0

// @f4 0x141ca06c0
// BSResource::EntryDB<BSMaterialDB::DBTraits>::DoMergeLoadsFromTo   bsresourceentrydb.h:1369
namespace f4m_141ca06d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule(&apArg1->m200);
}
}   // namespace f4m_141ca06d0

// @f4 0x141ca06d0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::DoOnRequeue   bsqueuedresourcecollection.h:213
namespace f4m_141ca06e0 {
void BSQueuedResourceCollection_ProcessBusyHandles_2(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue(void* apThis, void* apUnused, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_2(apThis, &iValue);
}
}   // namespace f4m_141ca06e0

// @f4 0x141ca06f0
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::DoRegisterPostFlush   bsqueuedresourcecollection.h:230
namespace f4m_141ca0700 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* DAT_1458cf070;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(DAT_1458cf070, field, object->unknown00f);
}
}   // namespace f4m_141ca0700

// @f4 0x141ca0800
// BSResource::EntryDB<BSMaterialDB::DBTraits>::FlushReleases   bsresourceentrydb.h:1691
namespace f4m_141ca0810 {
void BSResource_EntryBucketQueue_Process(void* object, char** base);

struct Object_141ca0810 {
    char unk00[0x100];
    char data[0x100600];  // 100
    char tail[8];         // 100700
};

// src: reasoned; runs BSResource_EntryBucketQueue_Process on the +0x100700 part with the address of the +0x100 base. Name unknown.
void BSResource_EntryDB_FlushReleases(Object_141ca0810* object)
{
    char* base = object->data;
    BSResource_EntryBucketQueue_Process(base + 0x100600, &base);
}
}   // namespace f4m_141ca0810

// @f4 0x141ca0830
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::ForceLoad   bsqueuedresourcecollection.h:249
namespace f4m_141ca0840 {
void BSQueuedResourceCollection_ProcessBusyHandles(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_141ca0840

// @f4 0x141ca0850
// BSResource::EntryDB<BSMaterialDB::DBTraits>::Forget   bsresourceentrydb.h:1737
namespace f4m_141ca0860 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSResource_REntryCache_Remove(unsigned __int64, unsigned __int64);
void BSResource_RHandleType_op_assign(Arg1*, unsigned int);

void BSResource_EntryDB_Forget(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	BSResource_REntryCache_Remove(auiArg0 + 0x180, v0);
	BSResource_RHandleType_op_assign(apArg1, 0);
}
}   // namespace f4m_141ca0860

// @f4 0x141ca0880
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::GenerateKey   bsqueuedresourcecollection.h:182
namespace f4m_141ca0890 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSMaterialDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca0890
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141ca0890

// @f4 0x141ca08d0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_141ca08e0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_2();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, BSResource_REntryCache_NoOpFunctor_2);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_141ca08e0

// @f4 0x141ca0990
// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141ca09a0 {
extern unsigned char DAT_145efe580[];
extern void* DAT_1458cf070;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458cf070 == 0)
    {
        DAT_1458cf070 = BSResource_EntryDB_ctor(DAT_145efe580);
    }
}
}   // namespace f4m_141ca09a0

// @f4 0x141ca09c0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_141ca09d0 {
extern unsigned char DAT_145efe580[];
extern void* DAT_1458cf070;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458cf070 == 0)
    {
        DAT_1458cf070 = BSResource_EntryDB_ctor(DAT_145efe580);
    }
}
}   // namespace f4m_141ca09d0

// @f4 0x141ca09f0
// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141ca0a00 {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* g_1458cf070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDM::KillSDM()
{
    if (g_1458cf070) {
        g_1458cf070->~BSResource_EntryDBBSMaterialDB_DBTraits();
        g_1458cf070 = nullptr;
    }
}
}   // namespace f4m_141ca0a00

// @f4 0x141ca0a20
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141ca0a30 {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* g_1458cf070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits>>>>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458cf070) {
        g_1458cf070->~BSResource_EntryDBBSMaterialDB_DBTraits();
        g_1458cf070 = nullptr;
    }
}
}   // namespace f4m_141ca0a30

// @f4 0x141ca0a60
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::NoOpFun   bsresourceentrycache.h:69
namespace f4m_141ca0a70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSResource_REntryCache_NoOpFunctor()
{
}
}   // namespace f4m_141ca0a70

// @f4 0x141ca0a70
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::OnErrorImpl   bsqueuedresourcecollection.h:244
namespace f4m_141ca0a80 {
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl()
{
}
}   // namespace f4m_141ca0a80

// @f4 0x141ca0a80
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_141ca0a90 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141ca0a90

// @f4 0x141ca0a90
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::PageEndT   bstobjectarena.h:68
namespace f4m_141ca0aa0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141ca0aa0

// @f4 0x141ca0f20
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:273
namespace f4m_141ca0f30 {
struct TrackedTreeObj_141ca0f30 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_141ca0f30 {
    uint64_t fields0[2];
    TaggedRBNode_141ca0f30* left;
    TaggedRBNode_141ca0f30* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_141ca0f30* obj;

    TaggedRBNode_141ca0f30* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141ca0f30*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_141ca0f30 {
    uint8_t headerData[0x100490];
    TaggedRBNode_141ca0f30* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove(TaggedRBNode_141ca0f30* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_141ca0f30* PruneExpiredTreeNodes_141ca0f30(RBTreeOwner_141ca0f30* owner, TaggedRBNode_141ca0f30** freeList) {
    TaggedRBNode_141ca0f30* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_141ca0f30* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_141ca0f30* child = cur;
        TaggedRBNode_141ca0f30* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_141ca0f30* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_141ca0f30

// @f4 0x141ca10c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::QueueToStreamer   bsresourceentrydb.h:549
namespace f4m_141ca10d0 {
namespace BSResource {

struct Entry_141ca10d0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_141ca10d0 {
    const char* pData;
};

struct CArgs_141ca10d0 {
    uint8_t b0;
    BSFixedString_141ca10d0 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_141ca10d0* BSFixedString_ctor_4(BSResource::BSFixedString_141ca10d0* dst, const char* src);
BSResource::BSFixedString_141ca10d0* BSFixedString_ctor_3(BSResource::BSFixedString_141ca10d0* dst, const BSResource::BSFixedString_141ca10d0* src);
void BSFixedString_dtor(BSResource::BSFixedString_141ca10d0* str);
bool BSResource_Streamer_Request(void* streamer, BSResource::Entry_141ca10d0* entry, uint32_t prio, const BSResource::CArgs_141ca10d0* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* db, BSResource::Entry_141ca10d0* entry, const BSResource::CArgs_141ca10d0* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_141ca10d0 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_141ca10d0* apEntry, uint32_t auiPriority, const CArgs_141ca10d0& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141ca10d0
uint32_t EntryDBBase_141ca10d0::QueueToStreamer(const char* apPath, Entry_141ca10d0* apEntry, uint32_t auiPriority, const CArgs_141ca10d0& arArgs) {
    BSFixedString_141ca10d0 tmp;
    BSFixedString_141ca10d0* pTmp = BSFixedString_ctor_4(&tmp, apPath);

    CArgs_141ca10d0 local;
    local.b0 = arArgs.b0;
    BSFixedString_ctor_3(&local.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request(kStreamer, apEntry, auiPriority, &local)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_141ca10d0

// @f4 0x141ca11d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Remove   bsresourceentrycache.h:725
namespace f4m_141ca11e0 {
// addr: 0x14036ea70
// src: PC_PDB_2019 0x14036ea70
// src: public symbol name, PC_PDB_2019 0x14036ea70

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ID_14036ea70;
struct Entry_14036ea70;

extern Entry_14036ea70 DAT_1437892a8;

// BSSafeSleep
struct SafeSleep_14036ea70
{
    SafeSleep_14036ea70() : uiCount(0) {}

    void Wait()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSTAtomicValue
template <class T>
struct AtomicValue_14036ea70
{
    T CompareExchange(T aOld, T aNew) { return _InterlockedCompareExchange((long*)&value, (long)aNew, (long)aOld); }
    T Exchange(T aNew) { return _InterlockedExchange((long*)&value, (long)aNew); }

    T value;
};

// BSResource::REntryCache
class REntryCache_14036ea70
{
public:
    void BSResource_REntryCache_Remove(Entry_14036ea70* apEntry);

private:
    void BSResource_REntryCache_RemoveTombstones();
    Entry_14036ea70** BSResource_REntryCache_Search(const ID_14036ea70& aId, const Entry_14036ea70* const apTombstone) const;

    AtomicValue_14036ea70<volatile uint32_t> Lock;     // 0x00
    Entry_14036ea70** pTable;       // 0x08
    uint32_t TableSize;             // 0x10
    uint32_t TombstoneCount;        // 0x14
    uint32_t Active;                // 0x18
    uint32_t MaxActive;             // 0x1c
    uint32_t Misses;                // 0x20
};

void REntryCache_14036ea70::BSResource_REntryCache_Remove(Entry_14036ea70* apEntryArg)
{
    Entry_14036ea70* apEntry = apEntryArg;
    SafeSleep_14036ea70 sleeper;
    while (Lock.CompareExchange(0, 0x80000000) != 0)
        sleeper.Wait();
    _mm_mfence();

    Entry_14036ea70** ppSlot = BSResource_REntryCache_Search(*(const ID_14036ea70*)apEntry, &DAT_1437892a8);
    if (ppSlot && apEntry == *ppSlot)
    {
        *ppSlot = &DAT_1437892a8;
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            BSResource_REntryCache_RemoveTombstones();
    }

    _mm_mfence();
    Lock.Exchange(0);
}
}   // namespace f4m_141ca11e0

// @f4 0x141ca12a0
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_141ca12b0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_141ca12b0

// @f4 0x141ca1320
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::RemoveT   bsresourceentrycache.h:881
namespace f4m_141ca1330 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1437892a8;

struct _141ca1330_Entry {
    uint32_t hash;
};

struct BSTScatterTable_141ca1330 {
    uint64_t f00;
    _141ca1330_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _141ca1330_Page {
    _141ca1330_Entry* items[128];
    _141ca1330_Page* next;
};

struct _141ca1330_Iter {
    _141ca1330_Entry** cur;
    _141ca1330_Page* page;

    _141ca1330_Iter(_141ca1330_Entry** c, _141ca1330_Page* p) : cur(c), page(p) {}
    bool operator!=(const _141ca1330_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _141ca1330_Alloc {
    uint64_t unk00;
    _141ca1330_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _141ca1330_ChunkQueue {
    _141ca1330_Alloc alloc;
    _141ca1330_Page* head;
    _141ca1330_Page** tailNext;
    _141ca1330_Page* tail;
    _141ca1330_Page* freeList;
    _141ca1330_Entry** tailEnd;
    _141ca1330_Entry** headPtr;
    uint32_t count;

    _141ca1330_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_141ca1330_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _141ca1330_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _141ca1330_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_141ca1330_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_141ca1330_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_141ca1330_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _141ca1330_Entry** EndPtr() const {
        _141ca1330_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _141ca1330_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _141ca1330_Iter(EndPtr(), NULL)
            : _141ca1330_Iter(head ? headPtr : NULL, head);
    }

    _141ca1330_Iter End() const {
        return _141ca1330_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_141ca1330::RehashClearTombstones() {
    if (count != 0) {
        _141ca1330_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _141ca1330_Entry* const* slot = &buckets[i];
            _141ca1330_Entry* e = *slot;
            if (e && e != (_141ca1330_Entry*)&DAT_1437892a8) {
                _141ca1330_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _141ca1330_Iter it = queue.Begin();
        _141ca1330_Iter end = queue.End();
        while (it != end) {
            _141ca1330_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _141ca1330_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_141ca1330

// @f4 0x141ca15a0
// BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>::ReplicateIfAvailable   bsresourceentry.h:207
namespace f4m_141ca15b0 {
class NiTexture_141ca15b0;

template <class T>
struct BSTAtomicValue_141ca15b0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture_141ca15b0
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture_141ca15b0* BSResource_Entry_ReplicateIfAvailable();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141ca15b0<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141ca15b0
EntryTexture_141ca15b0* EntryTexture_141ca15b0::BSResource_Entry_ReplicateIfAvailable()
{
    EntryTexture_141ca15b0* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace f4m_141ca15b0

// @f4 0x141ca15f0
// BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>::ReplicateIfAvailableOrBusy   bsresourceentry.h:223
namespace f4m_141ca1600 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange_14036f210(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy_141ca1600();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141ca1600
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy_141ca1600()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange_14036f210(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace f4m_141ca1600

// @f4 0x141ca1640
// BSResource::EntryDB<BSMaterialDB::DBTraits>::Request   bsresourceentrydb.h:1429
namespace f4m_141ca1650 {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*DAT_1436d8c38)();

uint32_t BSResource_EntryDBBase_Request(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_Request(Object* object, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value)
{
    uint32_t result = BSResource_EntryDBBase_Request(&object->unknown100, 0, source, context, flags, count, value);
    if (result == 6)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_141ca1650

// @f4 0x141ca1690
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::Request   bsresourceentrydb.h:877
namespace f4m_141ca16a0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_2(void* table, void* key, void*** ref);
void BSResource_RHandleType_op_assign(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_2();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = BSResource_REntryCache_Acquire(container->sub_80, key, &BSResource_REntryCache_NoOpFunctor_2);
    } else {
        item = BSResource_REntryCache_AcquireIfExist(container->sub_80, key);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, key)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_2(container->sub_80, key, &handleRef);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        BSResource_RHandleType_op_assign(slot, 0);
    return BSResource_EntryDBBase_RequestEntry(container, arg, item, slot, number, extra);
}
}   // namespace f4m_141ca16a0

// @f4 0x141ca1790
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::Request   bsresourceentrydb.h:1001
namespace f4m_141ca17a0 {
struct ResourceManager;
struct ResourceRequest;
struct ResourceHandle;
struct ResourceContext;

uint32_t BSResource_EntryDBBase_Request(ResourceManager* manager, ResourceContext* context,
                      const ResourceRequest* request, ResourceHandle* handle,
                      bool createIfMissing, uint32_t flags, void* callbackContext);

uint32_t BSResource_EntryDBBase_Request_2(ResourceManager* manager, const ResourceRequest* request,
                      ResourceHandle* handle, bool createIfMissing,
                      uint32_t flags, void* callbackContext)
{
    return BSResource_EntryDBBase_Request(manager, 0, request, handle, createIfMissing, flags, callbackContext);
}
}   // namespace f4m_141ca17a0

// @f4 0x141ca17c0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:460
namespace f4m_141ca17d0 {
extern "C" void BSFixedString_ctor_3(void* dst, const void* src);

namespace sr_141ca17d0 {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint8_t f00; uint64_t f08; };
struct Slot {
    uint8_t f00;
    uint64_t f08;
    __forceinline Slot(const NameArg& n) : f00(n.f00) { BSFixedString_ctor_3(&f08, &n.f08); }
};

} // namespace sr_141ca17d0

extern "C" sr_141ca17d0::Req* BSTLocklessQueue_PtrMultiProdCons_Next(void* pool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add(void* q, sr_141ca17d0::Req* req);

namespace sr_141ca17d0 {

struct Streamer {
    uint64_t fHead[16384];
    Req reqs[8192];
    uint64_t fSched[16448];
    uint64_t fAlloc[16448];
    Slot slots[8192];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return BSTLocklessQueue_PtrMultiProdCons_Next(fAlloc); }
    void Schedule(Req* r) { BSTLocklessQueue_PtrMultiProdCons_Add(fSched, r); }
};

} // namespace sr_141ca17d0

extern "C" bool BSResource_Streamer_Request(sr_141ca17d0::Streamer* self, sr_141ca17d0::Entry* entry, uint32_t priority, const sr_141ca17d0::NameArg* name) {
    using namespace sr_141ca17d0;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*name);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = entry->f10 ? entry->f10->vtbl->GetHash(entry->f10) : 0;
    req->f38 = entry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(priority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace f4m_141ca17d0

// @f4 0x141ca18c0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::RequestEntry   bsresourceentrydb.h:696
namespace f4m_141ca18d0 {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_op_assign(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, key, &status, value);
    BSResource_RHandleType_op_assign(other, key);
    if (status == 1) {
        return BSResource_EntryDBBase_QueueToStreamer(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_141ca18d0

// @f4 0x141ca1950
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:478
namespace f4m_141ca1960 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 8192, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue;
extern StreamRequest* BSTIntrusiveRBTree_Search(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

void BSResource_Streamer_Reschedule(Streamer* queue, unsigned fromPriority, unsigned toPriority) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(toPriority + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search(queue->root, &queue->searchRequest);
        while (item && item->priority() <= fromPriority) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove(item);
            if (item->active()) {
                item->setPriority(toPriority);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > toPriority && priority <= fromPriority) {
                    entry->setPriority(toPriority);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList(queue, &discard.head);
}

}
}   // namespace f4m_141ca1960

// @f4 0x141ca1d40
// BSTObjectArena<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_141ca1d50 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141ca1d50

// @f4 0x141ca1dd0
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:311
namespace f4m_141ca1de0 {
struct TreeNode_141ca1de0 {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode_141ca1de0* next;
};

struct NodePtr_141ca1de0 {
    TreeNode_141ca1de0* p;
    NodePtr_141ca1de0(TreeNode_141ca1de0* x) : p(x) {}
    NodePtr_141ca1de0(const NodePtr_141ca1de0& o) : p(o.p) {}
};

extern TreeNode_141ca1de0 BSResource_StreamerTraits_MaxKeyValue;
extern "C" void BSTIntrusiveRBTree_Insert(void* tree, TreeNode_141ca1de0* node, TreeNode_141ca1de0** outInserted);

struct Owner_141ca1de0 {
    uint8_t headerBlock[0x100488];
    void* treeRoot;
    TreeNode_141ca1de0* minNode;
};

static inline bool KeyLess_141ca1de0(const TreeNode_141ca1de0* a, const TreeNode_141ca1de0* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x100488)
void SpliceListToTree_141ca1de0(Owner_141ca1de0* owner, TreeNode_141ca1de0** listHead) {
    TreeNode_141ca1de0* node = *listHead;
    while (node != 0) {
        TreeNode_141ca1de0* next = node->next;
        NodePtr_141ca1de0 curMin = owner->minNode ? NodePtr_141ca1de0(owner->minNode) : NodePtr_141ca1de0(&BSResource_StreamerTraits_MaxKeyValue);
        if (KeyLess_141ca1de0(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode_141ca1de0* inserted;
        BSTIntrusiveRBTree_Insert(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace f4m_141ca1de0

// @f4 0x141ca1e90
// BSTIntrusiveRBTree<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::C   bstintrusiverbtree.h:349
namespace f4m_141ca1ea0 {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace f4m_141ca1ea0

// @f4 0x141ca1fc0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Search   bsresourceentrycache.h:814
namespace f4m_141ca1fd0 {
struct HashKey_141ca1fd0
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_141ca1fd0** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_141ca1fd0* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_141ca1fd0** BSResource_REntryCache_Search(HashTable* table, const HashKey_141ca1fd0* key, HashKey_141ca1fd0* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_141ca1fd0** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_141ca1fd0** slot = &table->entries[index];
        HashKey_141ca1fd0* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_141ca1fd0

// @f4 0x141ca20c0
// BSResource::REntryCache<BSResource::EntryCacheTraits<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs,BSResource::DAP,64> >::TryAcqu   bsresourceentrycache.h:156
namespace f4m_141ca20d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// An interlocked operand staged through memory.
struct AtomicValue {
	volatile uint32_t value;

	AtomicValue(uint32_t v) : value(v) {}
};

struct LockWord {
	uint32_t value;

	uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
	{
		AtomicValue exchange(newValue);
		AtomicValue comparand(expected);
		return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
	}

	bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(uint32_t& spinCount);
};

// Tries to turn a single holder into the exclusive writer; on failure drops the hold and backs off,
// yielding for the first 10000 attempts and sleeping a millisecond after that.
bool LockWord::BSResource_REntryCache_TryAcquireWriteOrResetCtrl(uint32_t& spinCount)
{
	bool acquired = CompareExchange(0x80000000, 1) == 1;
	if (!acquired) {
		_InterlockedDecrement(reinterpret_cast<long*>(&value));
		if (spinCount < 10000) {
			++spinCount;
			Sleep(0);
		} else {
			Sleep(1);
		}
	} else {
		_mm_mfence();
	}
	return acquired;
}
}   // namespace f4m_141ca20d0

// @f4 0x141ca2190
// BSResource::EntryDB<BSMaterialDB::DBTraits>::UserFlush   bsresourceentrydb.h:1377
namespace f4m_141ca21a0 {
// Returns a null pointer.
void *BSResource_EntryDB_UserFlush()
{
    return 0;
}
}   // namespace f4m_141ca21a0

// @f4 0x142af4390
// BSMaterialDB::`dynamic initializer for 'MaterialIDBGEM''   bsmaterialdb.cpp:111
namespace f4m_142af43a0 {
extern unsigned char BSMaterialDB_MaterialIDBGEM[];
void BSResource_ID_ctor(void*, const char*);

void BSMaterialDB_init_MaterialIDBGEM()
{
    BSResource_ID_ctor(BSMaterialDB_MaterialIDBGEM, ".bgem");
}
}   // namespace f4m_142af43a0

// @f4 0x142af43b0
// BSMaterialDB::`dynamic initializer for 'MaterialIDBGSM''   bsmaterialdb.cpp:110
namespace f4m_142af43c0 {
extern unsigned char BSMaterialDB_MaterialIDBGSM[];
void BSResource_ID_ctor(void*, const char*);

void BSMaterialDB_init_MaterialIDBGSM()
{
    BSResource_ID_ctor(BSMaterialDB_MaterialIDBGSM, ".bgsm");
}
}   // namespace f4m_142af43c0
