#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1413181e0
// BSTScatterTable<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPol   bstscattertable.h:1593
namespace f4m_1413181f0 {
void BSTScatterTableBase_ctor_2(void* apThis);

void* BSTScatterTable_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_1413181f0

// @f4 0x141318260
// BSTScatterTableBase<BSTScatterTableTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSTSetKeyValuePolicy,BST   bstscattertable.h:1012
namespace f4m_141318270 {
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_14380b50c[];
void MemoryManager_UpdateInitState(void* allocator, void* state);
void* MemoryManager_Allocate(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
}

// A two-word slot in the backing store; its link field is cleared on construction.
struct ArraySlot {
    void* value;
    void* link;
};

struct ArrayContainer {
    uint32_t reserved0;   // 0x00
    uint32_t capacity;    // 0x04
    uint32_t count;       // 0x08
    uint32_t limit;       // 0x0c
    void* emptyData;      // 0x10
    uint8_t pad[0x08];    // 0x18
    void* storage;        // 0x20
};

static_assert(offsetof(ArrayContainer, storage) == 0x20, "layout");

// Clears the link field of every slot in a freshly allocated block.
static void clearSlots(ArraySlot* slot, uint32_t n)
{
    while (n--) {
        slot->link = nullptr;
        ++slot;
    }
}

ArrayContainer* BSTScatterTableBase_ctor_2(ArrayContainer* self, uint32_t count)
{
    uint32_t cap;
    if (count != 0) {
        cap = 1;
        uint32_t bit = 31;
        while (cap < count && bit--)
            cap <<= 1;
    } else {
        cap = 0;
    }

    self->capacity = cap;
    self->count = cap;
    self->limit = cap;
    self->emptyData = DAT_14380b50c;

    void* storage;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        storage = MemoryManager_Allocate(&DAT_1438cc980, static_cast<size_t>(cap) * 16, 0, 0);
    } else {
        storage = nullptr;
    }
    self->storage = storage;

    if (count != 0 && storage != nullptr) {
        uint32_t n = self->capacity;
        if (n != 0)
            clearSlots(static_cast<ArraySlot*>(storage), n);
    }
    return self;
}
}   // namespace f4m_141318270

// @f4 0x141318ea0
// BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer<BSScript::Array,BSTSmartPointerIntrusiveRefCount>   bstsmartpointer.h:165
namespace f4m_141318eb0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void BSScript_Array_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,uint32_t*);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Array_dtor(object);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (uint32_t*)&DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, object, false);
}
}   // namespace f4m_141318eb0

// @f4 0x14131ab90
// BSTSmartPointerIntrusiveRefCount<BSScript::Array>::Release   bstsmartpointer.h:428
namespace f4m_14131aba0 {
class MemoryManager;

struct ReferencedResourceStorag14131aba0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void BSScript_Array_dtor(ReferencedResourceStorag14131aba0* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_14131aba0(ReferencedResourceStorag14131aba0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        BSScript_Array_dtor(resource);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_14131aba0
