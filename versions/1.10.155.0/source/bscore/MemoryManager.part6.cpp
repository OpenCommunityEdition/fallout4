#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <malloc.h>
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <cctype>
#include <ctype.h>
#include <cstdint>

// @f4 0x141b0de10
// MemoryManagement::RegisterSink   memorymanager.cpp:99
namespace f4m_141b0de20 {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance(Object* object);
void BSTEventSource_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MemoryManagement_RegisterSink(Object* object)
{
    BSTEventSource_RegisterSink(BSTSingletonImplicit_QInstance(object), object);
}
}   // namespace f4m_141b0de20

// @f4 0x141b0de40
// MemoryManagement::UnregisterSink   memorymanager.cpp:103
namespace f4m_141b0de50 {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance(Object* object);
void BSTEventSource_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MemoryManagement_UnregisterSink(Object* object)
{
    BSTEventSource_UnregisterSink(BSTSingletonImplicit_QInstance(object), object);
}
}   // namespace f4m_141b0de50

// @f4 0x141b0de70
// MemoryManager::~MemoryManager   memorymanager.cpp:524
namespace f4m_141b0de80 {
// MemoryManager destructor: destroys the global store, its two owned stores and every heap, frees the heap tables
// and clears the heap map.

// Destroys the global store; the 2019 PC symbols give only a folded, unverified name for this address.
void BSThreadEvent_KillSDM();

// A heap or store owned by the memory manager.  src: reasoned name
class UnkMemoryHeap
{
public:
    virtual ~UnkMemoryHeap();
};

// src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    ~MemoryManager();

    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    bool initialized;               // src: reasoned name
    uint16_t heapCount;             // src: reasoned name
    uint16_t blockHeapCount;        // src: reasoned name
    UnkMemoryHeap** heaps;          // src: reasoned name
    void* unk10;
    void* heapMap[127];             // src: reasoned name
    uint64_t unk410;
    UnkMemoryHeap** blockHeaps;     // src: reasoned name
    uint64_t unk420;
    uint64_t unk428;
    UnkMemoryHeap* unk430;
    UnkMemoryHeap* unk438;
};

// src: PC_PDB_2019 0x140003ec0
void FreeUnalignedMemory(MemoryManager* manager, void* block);

// src: PC_PDB_2019 0x141b0de80
MemoryManager::~MemoryManager()
{
    BSThreadEvent_KillSDM();
    if (unk438) {
        unk438->~UnkMemoryHeap();
        unk438 = 0;
    }
    if (unk430) {
        unk430->~UnkMemoryHeap();
        unk430 = 0;
    }
    if (heaps) {
        while (heapCount > 0) {
            UnkMemoryHeap* heap = heaps[heapCount - 1];
            heaps[heapCount - 1] = 0;
            --heapCount;
            delete heap;
        }
        UnkMemoryHeap** heapTable = heaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), heapTable);
    }
    memset(heapMap, 0, sizeof(heapMap));
    initialized = false;
    if (unk10) {
        FreeUnalignedMemory(&MemoryManager::Instance(), unk10);
    }
    if (blockHeaps) {
        for (uint16_t i = 0; i < blockHeapCount - 1; ++i) {
            delete blockHeaps[i];
            blockHeaps[i] = 0;
        }
        UnkMemoryHeap** blockHeapTable = blockHeaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), blockHeapTable);
    }
}
}   // namespace f4m_141b0de80

// @f4 0x141b0dfe0
// MemoryManager::AllocateCompactable   memorymanager.cpp:1217
namespace f4m_141b0dff0 {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;

bool CompactingStore_Store_AllocateAlign(void* stream, uint64_t unk1, uint64_t unk2, void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
void CompactingStore_Store_FlushBatchDeallocates(void* stream);
void CompactingStore_Store_RequestCompactForSize(void* stream, uint64_t end);
void BSSmallBlockAllocator_RequestDecommit(void* owner);

struct UnkStreamHost
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    void* unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    void* unk430;
    void* unk438;

    int32_t MemoryManager_ProcessMemoryProblem(void* source, int32_t previous, bool* handled, uint64_t offset);
    bool MemoryManager_AllocateCompactable(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
};

bool UnkStreamHost::MemoryManager_AllocateCompactable(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force)
{
    bool ok = false;
    if (unk438)
    {
        int32_t result = 0;
        bool handled = false;
        bool reopened = false;
        while (!(ok = CompactingStore_Store_AllocateAlign(unk438, 0, 0, target, (uint32_t)offset, (uint32_t)size, context, retry, force)) && retry)
        {
            if (reopened)
            {
                ThreadLocalSettings_bAllowCleanCompactingStoreST = false;
                CompactingStore_Store_FlushBatchDeallocates(unk438);
                result = MemoryManager_ProcessMemoryProblem(unk028, result, &handled, offset);
                ThreadLocalSettings_bAllowCleanCompactingStoreST = true;
            }
            else
            {
                if (unk430)
                    BSSmallBlockAllocator_RequestDecommit(unk430);
                CompactingStore_Store_FlushBatchDeallocates(unk438);
                CompactingStore_Store_RequestCompactForSize(unk438, offset + size);
                reopened = force;
                force = true;
            }
        }
    }
    return ok;
}
}   // namespace f4m_141b0dff0

// @f4 0x141b0e1d0
// MemoryManager::BeginBatchDeallocateCompactable   memorymanager.cpp:1279
namespace f4m_141b0e1e0 {
// src: reasoned layout: a handler at +0x438
struct Owner_141b0e1e0 {
    char unk000[0x438];
    void* handler;  // 438
};

void CompactingStore_Store_BeginBatchDeallocate(void* handler, void* a, void* b, void* value);

// src: reasoned; CompactingStore_Store_BeginBatchDeallocate on the handler (two null arguments, then the value) when there is one. Name unknown.
void MemoryManager_BeginBatchDeallocateCompactable(const Owner_141b0e1e0* owner, void* value)
{
    void* handler = owner->handler;
    if (handler) {
        CompactingStore_Store_BeginBatchDeallocate(handler, 0, 0, value);
    }
}
}   // namespace f4m_141b0e1e0

// @f4 0x141b0e200
// MemoryManager::AllocateCompactablePinned   memorymanager.cpp:1302
namespace f4m_141b0e210 {
struct IMemoryHeap;
struct IMemoryTracker;
namespace CompactingStore
{
    struct Store;
}

extern void* CompactingStore_Store_AllocateAlignPinned(CompactingStore::Store* store, IMemoryTracker* tracker, bool allowSystemAlloc,
                           unsigned __int64 size, unsigned __int64 alignment);
extern unsigned int MemoryManager_ProcessMemoryProblem(class MemoryManager* manager, IMemoryHeap* heap, int flags, bool* allowSystemAlloc,
                                  unsigned __int64 size);

class MemoryManager
{
public:
    void* AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    uint8_t unk00[0x28];
    IMemoryHeap* unk28;
    uint8_t unk30[0x408];
    CompactingStore::Store* pCompactingStore;
};

// src: PC_PDB_2019 0x141b0e210
void* MemoryManager::AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
    void* result = nullptr;
    unsigned int hint = 0;
    if (pCompactingStore) {
        bool ballowSystemAlloc = false;
        result = CompactingStore_Store_AllocateAlignPinned(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        while (!result) {
            hint = MemoryManager_ProcessMemoryProblem(this, unk28, hint, &ballowSystemAlloc, auiSize);
            result = CompactingStore_Store_AllocateAlignPinned(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        }
    }
    return result;
}
}   // namespace f4m_141b0e210

// @f4 0x141b0e2e0
// MemoryManager::SetExternalHavokAllocator   memorymanager.cpp:607
namespace f4m_141b0e2f0 {
struct Obj {
    char m_pad_0x0[0x440];
    void* m_value;
};

void MemoryManager_SetExternalHavokAllocator(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141b0e2f0

// @f4 0x141b0e2f0
// MemoryManager::GetExternalHavokAllocatorStats   memorymanager.cpp:613
namespace f4m_141b0e300 {
class Provider_141b0e300 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

// src: reasoned layout: a provider at +0x440
struct Owner_141b0e300 {
    char unk000[0x440];
    Provider_141b0e300* provider;  // 440
};

// src: reasoned; asks the provider (slot 2) for *result, or stores null without one. Name unknown.
void MemoryManager_GetExternalHavokAllocatorStats(const Owner_141b0e300* owner, void** result)
{
    Provider_141b0e300* provider = owner->provider;
    if (provider) {
        provider->Slot02(result);
        return;
    }
    *result = 0;
}
}   // namespace f4m_141b0e300

// @f4 0x141b0e320
// MemoryManager::QExternalHavokAllocator   memorymanager.cpp:625
namespace f4m_141b0e330 {
struct Obj {
    char m_pad_0x0[0x440];
    void* m_value;
};

void* MemoryManager_QExternalHavokAllocator(Obj* self) { return self->m_value; }
}   // namespace f4m_141b0e330

// @f4 0x141b0e330
// MemoryManager::CleanPools   memorymanager.cpp:682
namespace f4m_141b0e340 {
struct Part;
void BSSmallBlockAllocator_RequestDecommit(Part* part);

// An object with an optional part at +0x430.  src: reasoned name
struct Owner {
    char unknown000[0x430];
    Part* part;

    void MemoryManager_CleanPools();
};

// Hands the part on when there is one.
void Owner::MemoryManager_CleanPools()
{
    if (part)
        BSSmallBlockAllocator_RequestDecommit(part);
}
}   // namespace f4m_141b0e340

// @f4 0x141b0e350
// MemoryManager::CleanCompactingStore   memorymanager.cpp:712
namespace f4m_141b0e360 {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;  // per-thread flag

struct HeapImpl
{
	void CompactingStore_Store_FlushBatchDeallocates();
	void CompactingStore_Store_RequestDecommit(bool a_flag);
};

// src: reasoned - forwards to the implementation at +0x438; the second step only on threads with the flag set.
struct HeapWrapper
{
	void MemoryManager_CleanCompactingStore(bool a_flag);

	uint8_t   unk000[0x438];
	HeapImpl* impl;  // 438
};

void HeapWrapper::MemoryManager_CleanCompactingStore(bool a_flag)
{
	if (impl) {
		impl->CompactingStore_Store_FlushBatchDeallocates();
		if (ThreadLocalSettings_bAllowCleanCompactingStoreST)
			impl->CompactingStore_Store_RequestDecommit(a_flag);
	}
}
}   // namespace f4m_141b0e360

// @f4 0x141b0e3c0
// MemoryManager::CompactCompactingStore   memorymanager.cpp:726
namespace f4m_141b0e3d0 {
void CompactingStore_Store_FlushBatchDeallocates(void* session);
void CompactingStore_Store_RequestFullCompact(void* session);

struct Owner_141b0e3d0 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; CompactingStore_Store_FlushBatchDeallocates then CompactingStore_Store_RequestFullCompact on the session when there is one. Name unknown.
void MemoryManager_CompactCompactingStore(const Owner_141b0e3d0* owner)
{
    if (owner->session) {
        CompactingStore_Store_FlushBatchDeallocates(owner->session);
        CompactingStore_Store_RequestFullCompact(owner->session);
    }
}
}   // namespace f4m_141b0e3d0

// @f4 0x141b0e400
// MemoryManager::StepCompactingStoreMerge   memorymanager.cpp:737
namespace f4m_141b0e410 {
void CompactingStore_Store_FlushBatchDeallocates(void* session);
void CompactingStore_Store_RequestStepMerge(void* session);

struct Owner_141b0e410 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; CompactingStore_Store_FlushBatchDeallocates then CompactingStore_Store_RequestStepMerge on the session when there is one. Name unknown.
void MemoryManager_StepCompactingStoreMerge(const Owner_141b0e410* owner)
{
    if (owner->session) {
        CompactingStore_Store_FlushBatchDeallocates(owner->session);
        CompactingStore_Store_RequestStepMerge(owner->session);
    }
}
}   // namespace f4m_141b0e410

// @f4 0x141b0e560
// MemoryManager::GetHeapStats   memorymanager.cpp:1613
namespace f4m_141b0e570 {
class DispatchInterface141b0e570_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t MemoryManager_GetHeapStats(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e570_34*>(value3)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    if (!((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e570_34*>(value4)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141b0e570

// @f4 0x141b0e5b0
// MemoryManager::GetPhysicalHeapStats   memorymanager.cpp:1626
namespace f4m_141b0e5c0 {
class Handler {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void Handle(void* data, void* extra);
};

struct HandlerStack {
    bool MemoryManager_GetPhysicalHeapStats(uint32_t index, void* extra, void* data);

    uint16_t unk00;
    uint16_t localCount;
    uint16_t globalCount;
    uint16_t pad06;
    Handler** local;
    uint8_t unk10[0x408];
    Handler** global;
};

// Dispatches data to the handler at index.
bool HandlerStack::MemoryManager_GetPhysicalHeapStats(uint32_t index, void* extra, void* data) {
    uint32_t base = localCount;
    uint32_t slot = base + index;
    Handler* handler;
    if (slot < base) {
        handler = local[slot];
    } else {
        slot -= base;
        if (slot >= globalCount) {
            return false;
        }
        handler = global[slot];
    }
    if (handler) {
        handler->Handle(data, extra);
        return true;
    }
    return false;
}
}   // namespace f4m_141b0e5c0

// @f4 0x141b0e600
// MemoryManager::GetDefaultHeapStats   memorymanager.cpp:1633
namespace f4m_141b0e610 {
class DispatchInterface141b0e610_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint8_t MemoryManager_GetDefaultHeapStats(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e610_34*>(value3)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0x4);
    if (!((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<DispatchInterface141b0e610_34*>(value4)->Invoke(arg4);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141b0e610

// @f4 0x141b0e650
// MemoryManager::GetCompactingStoreHeapStats   memorymanager.cpp:1642
namespace f4m_141b0e660 {
void CompactingStore_Store_GetHeapStats(void* session, void* value, bool flag);

struct Owner_141b0e660 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; CompactingStore_Store_GetHeapStats on the session with the value and flag; true when there is a session. Name unknown.
bool MemoryManager_GetCompactingStoreHeapStats(const Owner_141b0e660* owner, bool flag, void* value)
{
    void* session = owner->session;
    bool ok = session != 0;
    if (ok) {
        CompactingStore_Store_GetHeapStats(session, value, flag);
    }
    return ok;
}
}   // namespace f4m_141b0e660

// @f4 0x141b0e690
// MemoryManager::GetCompactingStoreMemoryStats   memorymanager.cpp:1653
namespace f4m_141b0e6a0 {
class Session_141b0e6a0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

struct Owner_141b0e6a0 {
    char unk000[0x438];
    Session_141b0e6a0* session;  // 438
};

// src: reasoned; asks the session (slot 2) for *result, or stores null; true when there is a session. Name unknown.
bool MemoryManager_GetCompactingStoreMemoryStats(const Owner_141b0e6a0* owner, void** result)
{
    Session_141b0e6a0* session = owner->session;
    bool ok = session != 0;
    if (ok) {
        session->Slot02(result);
    } else {
        *result = 0;
    }
    return ok;
}
}   // namespace f4m_141b0e6a0

// @f4 0x141b0e6f0
// MemoryManager::QPoolExists   memorymanager.cpp:1667
namespace f4m_141b0e700 {
// An object with an optional array at +0x430.  src: reasoned name
struct Holder {
    char pad00[0x430];  // +0x000
    void* array;        // +0x430
};

// Returns the number of entries in the array.  src: reasoned name
extern "C" uint32_t BSSmallBlockAllocator_QTotalPools(void* array);

// Reports whether the index is inside the holder's array.  src: reasoned name
bool IsValidIndex(Holder* self, uint32_t index)
{
    void* array = self->array;
    if (array != NULL && index < BSSmallBlockAllocator_QTotalPools(array))
        return true;

    return false;
}
}   // namespace f4m_141b0e700

// @f4 0x141b0e790
// MemoryManager::GetPoolContextInfo   memorymanager.cpp:1761
namespace f4m_141b0e7a0 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

// src: reasoned; clears the 0x1fc-byte block and returns false. Name unknown.
bool MemoryManager_GetPoolContextInfo(void* unused0, void* unused1, void* block)
{
    memset(block, 0, 0x1fc);
    return false;
}
}   // namespace f4m_141b0e7a0

// @f4 0x141b0e7c0
// MemoryManager::Size   memorymanager.cpp:1507
namespace f4m_141b0e7d0 {
// src: PC_PDB_2019 (IMemoryHeap: the size query is its second virtual)
class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* apPtr) const;
};

// src: PC_PDB_2019 (BSSmallBlockAllocator: the size query is its second virtual)
class BSSmallBlockAllocator {
public:
    virtual ~BSSmallBlockAllocator();
    virtual size_t Size(const void* apPtr) const;

    // src: BSSmallBlockAllocator::QBlockInStore
    bool BSSmallBlockAllocator_QBlockInStore(const void* apPtr) const;
};

namespace CompactingStore {
// The compacting store: the pinned block range sits at 0x10..0x20.
class Store {
public:
    // src: CompactingStore::Store::QSizePinned
    size_t CompactingStore_Store_QSizePinned(const void* apPtr) const;

    uint8_t unk00[0x10];
    const void* pPinnedBegin;   // 10
    uint8_t unk18[8];
    const void* pPinnedEnd;     // 20
};
}  // namespace CompactingStore

// Address handed out for zero-byte allocations; it flips between two values each time it is handed out.
extern void* DAT_145b59860;

inline void* NextZeroAddress()
{
    void* address = DAT_145b59860;
    DAT_145b59860 = (void*)((uintptr_t)DAT_145b59860 ^ 0x10);
    return address;
}

// src: PC_PDB_2019 (layout, 0x480 bytes)
class MemoryManager {
public:
    size_t Size(const void* apPtr) const;

    // src: MemoryManager::GetHeapForPointer
    IMemoryHeap* MemoryManager_GetHeapForPointer(const void* apPtr) const;
    // src: MemoryManager::GetHeapForPhysicalPointer
    IMemoryHeap* MemoryManager_GetHeapForPhysicalPointer(const void* apPtr) const;

    uint8_t unk000[0x430];
    BSSmallBlockAllocator* pSmallBlockAllocator;   // 430
    CompactingStore::Store* pCompactingStore;      // 438
    uint8_t unk440[0x40];
};

// Size of the block at apPtr: asks the small block allocator, the compacting store, then the heap or physical
// heap that owns the pointer; the zero-size addresses are 0 bytes and anything else came from the CRT.
// src: PC_PDB_2019 0x141b0e7d0
size_t MemoryManager::Size(const void* apPtr) const
{
    if (pSmallBlockAllocator && pSmallBlockAllocator->BSSmallBlockAllocator_QBlockInStore(apPtr))
        return pSmallBlockAllocator->Size(apPtr);
    if (pCompactingStore && apPtr >= pCompactingStore->pPinnedBegin && apPtr <= pCompactingStore->pPinnedEnd)
        return pCompactingStore->CompactingStore_Store_QSizePinned(apPtr);
    IMemoryHeap* heap = MemoryManager_GetHeapForPointer(apPtr);
    if (heap)
        return heap->Size(apPtr);
    heap = MemoryManager_GetHeapForPhysicalPointer(apPtr);
    if (heap)
        return heap->Size(apPtr);
    if (apPtr == NextZeroAddress() || apPtr == NextZeroAddress())
        return 0;
    return _msize((void*)apPtr);
}
}   // namespace f4m_141b0e7d0

// @f4 0x141b0e8d0
// MemoryManager::OutputDebugInfo   memorymanager.cpp:1809
namespace f4m_141b0e8e0 {
// Stub that always reports zero.
int MemoryManager_OutputDebugInfo() { return 0; }
}   // namespace f4m_141b0e8e0

// @f4 0x141b0e8e0
// MemoryManager::GetMemoryInThreadStacks   memorymanager.cpp:2386
namespace f4m_141b0e8f0 {
int MemoryManager_GetMemoryInThreadStacks()
{
    return 0;
}
}   // namespace f4m_141b0e8f0

// @f4 0x141b0e8f0
// MemoryManager::SetReallocOnCrossPageBoundary   memorymanager.cpp:2530
namespace f4m_141b0e900 {
extern __declspec(thread) uint8_t ThreadLocalSettings_bReallocOnCrossPageBoundaryST;
extern __declspec(thread) uint32_t ThreadLocalSettings_uiReallocOnCrossPageBoundaryPaddingST;

void MemoryManager_SetReallocOnCrossPageBoundary(uint64_t arg1, uint64_t arg2)
{
    ThreadLocalSettings_bReallocOnCrossPageBoundaryST = static_cast<uint8_t>(arg1);
    ThreadLocalSettings_uiReallocOnCrossPageBoundaryPaddingST = static_cast<uint32_t>(arg2);
}
}   // namespace f4m_141b0e900

// @f4 0x141b0e920
// MemoryManager::EnableFailedAlloc   memorymanager.cpp:2536
namespace f4m_141b0e930 {
extern __declspec(thread) bool ThreadLocalSettings_bEnableFailedAllocST;

// src: reasoned; sets the thread-local flag and returns its previous value. Name unknown.
bool MemoryManager_EnableFailedAlloc(bool value)
{
    bool previous = ThreadLocalSettings_bEnableFailedAllocST;
    ThreadLocalSettings_bEnableFailedAllocST = value;
    return previous;
}
}   // namespace f4m_141b0e930

// @f4 0x141b0e950
// MemoryManager::GetHeapByIndex   memorymanager.cpp:1602
namespace f4m_141b0e960 {
struct Table_141b0e960 {
    unsigned short unk00;     // 00
    unsigned short local;     // 02
    unsigned short remote;    // 04
    unsigned short unk06;     // 06
    void** localItems;        // 08
    char unk010[0x408];
    void** remoteItems;       // 418
};

// src: reasoned; item i from the first list, then from the second, or null past both. Name unknown.
void* MemoryManager_GetHeapByIndex(const Table_141b0e960* table, unsigned int i)
{
    if (i < table->local) {
        return table->localItems[i];
    }
    i -= table->local;
    if (i < table->remote) {
        return table->remoteItems[i];
    }
    return 0;
}
}   // namespace f4m_141b0e960

// @f4 0x141b0e990
// MemoryManager::GetHeapForPointer   memorymanager.cpp:1572
namespace f4m_141b0e9a0 {
// src: PC_PDB_2019 0x141b0e9a0
// Finds the heap that owns a pointer by asking each registered heap in turn.

class IMemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual bool PointerInHeap(const void* apMem) const;
};

class MemoryManager
{
public:
    IMemoryHeap* GetHeapForPointer(const void* apMem) const;

    bool bInitialized;
    uint8_t unk01;
    uint16_t usNumHeaps;
    uint32_t unk04;
    IMemoryHeap** ppHeaps;
};

IMemoryHeap* MemoryManager::GetHeapForPointer(const void* apMem) const
{
    IMemoryHeap* pHeap = 0;
    for (uint16_t i = 0; i < usNumHeaps && !pHeap; ++i)
    {
        IMemoryHeap* pCandidate = ppHeaps[i];
        if (pCandidate->PointerInHeap(apMem))
            pHeap = pCandidate;
    }
    return pHeap;
}
}   // namespace f4m_141b0e9a0

// @f4 0x141b0ea20
// MemoryManager::GetHeapForPhysicalPointer   memorymanager.cpp:1590
namespace f4m_141b0ea30 {
class Item_141b0ea30
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool Matches(void* key);    // 0x50
};

struct Container_141b0ea30
{
    char pad00[4];
    uint16_t count;                     // 0x04
    char pad06[0x412];
    Item_141b0ea30** items;             // 0x418
};

Item_141b0ea30* MemoryManager_GetHeapForPhysicalPointer(Container_141b0ea30* self, void* key)
{
    Item_141b0ea30* result = 0;
    for (uint16_t i = 0; i < self->count; ++i)
    {
        if (result)
            break;
        if (self->items[i]->Matches(key))
            result = self->items[i];
    }
    return result;
}
}   // namespace f4m_141b0ea30

// @f4 0x141b0ec80
// MemoryManager::AutoScrapBuffer::AutoScrapBuffer   memorymanager.cpp:2479
namespace f4m_141b0ec90 {
extern uintptr_t DAT_145b59860;

// A scrap buffer handle: the buffer it holds.  src: modding community (CommonLibF4 MemoryManager::AutoScrapBuffer)
class AutoScrapBuffer {
public:
    AutoScrapBuffer();

    void* ptr;
};

// Takes the current scrap buffer and flips the shared selector to the other one.  src: modding community (CommonLibF4 + Address Library, AutoScrapBuffer::Ctor)
AutoScrapBuffer::AutoScrapBuffer()
{
    void* current = reinterpret_cast<void*>(DAT_145b59860);
    DAT_145b59860 ^= 0x10;
    ptr = current;
}
}   // namespace f4m_141b0ec90

// @f4 0x141b0ecb0
// MemoryManager::AutoScrapBuffer::AutoScrapBuffer   memorymanager.cpp:2488
namespace f4m_141b0ecc0 {
extern uintptr_t DAT_145b59860;
extern "C" void* MemoryManager_Instance(void);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);
extern "C" void* ScrapHeap_Allocate(void*, uint64_t, uint64_t);

struct AutoScrapBuffer
{
    void* pPtr;
};

AutoScrapBuffer* MemoryManager_AutoScrapBuffer_ctor(AutoScrapBuffer* result, uint64_t auiSize, uint64_t auiAlignment)
{
    if (auiSize == 0)
    {
        uintptr_t newValue = DAT_145b59860 ^ 0x10;
        uintptr_t oldValue = DAT_145b59860;
        DAT_145b59860 = newValue;
        result->pPtr = (void*)oldValue;
        return result;
    }

    void* memoryManager = MemoryManager_Instance();
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(memoryManager);
    result->pPtr = ScrapHeap_Allocate(scrapHeap, auiSize, auiAlignment);
    return result;
}
}   // namespace f4m_141b0ecc0

// @f4 0x141b0ed30
// MemoryManager::AutoScrapBuffer::~AutoScrapBuffer   memorymanager.cpp:2492
namespace f4m_141b0ed40 {
extern uintptr_t DAT_145b59860;
void* MemoryManager_Instance();
void* MemoryManager_GetThreadScrapHeap(void* owner);
void ScrapHeap_Deallocate(void* table, uintptr_t value);

// src: reasoned name (releases a non-sentinel entry through the global table)
void MemoryManager_AutoScrapBuffer_dtor(uintptr_t* entry)
{
    uintptr_t value = *entry;
    bool isEmpty = value == (DAT_145b59860 ^ 0x10);
    bool isSentinel = value == DAT_145b59860;
    if (!(isEmpty | isSentinel))
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance()), value);
}
}   // namespace f4m_141b0ed40

// @f4 0x141b0eda0
// MemoryManager::CreatePoolStore   memorymanager.cpp:668
namespace f4m_141b0edb0 {
struct Object;

struct Object
{
	char pad00[0x430];
	unsigned __int64 u430;
};

extern char cpoolStoreBuffer[];
unsigned __int64 BSSmallBlockAllocator_ctor(void*);

void MemoryManager_CreatePoolStore(Object* apThis)
{
	unsigned __int64 r0 = BSSmallBlockAllocator_ctor(cpoolStoreBuffer);
	unsigned __int64 v0 = r0;
	apThis->u430 = v0;
}
}   // namespace f4m_141b0edb0

// @f4 0x141b0edd0
// MemoryManager::CreateCompactingStore   memorymanager.cpp:703
namespace f4m_141b0ede0 {
extern char ccompactingStoreBuffer;

void* CompactingStore_Store_ctor(void* manager, unsigned long long a, unsigned long long b);

struct Owner_141b0ede0 {
    char unk000[0x438];
    void* session;  // 438
};

// src: reasoned; creates the session through the global manager (CompactingStore_Store_ctor with the two widened values). Name unknown.
void MemoryManager_CreateCompactingStore(Owner_141b0ede0* owner, unsigned int a, unsigned int b)
{
    owner->session = CompactingStore_Store_ctor(&ccompactingStoreBuffer, a, b);
}
}   // namespace f4m_141b0ede0

// @f4 0x141b0ef40
// MemoryManager::Initialize   memorymanager.cpp:474
namespace f4m_141b0ef50 {
struct MemoryManager;

struct MemoryManager
{
    int8_t m0; // +0x0
    __forceinline MemoryManager& operator=(const MemoryManager& rhs_) { m0 = (&rhs_.m0)[0]; return *this; }
    ~MemoryManager() throw() {}
    __forceinline MemoryManager(const MemoryManager& rhs_) { m0 = (&rhs_.m0)[0]; }
    MemoryManager() {}
};

extern __declspec(thread) volatile uint32_t etMemContextS;
void MemoryManager_SpecifyPools(void*);
void MemoryManager_SpecifyMemoryLayout(void*);

void MemoryManager_Initialize(MemoryManager* apThis)
{
    MemoryManager_SpecifyMemoryLayout(apThis);
    (&apThis->m0)[0] = 1;
    MemoryManager_SpecifyPools(apThis);
    etMemContextS = etMemContextS;
}
}   // namespace f4m_141b0ef50

// @f4 0x141b0f220
// MemoryManager::Reallocate   memorymanager.cpp:1179
namespace f4m_141b0f230 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    size_t Size(const void* memory) const;

protected:
    void* Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned);
};

// src: PC_PDB_2019 0x141b0f230
void* MemoryManager::Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned)
{
    void* newMemory = 0;
    if (size) {
        newMemory = Allocate(size, alignment, aligned);
        if (memory) {
            if (newMemory) {
                size_t oldSize = Size(memory);
                memcpy_s(newMemory, size, memory, oldSize < size ? oldSize : size);
            }
            Deallocate(memory, aligned);
        }
    }
    return newMemory;
}
}   // namespace f4m_141b0f230

// @f4 0x141b0f2d0
// MemoryManager::Deallocate   memorymanager.cpp:1080
namespace f4m_141b0f2e0 {
// src: PC_PDB_2019 0x141b0f2e0
// MemoryManager layout from the PC development-build symbols (fields used here).
class MemoryManager {
    bool bInitialized;                    // 0x000
    unsigned char pad01[0x27];            // 0x001
    void* pAllowOtherContextAllocs;       // 0x028
    unsigned char pad30[0x400];           // 0x030
    void* pSmallBlockAllocator;           // 0x430
    void* pCompactingStore;               // 0x438

protected:
    void Deallocate(void* apMem, bool abAlignmentRequired);
};

struct AllocRange {
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t low;
    uintptr_t unk18;
    uintptr_t high;
};

struct HeapInterface {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void release(void** out) = 0;
};

extern "C" {
extern uint64_t DAT_145b59860;
extern void (*imp_free)(void* ptr);
extern void (*imp_aligned_free)(void* ptr);
void CompactingStore_Store_DeallocatePinned(AllocRange* allocator, uint32_t first, uint32_t second, void* ptr);
bool BSSmallBlockAllocator_QBlockInStore(void* sub);
HeapInterface* MemoryManager_GetHeapForPointer(MemoryManager* manager, void* ptr);
}

static inline void releasePointer(void* ptr, bool aligned)
{
    if (aligned)
        imp_aligned_free(ptr);
    else
        imp_free(ptr);
}

void MemoryManager::Deallocate(void* apMem, bool abAlignmentRequired)
{
    if (apMem == 0)
        return;

    if (bInitialized == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    AllocRange* allocator = (AllocRange*)pCompactingStore;
    if (allocator != 0 && (uintptr_t)apMem >= allocator->low && (uintptr_t)apMem <= allocator->high) {
        CompactingStore_Store_DeallocatePinned(allocator, 0, 0, apMem);
        return;
    }

    if (pAllowOtherContextAllocs == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    if (pSmallBlockAllocator != 0) {
        if (BSSmallBlockAllocator_QBlockInStore(pSmallBlockAllocator)) {
            ((HeapInterface*)pSmallBlockAllocator)->release(&apMem);
            return;
        }
    }

    HeapInterface* other = MemoryManager_GetHeapForPointer(this, apMem);
    if (other != 0) {
        other->release(&apMem);
        return;
    }

    bool bZero = (uintptr_t)apMem == (DAT_145b59860 ^ 0x10);
    bZero |= (uintptr_t)apMem == DAT_145b59860;
    if (bZero)
        return;

    releasePointer(apMem, abAlignmentRequired);
}
}   // namespace f4m_141b0f2e0

// @f4 0x141b0f440
// MemoryManager::UpdateInitState   memorymanager.cpp:336
namespace f4m_141b0f450 {
extern __declspec(thread) uint32_t DAT_146a8c904;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void MemoryManager_ctor(void* object);

// One-time initialization guarded by state (0 = not started, 1 = running, 2 = done).
void MemoryManager_UpdateInitState(void* object, volatile long* state)
{
    if (DAT_146a8c904 == 0)
    {
        if (_InterlockedCompareExchange(state, 1, 0) == 0)
        {
            DAT_146a8c904 = 1;
            if (object)
                MemoryManager_ctor(object);
            _mm_mfence();
            *state = 2;
        }
        else
        {
            uint32_t spin = 0;
            while (*state == 1)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
}
}   // namespace f4m_141b0f450

// @f4 0x141b0f4f0
// IMemoryManagerFile::~IMemoryManagerFile   memorymanager.cpp:54
namespace f4m_141b0f500 {
// The destructor of IMemoryManagerFile: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryManagerFile {
public:
    virtual ~IMemoryManagerFile();
};

IMemoryManagerFile::~IMemoryManagerFile()
{
}
}   // namespace f4m_141b0f500

// @f4 0x141b0f510
// IMemoryManagerFileFactory::~IMemoryManagerFileFactory   memorymanager.cpp:55
namespace f4m_141b0f520 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145ac6420;
extern void* DAT_142d3d9c8[];

void IMemoryManagerFileFactory_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d3d9c8;
	DAT_145ac6420 = 0;
}
}   // namespace f4m_141b0f520

// @f4 0x141b0f530
// `anonymous namespace'::SetupZeroReturns   memorymanager.cpp:306
namespace f4m_141b0f540 {
extern char zeroReturns;
extern void* DAT_145b59860;

// src: reasoned; points the global at its default block. Name unknown.
void SetupZeroReturns_f()
{
    DAT_145b59860 = &zeroReturns;
}
}   // namespace f4m_141b0f540

// @f4 0x141b0f550
// `anonymous namespace'::AllocZero   memorymanager.cpp:314
namespace f4m_141b0f560 {
extern uint64_t DAT_145b59860;

// Toggle bit 4 of the flags; returns the old flags.
uint64_t AllocZero_f()
{
    uint64_t flags = DAT_145b59860;
    DAT_145b59860 ^= 0x10;
    return flags;
}
}   // namespace f4m_141b0f560

// @f4 0x141b0f570
// `anonymous namespace'::IsZeroAlloc   memorymanager.cpp:323
namespace f4m_141b0f580 {
extern void* DAT_145b59860;

// src: reasoned; 1 when the pointer is the global block or its bit-4 twin. Name unknown.
int IsZeroAlloc_f(void* block)
{
    return (block == (void*)((unsigned long long)DAT_145b59860 ^ 0x10)) | (block == DAT_145b59860);
}
}   // namespace f4m_141b0f580

// @f4 0x141b0f820
// MemoryManagement::PMPEventSource::PMPEventSource   memorymanager.cpp:94
namespace f4m_141b0f830 {
// MemoryManagement_PMPEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141b0f830 {
    Array_141b0f830()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array_141b0f830();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141b0f830 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141b0f830 {
    Object_141b0f830* MemoryManagement_PMPEventSource_ctor();

    Lock_141b0f830  lock;    // 00
    Array_141b0f830 first;   // 08
    Array_141b0f830 second;  // 20
    Array_141b0f830 third;   // 38
    bool            flag;    // 50
};

Object_141b0f830* Object_141b0f830::MemoryManagement_PMPEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141b0f830::Array_141b0f830();
    second.Array_141b0f830::Array_141b0f830();
    third.Array_141b0f830::Array_141b0f830();
    flag = false;
    return this;
}
}   // namespace f4m_141b0f830

// @f4 0x141b0f890
// MemoryManager::ThreadScrapHeap::ThreadScrapHeap   memorymanager.cpp:279
namespace f4m_141b0f8a0 {
extern "C" uint32_t ScrapHeap_QMaxMemory();
extern "C" void ScrapHeap_ctor(void* self, uint32_t id, uint32_t flags);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct Cls_141b0f8a0 {
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint32_t unk98;
};

extern "C" Cls_141b0f8a0* MemoryManager_ThreadScrapHeap_ctor(Cls_141b0f8a0* self)
{
    uint32_t id = ScrapHeap_QMaxMemory();
    ScrapHeap_ctor(self, id, 0x20000);
    self->unk90 = 0;
    self->unk98 = GetCurrentThreadId();
    return self;
}
}   // namespace f4m_141b0f8a0

// @f4 0x141b0f930
// BSTEventSource<MemoryManagement::PMPEvent>::~BSTEventSource<MemoryManagement::PMPEvent>
namespace f4m_141b0f940 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_141b0f940

// @f4 0x141b0fb20
// IMemoryStore::DeallocateAlign   imemorystore.h:243
namespace f4m_141b0fb30 {
class Allocator_141b0fb30 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void** pointer);
};

// src: reasoned; frees *pointer through the allocator (slot 5) and clears it. Name unknown.
void IMemoryStore_DeallocateAlign(Allocator_141b0fb30* allocator, void* unused1, void* unused2, void** pointer)
{
    allocator->Slot05(pointer);
    *pointer = 0;
}
}   // namespace f4m_141b0fb30

// @f4 0x141b0ff00
// BSTSingletonImplicit<MemoryManagement::PMPEventSource>::QInstance   bstsingleton.h:412
namespace f4m_141b0ff10 {
// src: PC_PDB_2019 0x141b0ff10

extern uint32_t DAT_145b5ae20;
extern uint32_t DAT_145b5ae88;
void QInstance_10_destroy_instance();

namespace MemoryManagement {
class PMPEventSource {
public:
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

using MemoryManagement::PMPEventSource;

extern PMPEventSource DAT_145b5ae30_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<PMPEventSource>
{
public:
    static PMPEventSource& QInstance();
};

PMPEventSource& BSTSingletonImplicit<PMPEventSource>::QInstance()
{
    uint32_t state = DAT_145b5ae20;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&DAT_145b5ae20, 1, 0);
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
                uint32_t observed = DAT_145b5ae20;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((DAT_145b5ae88 & 1) == 0)
    {
        uint32_t flags = DAT_145b5ae88 | 1;
        DAT_145b5ae30_src.m_src[0] = 0;
        void* alloc1 = &DAT_145b5ae30_src.m_allocator1;
        DAT_145b5ae88 = flags;
        DAT_145b5ae30_src.m_src[1] = 0;
        uint64_t source = DAT_145b5ae30_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&DAT_145b5ae30_src.m_allocator1);
        BSTArrayBase_ctor(&DAT_145b5ae30_src.m_array1);
        BSTArrayHeapAllocator_ctor(&DAT_145b5ae30_src.m_allocator2);
        BSTArrayBase_ctor(&DAT_145b5ae30_src.m_array2);
        BSTArrayHeapAllocator_ctor(&DAT_145b5ae30_src.m_allocator3);
        BSTArrayBase_ctor(&DAT_145b5ae30_src.m_array3);
        DAT_145b5ae30_src.m_bRegistered = 0;
        atexit(QInstance_10_destroy_instance);
    }

    PMPEventSource& result = DAT_145b5ae30_src;
    if (state == 0)
    {
        _mm_mfence();
        DAT_145b5ae20 = 2;
    }
    return result;
}
}   // namespace f4m_141b0ff10

// @f4 0x142bfd380
// `BSTSingletonImplicit<MemoryManagement::PMPEventSource>::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bfd390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145b5ae30;
void BSTEventSource_dtor(void *object);

void QInstance_10_destroy_instance() { BSTEventSource_dtor(&DAT_145b5ae30); }
}   // namespace f4m_142bfd390
