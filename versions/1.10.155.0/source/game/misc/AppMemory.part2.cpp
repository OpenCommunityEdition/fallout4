#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d0b150
// MemoryManager::RegisterMemoryManager   appmemory.cpp:54
namespace f4m_140d0b160 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Part_140d0b160;
struct Holder_140d0b160;

extern Holder_140d0b160* NiStaticDataManager_ms_pkInitOptions;

Part_140d0b160* BSNiAllocator_ctor(void* memory);
Holder_140d0b160* NiInitOptions_ctor(void* memory, Part_140d0b160* part);
void NiMemManager_SDMInit();

static inline Part_140d0b160* CreatePart_140d0b160()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 8, 0, false);
    return memory ? BSNiAllocator_ctor(memory) : 0;
}

void MemoryManager_RegisterMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x10, 0, false);
    NiStaticDataManager_ms_pkInitOptions = memory ? NiInitOptions_ctor(memory, CreatePart_140d0b160()) : 0;
    NiMemManager_SDMInit();
}
}   // namespace f4m_140d0b160

// @f4 0x140d0b240
// MemoryManager::ProcessMemoryProblemImpl   appmemory.cpp:142
namespace f4m_140d0b250 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class IMemoryHeap;

class MemoryManagerFields {
public:
    bool bInitialized;
    unsigned short iNumHeaps, iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    struct ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    class BSSmallBlockAllocator* pSmallBlockAllocator;
    struct CompactingStoreData* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps, bAllowPoolUse;
    unsigned iSysAllocBytes, iMallocBytes, iAlignmentForPools;
    unsigned iMainThreadMemoryProblemPassSignal;
};

struct VisibleActorArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Main {
public:
    virtual ~Main();
    VisibleActorArray sortedVisibleHighActorsA;
    unsigned uiLocalMapRenderDelay;
    bool bQuitGame, bResetGame, bFullReset, bGameActive, bOnIdle, bReloadContent, bFreezeTime, bFreezeNextFrame;
    void* hWnd;
    void* hInstance;
    unsigned iThreadID;
};
extern Main* appMain;
class TES {
public:
    void CleanUpUnusedTextures(bool);
    bool ClearOldestBufferedCell();
    void PurgeBufferedCells();
};
extern TES* tes_f;
class BSFaceGenManager { public: void UnloadAllCachedFaceGenData(); };
extern BSFaceGenManager* DAT_1458d0880;
namespace BSFaceGenDB { void FlushReleases(bool); }
namespace BGSCombinedCellGeometryDB { void PurgeCache(bool); }
namespace DeferredDeleter { void EnableDeferredDeleter(bool); void DeleteAll(); }
class NiObjectGarbage { public: static void ClearAll(bool); };
namespace BShkbHkxDB { void PurgeCache(bool); }
namespace BSTextureDB { void CacheClear(bool); }
class BSScaleformFileOpener { public: static void FlushReleases(bool); };
class bhkWorld { public: static void GarbageCollectHavokMemory(); };
extern void MemoryManager_CleanPools(MemoryManager*);
extern void MemoryManager_CleanCompactingStore(MemoryManager*, bool);
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) unsigned DAT_146a8c8c0;


template<size_t StreamerBytes>
struct EntryDatabaseBase {
    void* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
    __declspec(align(128)) unsigned char ECache[128];
    unsigned char EStreamer[StreamerBytes];
    struct QueueStorage { void* firstBucketHead; } ReleaseQueue;
};
template<size_t StreamerBytes>
struct EntryDatabase {
    unsigned char entryInterface[208];
    EntryDatabaseBase<StreamerBytes> entries;
};
extern EntryDatabase<0x88500>* DAT_1458cd0a0;
extern void BSResource_EntryBucketQueue_Process(EntryDatabaseBase<0x88500>::QueueStorage*, EntryDatabaseBase<0x88500>**);
extern EntryDatabase<0x22500>* DAT_145a1cc18;
extern void BSResource_EntryBucketQueue_Process_2(EntryDatabaseBase<0x22500>::QueueStorage*, EntryDatabaseBase<0x22500>**);
extern EntryDatabase<0x14500>* DAT_145a077c8;
extern void BSResource_EntryBucketQueue_Process_3(EntryDatabaseBase<0x14500>::QueueStorage*, EntryDatabaseBase<0x14500>**);
extern EntryDatabase<0x13500>* DAT_145a40070;
extern void BSResource_EntryBucketQueue_Process_4(EntryDatabaseBase<0x13500>::QueueStorage*, EntryDatabaseBase<0x13500>**);
extern EntryDatabase<0x2500>* DAT_145a545b8;
extern void BSResource_EntryBucketQueue_Process_5(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);
extern EntryDatabase<0x2500>* DAT_1458d0790;
extern void BSResource_EntryBucketQueue_Process_6(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);

// src: PC_PDB_2019 0x140d0b250
unsigned MemoryManager_ProcessMemoryProblemImpl(MemoryManagerFields* manager, IMemoryHeap*, int aiMemoryPass, bool* apbAllowSystemAllocs)
{
    bool mainThread;
    if (appMain) {
        mainThread = GetCurrentThreadId() == appMain->iThreadID;
    } else {
        mainThread = true;
        aiMemoryPass = 6;
    }

    switch (aiMemoryPass) {
    case 0:
        DAT_146a8c8c0 = 0;
        if (mainThread)
            tes_f->CleanUpUnusedTextures(false);
        break;
    case 2:
        DAT_1458d0880->UnloadAllCachedFaceGenData();
        BSFaceGenDB::FlushReleases(true);
        break;
    case 5: {
        BGSCombinedCellGeometryDB::PurgeCache(true);
        if (!mainThread)
            break;
        bool wasDisabled = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
        DeferredDeleter::EnableDeferredDeleter(false);
        if (tes_f->ClearOldestBufferedCell())
            aiMemoryPass = 4;
        else
            tes_f->PurgeBufferedCells();
        tes_f->CleanUpUnusedTextures(false);
        DeferredDeleter::EnableDeferredDeleter(true);
        if (!wasDisabled)
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        else
            BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    }
    case 4:
        if (hkMemoryRouter::getInstancePtr())
            DeferredDeleter::DeleteAll();
    case 3:
        if (hkMemoryRouter::getInstancePtr()) {
            NiObjectGarbage::ClearAll(true);
            {
                auto* database = &DAT_1458cd0a0->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 512; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process(queue, &database);
            }
            BShkbHkxDB::PurgeCache(true);
            {
                auto* database = &DAT_145a1cc18->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_2(queue, &database);
            }
            {
                auto* database = &DAT_145a077c8->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_3(queue, &database);
            }
            {
                auto* database = &DAT_145a40070->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_4(queue, &database);
            }
        }
        BSFaceGenDB::FlushReleases(true);
        BSTextureDB::CacheClear(false);
        BSScaleformFileOpener::FlushReleases(true);
        {
            auto* database = &DAT_145a545b8->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 128; remaining; --remaining)
                BSResource_EntryBucketQueue_Process_5(queue, &database);
        }
        {
            auto* database = &DAT_1458d0790->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 2; remaining; --remaining)
                BSResource_EntryBucketQueue_Process_6(queue, &database);
        }
        bhkWorld::GarbageCollectHavokMemory();
        MemoryManager_CleanPools(&MemoryManager::Instance());
        MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
        break;
    case 6:
        if (!*apbAllowSystemAllocs) {
            *apbAllowSystemAllocs = true;
            break;
        }
    case 7:
        MemoryManager_CleanPools(&MemoryManager::Instance());
        MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
        if (!mainThread) {
            manager->iMainThreadMemoryProblemPassSignal = 5;
            if (DAT_146a8c8c0 < 5000) {
                Sleep(1);
                ++DAT_146a8c8c0;
                --aiMemoryPass;
            }
        }
        break;
    }
    return aiMemoryPass + 1;
}
}   // namespace f4m_140d0b250

// @f4 0x140d0bc90
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,128>::Process<<lambda_5244bc7244b7ea1b1a   bsresourceentryqueue.h:275
namespace f4m_140d0bca0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_4(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry(owner->context, node, index);
    }
}
}   // namespace f4m_140d0bca0

// @f4 0x140d0bd80
// BSResource::EntryBucketQueue<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,2>::Process<<lambda_7921a9f8e09   bsresourceentryqueue.h:275
namespace f4m_140d0bd90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node140d0bd90 {
    uint8_t unk00[0x18];
    Node140d0bd90* next;
};

// One of the two message lists, with its own spin lock.
struct Bucket140d0bd90 {
    volatile long lock;
    uint32_t unk04;
    Node140d0bd90* head;
    Node140d0bd90** tail;
};

struct Queue140d0bd90 {
    Bucket140d0bd90 buckets[2];
    volatile long current;
};

struct Handler140d0bd90;

void BSResource_EntryDBBase_ReleaseEntry_2(Handler140d0bd90* handler, Node140d0bd90* node, uint32_t bucketIndex);

// Swaps the active list and hands every queued node of the old one to the handler.
void BSResource_EntryBucketQueue_Process_6(Queue140d0bd90* queue, Handler140d0bd90** handler)
{
    uint32_t index;
    do {
        index = queue->current;
    } while (_InterlockedCompareExchange(&queue->current, (index - 1) & 1, index) != (long)index);

    Bucket140d0bd90* bucket = &queue->buckets[index];
    Node140d0bd90* node = nullptr;
    for (;;) {
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0);
        }
        _mm_mfence();
        bool found;
        Node140d0bd90* head = bucket->head;
        if (head) {
            node = head;
            bucket->head = head->next;
            head->next = nullptr;
            found = true;
            if (!bucket->head)
                bucket->tail = &bucket->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_2(*handler, node, index);
    }
}
}   // namespace f4m_140d0bd90

// @f4 0x140d0be70
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,128>::Process<<lambda_9cdad77110ca   bsresourceentryqueue.h:275
namespace f4m_140d0be80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_3(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_3(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_3(owner->context, node, index);
    }
}
}   // namespace f4m_140d0be80

// @f4 0x140d0bf60
// BSResource::EntryBucketQueue<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CA   bsresourceentryqueue.h:275
namespace f4m_140d0bf70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_4(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_5(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_4(owner->context, node, index);
    }
}
}   // namespace f4m_140d0bf70

// @f4 0x140d0c050
// BSResource::EntryBucketQueue<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs>,128>::Process<<lambda_d9da564e92d4be   bsresourceentryqueue.h:275
namespace f4m_140d0c060 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_5(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_2(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_5(owner->context, node, index);
    }
}
}   // namespace f4m_140d0c060

// @f4 0x142a9dd30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_142a9dd40 {
void destroy_MaxKeyValue_10();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_10()
{
    atexit_f(destroy_MaxKeyValue_10);
}
}   // namespace f4m_142a9dd40

// @f4 0x142a9dd40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_142a9dd50 {
void destroy_MaxKeyValue_11();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_11()
{
    atexit_f(destroy_MaxKeyValue_11);
}
}   // namespace f4m_142a9dd50

// @f4 0x142a9dd50
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9dd60 {
void destroy_MaxKeyValue_12();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_12()
{
    atexit_f(destroy_MaxKeyValue_12);
}
}   // namespace f4m_142a9dd60

// @f4 0x142bd8b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,BSR
namespace f4m_142bd8b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bd8b80

// @f4 0x142bd8b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd8b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bd8b90

// @f4 0x142bd8b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType,BSResource::EntryDBTraits<BGSCombinedCell
namespace f4m_142bd8ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bd8ba0

// @f4 0x142bd8ba0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142bd8bb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bd8bb0

// @f4 0x142bd8bb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142bd8bc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bd8bc0

// @f4 0x142bd8bc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8bd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bd8bd0
