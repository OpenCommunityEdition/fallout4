#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140bb10a0
// <lambda_3c462fb524fda712bb493991af099bfd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb10b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3c462fb5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb10b0

// @f4 0x140bb1120
// <lambda_d9ecb120add360387e9617c3688ad757>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb1130 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d9ecb120_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb1130

// @f4 0x140bb11a0
// <lambda_bc70477337a569e64573c4ff4ccf6115>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bb11b0 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bc704773_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bb11b0

// @f4 0x140bb1360
// <lambda_739b04923250da55d50f07c852758821>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb1370 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bb1370 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bb1370 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bb1370* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140bb1370* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_739b0492_op_call(void* context, Entry140bb1370** item)
{
    EntryManager140bb1370* manager = DAT_1458cd0a0;
    Entry140bb1370* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bb1370

// @f4 0x140bb1460
// <lambda_d9761a6897dc4b9258b1a07fda16d5f5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bb1470 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_d9761a68_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bb1470

// @f4 0x140bb1480
// <lambda_d9761a6897dc4b9258b1a07fda16d5f5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bb1490 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_d9761a68(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bb1490

// @f4 0x140bb1bd0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::Add<BGSConstructibleObject *,BGSMod::Attachment::Mod *,unsigned char,unsigned char>   bstarray.inl:665
namespace f4m_140bb1be0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor(void* pDst, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor_140bb1be0 {
    void* vftable;
    void* m_pArray;
};

struct Array_140bb1be0 {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_Add_4(Array_140bb1be0* pThis, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor_140bb1be0 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &DAT_142c496c8;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38;
        if (pElem != nullptr) {
            WorkbenchMenuBase_ModChoiceData_ctor(pElem, pArg2, pArg3, uArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace f4m_140bb1be0

// @f4 0x140bb44e0
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bb44f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bb44f0

// @f4 0x140bb4a10
// BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>::~BSTArray<WorkbenchMenuBase::ModChoiceData,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bb4a20 {
extern void WorkbenchMenuBase_ModChoiceData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_2(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                WorkbenchMenuBase_ModChoiceData_dtor(data);
                data += 0x38;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140bb4a20
