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
