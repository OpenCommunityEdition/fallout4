#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406b96d0
// BGSProcedureTreeRandomExecState::~BGSProcedureTreeRandomExecState
namespace f4m_1406b96e0 {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// An object whose array sits at +0x18.  src: reasoned name
struct ArrayOwner {
    char unknown000[0x18];
    HeapArray array;

    void BGSProcedureTreeRandomExecState_dtor();
};

void BGSProcedureTreeOneChildExecState_dtor(ArrayOwner* owner);

// Tears the array down, then runs the base teardown.
void ArrayOwner::BGSProcedureTreeRandomExecState_dtor()
{
    array.Destroy();
    BGSProcedureTreeOneChildExecState_dtor(this);
}
}   // namespace f4m_1406b96e0

// @f4 0x1406bb670
// BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::`scalar deleting destructor'
namespace f4m_1406bb680 {
// Virtual slot 0 (scalar deleting destructor) of a procedure-tree exec state item: destroys the object and, when
// bit 0 of a_flags is set, returns its memory to the pooled heap.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledObject
{
	void BGSProcedureTreeOneChildExecState_dtor();
	PooledObject* BGSTypedItem_scalar_deleting_destructor_9(uint32_t a_flags);

	uint64_t unk00;  // 00
};

PooledObject* PooledObject::BGSTypedItem_scalar_deleting_destructor_9(uint32_t a_flags)
{
	BGSProcedureTreeOneChildExecState_dtor();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
		DAT_1438cc980.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace f4m_1406bb680

// @f4 0x1406bcce0
// BGSProcedureTreeRandomExecState::`scalar deleting destructor'
namespace f4m_1406bccf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BGSProcedureTreeOneChildExecState_dtor(Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSProcedureTreeRandomExecState_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m18 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18, apArg2);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    BGSProcedureTreeOneChildExecState_dtor(apArg1);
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
}   // namespace f4m_1406bccf0

// @f4 0x1406bf320
// BGSProcedureTreeRandomExecState::QNodeIndex   bgsproceduretree.h:531
namespace f4m_1406bf330 {
// An indexable table: the current index and the element array.
// src: reasoned name
struct Lookup
{
    unsigned char pad00[0x10];
    uint32_t index;    // 0x10
    unsigned char pad14[4];
    uint32_t* items;   // 0x18
};

// Returns the element at the table's current index.
extern "C" uint32_t BGSProcedureTreeRandomExecState_QNodeIndex(Lookup* self)
{
    return self->items[self->index];
}
}   // namespace f4m_1406bf330
