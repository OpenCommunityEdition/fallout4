#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include <string.h>
#include <stdlib.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSFixedString.h"
#include <atomic>
#include <windows.h>
#include "BSTEventSink.h"
#include <Windows.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPointer_NiTexture.h"
#include <memory>
#include <math.h>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141caecd0
// BSTextureStreamer::TextureModifyBatch::TextureModifyBatch   bstexturestreamer.cpp:2533
namespace f4m_141caece0 {
// name: vtable ??_7TextureModifyBatch@BSTextureStreamer@@6B@

extern const void* const DAT_142e2ef68[];

// src: RTTI BSTextureStreamer::TextureModifyBatch (constructor)
namespace BSTextureStreamer {
class TextureModifyBatch {
public:
    TextureModifyBatch();

    const void* const* vtable;
    void* listHead;
    void* listTail;
};
}

BSTextureStreamer::TextureModifyBatch::TextureModifyBatch()
{
    vtable = DAT_142e2ef68;
    listHead = 0;
    listTail = &listHead;
}
}   // namespace f4m_141caece0

// @f4 0x141caed00
// BSTextureStreamer::TextureModifyBatch::~TextureModifyBatch   bstexturestreamer.cpp:2535
namespace f4m_141caed10 {
// The destructor of BSTextureStreamer::TextureModifyBatch: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSTextureStreamer {
// src: RTTI
class TextureModifyBatch {
public:
    virtual ~TextureModifyBatch();
};
}

BSTextureStreamer::TextureModifyBatch::~TextureModifyBatch()
{
}
}   // namespace f4m_141caed10

// @f4 0x141caee40
// BSTextureStreamer::RefreshFromSources   bstexturestreamer.cpp:2548
namespace f4m_141caee50 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_Refresh(void*);

void BSTextureStreamer_RefreshFromSources()
{
    BSTextureStreamer_Manager_Refresh(DAT_145fff158);
}
}   // namespace f4m_141caee50

// @f4 0x141caee60
// BSTextureStreamer::GetDesc   bstexturestreamer.cpp:2556
namespace f4m_141caee70 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_GetDesc(void*, void*, void*);

void BSTextureStreamer_GetDesc(void* apArg1, void* apArg2)
{
    BSTextureStreamer_Manager_GetDesc(DAT_145fff158, apArg1, apArg2);
}
}   // namespace f4m_141caee70

// @f4 0x141caee80
// BSTextureStreamer::ExistsIn   bstexturestreamer.cpp:2563
namespace f4m_141caee90 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_ExistsIn(void*, void*);

void BSTextureStreamer_ExistsIn(void* apArg1)
{
    BSTextureStreamer_Manager_ExistsIn(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caee90

// @f4 0x141caeea0
// BSTextureStreamer::DemandLoadForHandle   bstexturestreamer.cpp:2586
namespace f4m_141caeeb0 {
// Forwards the call to the manager singleton.

struct Manager
{
	void* BSTextureStreamer_Manager_Demand(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option);
};

extern Manager* DAT_145fff158;

void* BSTextureStreamer_DemandLoadForHandle(void* a_first, void* a_second, void* a_third, bool a_flag, int32_t a_value, bool a_option)
{
	return DAT_145fff158->BSTextureStreamer_Manager_Demand(a_first, a_second, a_third, a_flag, a_value, a_option);
}
}   // namespace f4m_141caeeb0

// @f4 0x141caeee0
// BSTextureStreamer::RequestLoadForHandle   bstexturestreamer.cpp:2575
namespace f4m_141caeef0 {
extern unsigned __int64 DAT_145fff158;
void BSTextureStreamer_Manager_Request(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned int, unsigned char);

void BSTextureStreamer_RequestLoadForHandle(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned int auiArg4, unsigned int auiArg5, unsigned char auiArg6)
{
	BSTextureStreamer_Manager_Request(DAT_145fff158, auiArg0, auiArg1, auiArg2, (unsigned char)auiArg3, (unsigned int)auiArg4, (unsigned int)auiArg5, (unsigned char)((unsigned char)auiArg6));
}
}   // namespace f4m_141caeef0

// @f4 0x141caef30
// BSTextureStreamer::WaitForStreamedHandle   bstexturestreamer.cpp:2599
namespace f4m_141caef40 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_WaitForStreamedHandle(void*, void*);

void BSTextureStreamer_WaitForStreamedHandle(void* apArg1)
{
    BSTextureStreamer_Manager_WaitForStreamedHandle(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caef40

// @f4 0x141caef50
// BSTextureStreamer::EscalateHandle   bstexturestreamer.cpp:2592
namespace f4m_141caef60 {
extern void *DAT_145fff158;
void BSTextureStreamer_Manager_EscalateHandle(void *global, void *object);

void BSTextureStreamer_EscalateHandle(void *object) {
  void *global = DAT_145fff158;
  BSTextureStreamer_Manager_EscalateHandle(global, object);
}
}   // namespace f4m_141caef60

// @f4 0x141caef90
// BSTextureStreamer::TryAddToBatch   bstexturestreamer.cpp:2614
namespace f4m_141caefa0 {
extern void* DAT_145fff158;  // the global manager

bool BSTextureStreamer_Manager_TryAddToBatch(void* manager, void* a, void* b, void* c, int d);

// src: reasoned; asks the global manager through BSTextureStreamer_Manager_TryAddToBatch and adds 1 to *count when it succeeds. Name unknown.
void BSTextureStreamer_TryAddToBatch(void* a, void* b, void* c, int* count, int d)
{
    bool found = BSTextureStreamer_Manager_TryAddToBatch(DAT_145fff158, a, b, c, d);
    *count += found;
}
}   // namespace f4m_141caefa0

// @f4 0x141caf040
// BSTextureStreamer::ReleaseBatch   bstexturestreamer.cpp:2629
namespace f4m_141caf050 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_ReleaseBatch(void*, void*);

void BSTextureStreamer_ReleaseBatch(void* apArg1)
{
    BSTextureStreamer_Manager_ReleaseBatch(DAT_145fff158, apArg1);
}
}   // namespace f4m_141caf050

// @f4 0x141caf060
// BSTextureStreamer::RequestLoadForArraySlice   bstexturestreamer.cpp:2640
namespace f4m_141caf070 {
extern unsigned __int64 DAT_145fff158;
void BSTextureStreamer_Manager_RequestLoadForArraySlice(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned __int64);

void BSTextureStreamer_RequestLoadForArraySlice(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned __int64 auiArg4)
{
	BSTextureStreamer_Manager_RequestLoadForArraySlice(DAT_145fff158, auiArg0, auiArg1, (unsigned int)auiArg2, (unsigned int)auiArg3, auiArg4);
}
}   // namespace f4m_141caf070

// @f4 0x141caf0c0
// BSTextureStreamer::RequestPrefetch   bstexturestreamer.cpp:2658
namespace f4m_141caf0d0 {
extern void* DAT_145fff158;
void BSTextureStreamer_Manager_RequestPrefetch(void*, void*, int, int);

void BSTextureStreamer_RequestPrefetch(void* apArg1, int apArg2, int apArg3)
{
    BSTextureStreamer_Manager_RequestPrefetch(DAT_145fff158, apArg1, apArg2, apArg3);
}
}   // namespace f4m_141caf0d0

// @f4 0x141caf0e0
// BSTextureStreamer::GetChunkUncompressedSizesFromStream   bstexturestreamer.cpp:3219
namespace f4m_141caf0f0 {
struct Object;
struct Arg2;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x28];
	unsigned int u40;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned __int64 u0;
};



void BSTextureStreamer_GetChunkUncompressedSizesFromStream(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg2->u0 = apThis->u40;
	unsigned __int64 v0 = apThis->u10;
	apArg1->u0 = v0;
}
}   // namespace f4m_141caf0f0

// @f4 0x141caf100
// BSTextureStreamer::GetAvailableMipsFromStream   bstexturestreamer.cpp:3228
namespace f4m_141caf110 {
struct Entry_141caf110 {
    char unk00[0x10];
    unsigned short first;   // 10
    unsigned short second;  // 12
    char unk14[4];
};

struct Object_141caf110 {
    char unk00[8];
    Entry_141caf110* entries;  // 08
    char unk10[0x3c];
    unsigned int indexA;       // 4c
    unsigned int indexB;       // 50
};

// src: reasoned; reads the first value of entry indexA and the second value of entry indexB. Name unknown.
void BSTextureStreamer_GetAvailableMipsFromStream(Object_141caf110* object, unsigned int* first, unsigned int* second)
{
    *first = object->entries[object->indexA].first;
    *second = object->entries[object->indexB].second;
}
}   // namespace f4m_141caf110

// @f4 0x141caf290
// BSTextureStreamer::SetThreadAffinityEnabled   bstexturestreamer.cpp:3311
namespace f4m_141caf2a0 {
// Does nothing (an empty override or callback).
void BSTextureStreamer_SetThreadAffinityEnabled()
{
}
}   // namespace f4m_141caf2a0

// @f4 0x141caf2a0
// BSTextureStreamer::CanUseHardwareDecompression   bstexturestreamer.cpp:56
namespace f4m_141caf2b0 {
// Always false (a trivial override).
bool BSTextureStreamer_CanUseHardwareDecompression()
{
    return false;
}
}   // namespace f4m_141caf2b0

// @f4 0x141cb2a50
// BSTextureStreamer::Pager::Pager   bstexturestreamer.cpp:672
namespace f4m_141cb2a60 {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BSTextureStreamer_Pager_ctor(void* apArg1, void* apArg2)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_141cb2a60

// @f4 0x141cb3c80
// BSTextureStreamer::StreamDetailI::`scalar deleting destructor'
namespace f4m_141cb3c90 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef88[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTextureStreamer_StreamDetailI_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e2ef88;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3c90

// @f4 0x141cb3cd0
// BSTextureStreamer::TextureModifyBatch::`scalar deleting destructor'
namespace f4m_141cb3ce0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e2ef68[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTextureStreamer_TextureModifyBatch_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142e2ef68;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cb3ce0

// @f4 0x141cb6cf0
// BSTextureStreamer::zlibStreamDetail::GetTotalOut   bstexturestreamer.cpp:328
namespace f4m_141cb6d00 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int BSTextureStreamer_zlibStreamDetail_GetTotalOut(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace f4m_141cb6d00

// @f4 0x141cb7620
// BSTextureStreamer::zlibStreamDetail::InputAvailable   bstexturestreamer.cpp:287
namespace f4m_141cb7630 {
struct Object_141cb7630
{
    bool BSTextureStreamer_zlibStreamDetail_InputAvailable() const;

    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Compares the field with zero.
bool Object_141cb7630::BSTextureStreamer_zlibStreamDetail_InputAvailable() const
{
    return value != 0;
}
}   // namespace f4m_141cb7630

// @f4 0x141cb7920
// BSTextureStreamer::LocalHeap::InsertFreeBlock   bstexturestreamer.cpp:756
namespace f4m_141cb7930 {
uint64_t BSTIntrusiveRBTree_Insert(uint64_t, uint64_t, uint64_t);

uint64_t BSTextureStreamer_LocalHeap_InsertFreeBlock(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    BSTIntrusiveRBTree_Insert((arg1 + 8), arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value3 = outputValue1;
    if (!(value3 != arg2)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x30) = arg2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x28) = arg2;
        *reinterpret_cast<uint64_t*>(arg2) = (*reinterpret_cast<const uint64_t*>(arg2) | 0x4000000000000000ULL);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
        return 0x4000000000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x30) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(arg2 + 0x28) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value3 + 0x28);
    *reinterpret_cast<uint64_t*>(value7 + 0x30) = arg2;
    *reinterpret_cast<uint64_t*>(value3 + 0x28) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    return value7;
}
}   // namespace f4m_141cb7930

// @f4 0x141cb7bd0
// BSTextureStreamer::Manager::LoadChunks   bstexturestreamer.cpp:1733
namespace f4m_141cb7be0 {
struct Request_141cb7be0
{
    uint8_t  unk000[0x0C];
    uint8_t  unk00C;
    uint8_t  unk00D;
    uint8_t  unk00E[0x72];
    uint64_t unk080;      // 0x80, passed by address
    uint8_t  unk088[0x40];
    void*    unk0C8;
    uint8_t  unk0D0[0x18];
    uint32_t unk0E8;
    uint8_t  unk0EC[0x14];
    uint16_t unk100;
    uint16_t unk102;
    uint32_t unk104;
};

struct Handler_141cb7be0;
void BSTextureStreamer_Manager_LoadChunks(Handler_141cb7be0* handler, void* unk0C8, Request_141cb7be0* request, uint64_t* unk080,
                   uint32_t unk00D, uint32_t unk00C, uint32_t unk100, uint32_t unk102, bool unk104IsOne,
                   uint32_t unk0E8);

// Unpacks the request's fields and forwards them to the handler's worker function.
void BSTextureStreamer_Manager_LoadChunks_2(Handler_141cb7be0* handler, Request_141cb7be0* request)
{
    BSTextureStreamer_Manager_LoadChunks(handler, request->unk0C8, request, &request->unk080, request->unk00D, request->unk00C,
                  request->unk100, request->unk102, request->unk104 == 1, request->unk0E8);
}
}   // namespace f4m_141cb7be0

// @f4 0x141cb84c0
// BSTextureStreamer::Manager::ProcessEvent   bstexturestreamer.cpp:1562
namespace f4m_141cb84d0 {
struct ResourceRepository;
struct CriticalSection;
struct PendingResources;

void BSReadWriteLock_LockForWrite(CriticalSection* lock);
void BSReadWriteLock_UnlockWrite(CriticalSection* lock);
void BSTextureIndex_Index_OnClearRegistry(PendingResources* resources);

struct ResourceLockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

int BSTextureStreamer_Manager_ProcessEvent(ResourceRepository* repository)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(repository);
    const size_t lockOffset = 0x98d50;
    const size_t pendingResourcesOffset = 0x98d60;
    ResourceLockScope scope;
    scope.Enter(reinterpret_cast<CriticalSection*>(base + lockOffset));
    BSTextureIndex_Index_OnClearRegistry(reinterpret_cast<PendingResources*>(base + pendingResourcesOffset));
    scope.Leave();
    return 0;
}
}   // namespace f4m_141cb84d0

// @f4 0x141cb9ff0
// BSTextureStreamer::zlibStreamDetail::SetAllocators   bstexturestreamer.cpp:256
namespace f4m_141cba000 {
struct Object;

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
};



void BSTextureStreamer_zlibStreamDetail_SetAllocators(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u40 = auiArg1;
	apThis->u48 = auiArg2;
	apThis->u50 = 0;
}
}   // namespace f4m_141cba000

// @f4 0x141cba0c0
// BSTextureStreamer::zlibStreamDetail::SetAvailableIn   bstexturestreamer.cpp:273
namespace f4m_141cba0d0 {
struct Object_141cba0d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Sets the 32-bit field at offset 0x18.
void BSTextureStreamer_zlibStreamDetail_SetAvailableIn(Object_141cba0d0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141cba0d0

// @f4 0x141cba0d0
// BSTextureStreamer::Stream::SetAvailableOut   bstexturestreamer.cpp:555
namespace f4m_141cba0e0 {
struct Target_141cba0e0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Call(); // slot 4
};

struct Object_141cba0e0
{
    void BSTextureStreamer_Stream_SetAvailableOut();

    Target_141cba0e0* target; // 0x00
};

// Forwards to the target.
void Object_141cba0e0::BSTextureStreamer_Stream_SetAvailableOut()
{
    target->Call();
}
}   // namespace f4m_141cba0e0

// @f4 0x141cba0e0
// BSTextureStreamer::zlibStreamDetail::SetAvailableOut   bstexturestreamer.cpp:280
namespace f4m_141cba0f0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
void BSTextureStreamer_zlibStreamDetail_SetAvailableOut(UnknownRecord* record, int value)
{
    record->unk28 = value;
}
}   // namespace f4m_141cba0f0

// @f4 0x141cba100
// BSTextureStreamer::TextureRequestAccess::SetBlack   bstexturestreamer.cpp:1033
namespace f4m_141cba110 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetQwordBitAt90Mask1(uint64_t* fields, bool enabled) {
    if (enabled) {
        fields[18] |= 0x1;
    } else {
        fields[18] &= ~0x1;
    }
}
}   // namespace f4m_141cba110

// @f4 0x141cba120
// BSTextureStreamer::Stream::SetInputBuffer   bstexturestreamer.cpp:535
namespace f4m_141cba130 {
struct Target_141cba130
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void Call(); // slot 6
};

struct Object_141cba130
{
    void BSTextureStreamer_Stream_SetInputBuffer();

    Target_141cba130* target; // 0x00
};

// Forwards to the target.
void Object_141cba130::BSTextureStreamer_Stream_SetInputBuffer()
{
    target->Call();
}
}   // namespace f4m_141cba130

// @f4 0x141cba130
// BSTextureStreamer::zlibStreamDetail::SetInputBuffer   bstexturestreamer.cpp:295
namespace f4m_141cba140 {
// mov qword ptr [rcx + 0x10], rdx. // src: reasoned name

void BSTextureStreamer_zlibStreamDetail_SetInputBuffer(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x10) = a2;
}
}   // namespace f4m_141cba140

// @f4 0x141cba150
// BSTextureStreamer::TextureRequestAccess::SetLeftChild   bstexturestreamer.cpp:1049
namespace f4m_141cba160 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void BSTextureStreamer_TextureRequestAccess_SetLeftChild(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba160

// @f4 0x141cba1a0
// BSTextureStreamer::Stream::SetOutputBuffer   bstexturestreamer.cpp:540
namespace f4m_141cba1b0 {
struct Target_141cba1b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void Call(); // slot 11
};

struct Object_141cba1b0
{
    void BSTextureStreamer_Stream_SetOutputBuffer();

    Target_141cba1b0* target; // 0x00
};

// Forwards to the target.
void Object_141cba1b0::BSTextureStreamer_Stream_SetOutputBuffer()
{
    target->Call();
}
}   // namespace f4m_141cba1b0

// @f4 0x141cba1b0
// BSTextureStreamer::zlibStreamDetail::SetOutputBuffer   bstexturestreamer.cpp:335
namespace f4m_141cba1c0 {
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void BSTextureStreamer_zlibStreamDetail_SetOutputBuffer(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = a2;
}
}   // namespace f4m_141cba1c0

// @f4 0x141cba1e0
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetRed   bstexturestreamer.cpp:724
namespace f4m_141cba1f0 {
void LocalHeap_FreeBlockAccess_SetRed(void *object, uint8_t value) {
  uint64_t *flags =
      reinterpret_cast<uint64_t *>(static_cast<char *>(object) + 0x38);
  if (value) {
    *flags &= ~1ULL;
  } else {
    *flags |= 1;
  }
}
}   // namespace f4m_141cba1f0

// @f4 0x141cba1f0
// BSTextureStreamer::TextureRequestAccess::SetRed   bstexturestreamer.cpp:1035
namespace f4m_141cba200 {
struct Object_141cba200 {
    char unk00[0x90];
    unsigned long long flags;  // 90
};

// src: reasoned; clears bit 0 of the flags when the argument is true, sets it otherwise. Name unknown.
void BSTextureStreamer_TextureRequestAccess_SetRed(Object_141cba200* object, bool clear)
{
    if (clear) {
        object->flags &= ~1ull;
        return;
    }
    object->flags |= 1;
}
}   // namespace f4m_141cba200

// @f4 0x141cba220
// BSTextureStreamer::TextureRequestAccess::SetRightChild   bstexturestreamer.cpp:1051
namespace f4m_141cba230 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void BSTextureStreamer_TextureRequestAccess_SetRightChild(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba230

// @f4 0x141cba230
// BSTextureStreamer::LocalHeap::FreeBlockAccess::SetRootPtr   bstexturestreamer.cpp:744
namespace f4m_141cba240 {
// mov qword ptr [rcx + 0x20], rdx. // src: reasoned name

void LocalHeap_FreeBlockAccess_SetRootPtr(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x20) = a2;
}
}   // namespace f4m_141cba240

// @f4 0x141cba240
// BSTextureStreamer::TextureRequestAccess::SetRootPtr   bstexturestreamer.cpp:1055
namespace f4m_141cba250 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void BSTextureStreamer_TextureRequestAccess_SetRootPtr(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_141cba250

// @f4 0x141cba250
// BSTextureStreamer::Stream::SetStreamDetail   bstexturestreamer.cpp:504
namespace f4m_141cba260 {
void BSTextureStreamer_Stream_SetStreamDetail(__int64* destination, __int64 value)
{
    *destination = value;
}
}   // namespace f4m_141cba260

// @f4 0x141cba2a0
// BSTextureStreamer::Stream::SetTotalOut   bstexturestreamer.cpp:545
namespace f4m_141cba2b0 {
struct Target_141cba2b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Call(); // slot 2
};

struct Object_141cba2b0
{
    void BSTextureStreamer_Stream_SetTotalOut();

    Target_141cba2b0* target; // 0x00
};

// Forwards to the target.
void Object_141cba2b0::BSTextureStreamer_Stream_SetTotalOut()
{
    target->Call();
}
}   // namespace f4m_141cba2b0

// @f4 0x141cba2b0
// BSTextureStreamer::zlibStreamDetail::SetTotalOut   bstexturestreamer.cpp:266
namespace f4m_141cba2c0 {
struct Object_141cba2c0
{
    uint8_t unk00[0x2C];
    uint32_t value; // 0x2C
};

// Sets the 32-bit field at offset 0x2C.
void BSTextureStreamer_zlibStreamDetail_SetTotalOut(Object_141cba2c0* object, uint32_t value)
{
    object->value = value;
}
}   // namespace f4m_141cba2c0

// @f4 0x141cbb7b0
// BSTextureStreamer::Manager::zscrapAllocate   bstexturestreamer.cpp:1118
namespace f4m_141cbb7c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate(void*, uint32_t, uint32_t);

void BSTextureStreamer_Manager_zscrapAllocate(void*, uint32_t value2, uint32_t value3)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), value2 * value3, 8);
}
}   // namespace f4m_141cbb7c0

// @f4 0x141cbb810
// BSTextureStreamer::Manager::zscrapDeallocate   bstexturestreamer.cpp:1126
namespace f4m_141cbb820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTextureStreamer_Manager_zscrapDeallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141cbb820
