#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x14010b230
// IOManager::PauseIfNotInIOManagerThread   iomanager.h:300
namespace f4m_14010b240 {
uint64_t IOManager_Pause(uint64_t);

uint8_t IOManager_PauseIfNotInIOManagerThread(uint64_t arg1)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1420);
    if (!(callResult1 == value2)) {
        IOManager_Pause(arg1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_14010b240

// @f4 0x14010b260
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:653
namespace f4m_14010b270 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14010b270 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14010b270 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14010b270* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_14010b270** ppSlot;
    Entry_14010b270* pEntry;
};

struct LightLock_14010b270 {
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

struct AutoLightLock_14010b270 {
    LightLock_14010b270* pLock;
    explicit AutoLightLock_14010b270(LightLock_14010b270& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14010b270() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_14010b270 {
    const char* pData;
    BSFixedString_14010b270& operator=(const BSFixedString_14010b270& rhs);
};

struct CArgs_14010b270 {
    uint8_t bFlag;
    BSFixedString_14010b270 str;
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_14010b270** appDeadHead);
BSResource::StreamRequest_14010b270* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_14010b270* entry);
void* __fastcall BSFixedString_op_assign(void* dst, const void* src);
BSResource::StreamRequest_14010b270* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_14010b270* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_14010b270* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_14010b270*& arpDeadHead);
}

inline BSResource::BSFixedString_14010b270& BSResource::BSFixedString_14010b270::operator=(const BSResource::BSFixedString_14010b270& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_14010b270 {
    uint8_t pad00[0x20000];
    StreamRequest_14010b270 aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs_14010b270 aArgs[8192];
    LightLock_14010b270 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14010b270* pBestNode;
    StreamRequest_14010b270* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14010b270* PopMatchingEntry(const Entry_14010b270* apEntry, CArgs_14010b270& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14010b270
Entry_14010b270* Streamer_14010b270::PopMatchingEntry(const Entry_14010b270* apEntry, CArgs_14010b270& arArgs) {
    Entry_14010b270* pResult = 0;
    StreamRequest_14010b270* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_14010b270 guard(kLock);
        StreamRequest_14010b270* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgs = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_14010b270** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_14010b270* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14010b270

// @f4 0x14010b3b0
// AddCellGrassTask::PostProcess   tes.h:171
namespace f4m_14010b3c0 {
// Does nothing (an empty override or callback).
void AddCellGrassTask_PostProcess()
{
}
}   // namespace f4m_14010b3c0

// @f4 0x14010b3c0
// BSResource::EntryQueue<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTraits<BGSBtoDB::DBTraits,BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_14010b3d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_14010b3d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_14010b3d0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_14010b3d0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_14010b3d0* head;         // +0x08
    LinkNode_14010b3d0** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push(LinkQueue_14010b3d0* queue, LinkNode_14010b3d0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_14010b3d0

// @f4 0x14010b460
// BSResource::EntryQueue<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<BGSBttDB::DBTraits,BSResource::EntryDB<BGSBttDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_14010b470 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_14010b470 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_14010b470* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_14010b470 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_14010b470* head;         // +0x08
    LinkNode_14010b470** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_2(LinkQueue_14010b470* queue, LinkNode_14010b470* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_14010b470

// @f4 0x14010b500
// BSResource::EntryQueue<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSBtrDB::DBTraits,BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_14010b510 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_14010b510 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_14010b510* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_14010b510 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_14010b510* head;         // +0x08
    LinkNode_14010b510** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_3(LinkQueue_14010b510* queue, LinkNode_14010b510* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_14010b510

// @f4 0x14010b670
// SettingT<INIPrefSettingCollection>::QCollection   setting.h:1131
namespace f4m_14010b680 {
extern void* SettingT_pCollection;
void SettingT_InitCollection();

void* SettingT_QCollection()
{
    SettingT_InitCollection();
    return SettingT_pCollection;
}
}   // namespace f4m_14010b680

// @f4 0x14010b730
// BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton>::QInstance   bstsingleton.h:412
namespace f4m_14010b740 {
// src: PC_PDB_2019 0x14010b740

extern uint32_t DAT_1458d0a24;
extern uint32_t DAT_1458d0a88;
void QInstance_10_destroy_instance();

namespace CellAttachDetachEventSource {
struct CellAttachDetachEventSourceSingleton {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

using CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton;

extern CellAttachDetachEventSourceSingleton DAT_1458d0a30_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>
{
public:
    static CellAttachDetachEventSourceSingleton& QInstance();
};

CellAttachDetachEventSourceSingleton& BSTSingletonImplicit<CellAttachDetachEventSourceSingleton>::QInstance()
{
    uint32_t state = DAT_1458d0a24;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&DAT_1458d0a24, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = DAT_1458d0a24;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((DAT_1458d0a88 & 1) == 0)
    {
        uint32_t flags = DAT_1458d0a88 | 1;
        DAT_1458d0a30_src.m_src[0] = 0;
        void* alloc1 = &DAT_1458d0a30_src.m_allocator1;
        DAT_1458d0a88 = flags;
        DAT_1458d0a30_src.m_src[1] = 0;
        uint64_t source = DAT_1458d0a30_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&DAT_1458d0a30_src.m_allocator1);
        BSTArrayBase_ctor(&DAT_1458d0a30_src.m_array1);
        BSTArrayHeapAllocator_ctor(&DAT_1458d0a30_src.m_allocator2);
        BSTArrayBase_ctor(&DAT_1458d0a30_src.m_array2);
        BSTArrayHeapAllocator_ctor(&DAT_1458d0a30_src.m_allocator3);
        BSTArrayBase_ctor(&DAT_1458d0a30_src.m_array3);
        DAT_1458d0a30_src.m_bRegistered = 0;
        atexit(QInstance_10_destroy_instance);
    }

    CellAttachDetachEventSourceSingleton& result = DAT_1458d0a30_src;
    if (state == 0)
    {
        _mm_mfence();
        DAT_1458d0a24 = 2;
    }
    return result;
}
}   // namespace f4m_14010b740

// @f4 0x14010bd60
// BSSystemUtility::QUserDisengaged   bssystemutility.h:89
namespace f4m_14010bd70 {
struct Object;

struct Object
{
	char pad00[0xe4];
	unsigned char ue4;
};

unsigned char BSSystemUtility_GetUserSignedIn();

unsigned char BSSystemUtility_QUserDisengaged(Object* apThis)
{
	if (apThis->ue4)
	{
	unsigned char r0 = BSSystemUtility_GetUserSignedIn();
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14010bd70

// @f4 0x14010bde0
// BSTEventSource<CellAttachDetachEvent>::RegisterSink   bstevent.h:131
namespace f4m_14010bdf0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14010bdf0

// @f4 0x14010bf90
// BSTEventSource<LoadingStatusChanged::Event>::RegisterSink   bstevent.h:131
namespace f4m_14010bfa0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_2(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_14010bfa0
