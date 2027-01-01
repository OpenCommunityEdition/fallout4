#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141ac8db0
// BSAudioManager::SyncedPlaybackManager::AddToFamily   bsaudiomanager.cpp:4259
namespace f4m_141ac8dc0 {
// src: PC_PDB_2019 0x141ac8dc0

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern uint8_t DAT_142c4b9d0[];
extern uint8_t DAT_142c4a948[];

struct SmallArray_141ac8dc0
{
    uint32_t capacityAndFlags;
    uint8_t unk04[4];
    void* data;
    BSTArrayBase base;
};

struct Lookup_141ac8dc0
{
    SmallArray_141ac8dc0** result;
    uint32_t value;
};

struct OuterArray_141ac8dc0
{
    void* data;
    uint32_t capacity;
    uint8_t unk0c[4];
    BSTArrayBase base;
};

struct Functor_141ac8dc0
{
    void* vtable;
    void* allocator;
};

union StackSlot_141ac8dc0
{
    Lookup_141ac8dc0 lookup;
    Functor_141ac8dc0 functor;
};

extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
extern "C" SmallArray_141ac8dc0* BSTSmallArray_ctor(void* memory, uint32_t mode);
extern "C" void BSTArray_ForEach(OuterArray_141ac8dc0* array, Lookup_141ac8dc0* lookup);

static inline uint32_t AddUninitialized_141ac8dc0(BSTArrayBase* base, Functor_141ac8dc0& functor, void* vtable, void* allocator, uint32_t capacity, uint32_t itemSize)
{
    functor.vtable = vtable;
    functor.allocator = allocator;
    return base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, itemSize);
}

static inline void StoreInt_141ac8dc0(SmallArray_141ac8dc0* small, uint32_t index, uint32_t value)
{
    uint32_t* data = (small->capacityAndFlags & 0x80000000)
        ? reinterpret_cast<uint32_t*>(&small->data)
        : static_cast<uint32_t*>(small->data);
    uint32_t* slot = data + index;
    if (slot)
        *slot = value;
}

static inline void StorePointer_141ac8dc0(OuterArray_141ac8dc0* array, uint32_t index, SmallArray_141ac8dc0* value)
{
    void** slot = reinterpret_cast<void**>(array->data) + index;
    if (slot)
        *slot = value;
}

void BSAudioManager_SyncedPlaybackManager_AddToFamily(OuterArray_141ac8dc0* array, uint32_t value1, uint32_t value2)
{
    uint32_t firstValue = value1;
    SmallArray_141ac8dc0* found;
    SmallArray_141ac8dc0** result = &found;
    StackSlot_141ac8dc0 slot;
    slot.lookup.result = result;
    uint32_t secondValue = value2;
    OuterArray_141ac8dc0* target = array;
    slot.lookup.value = firstValue;
    found = 0;
    BSTArray_ForEach(array, &slot.lookup);
    SmallArray_141ac8dc0* small = found;
    uint8_t* smallVtable = DAT_142c4b9d0;
    if (!small)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
        small = memory ? BSTSmallArray_ctor(memory, 2) : 0;
        uint32_t capacity = small->capacityAndFlags & 0x7fffffff;
        uint32_t index = AddUninitialized_141ac8dc0(&small->base, slot.functor, smallVtable, small, capacity, 4);
        if (index != 0xffffffff)
            StoreInt_141ac8dc0(small, index, firstValue);
        uint32_t outerCapacity = target->capacity;
        uint32_t outerIndex = AddUninitialized_141ac8dc0(&target->base, slot.functor, DAT_142c4a948, target, outerCapacity, 8);
        if (outerIndex != 0xffffffff)
            StorePointer_141ac8dc0(target, outerIndex, small);
    }
    uint32_t capacity = small->capacityAndFlags & 0x7fffffff;
    uint32_t index = AddUninitialized_141ac8dc0(&small->base, slot.functor, smallVtable, small, capacity, 4);
    if (index != 0xffffffff)
        StoreInt_141ac8dc0(small, index, secondValue);
}
}   // namespace f4m_141ac8dc0
