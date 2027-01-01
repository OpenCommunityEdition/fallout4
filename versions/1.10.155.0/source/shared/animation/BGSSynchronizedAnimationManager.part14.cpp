#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>
#include <emmintrin.h>
#include <type_traits>

// @f4 0x140814f60
// Find<BSTEventSink<BSTransformDeltaEvent> *,ArrayEqualFunctor<BSTEventSink<BSTransformDeltaEvent> *,BSTEventSink<BSTransformDeltaEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent> *>   bstarrayalg.h:197
namespace f4m_140814f70 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_f(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140814f70

// @f4 0x140814fb0
// Find<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent> *>   bstarrayalg.h:220
namespace f4m_140814fc0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140814fc0

// @f4 0x140815770
// IsInArray<BSTEventSink<BSTransformDeltaEvent> *,ArrayEqualFunctor<BSTEventSink<BSTransformDeltaEvent> *,BSTEventSink<BSTransformDeltaEvent> *>,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent>   bstarrayalg.h:305
namespace f4m_140815780 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_f(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140815780

// @f4 0x1408157d0
// IsInArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator,BSTEventSink<BSTransformDeltaEvent> *>   bstarrayalg.h:310
namespace f4m_1408157e0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1408157e0

// @f4 0x140816360
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:102
namespace f4m_140816370 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140816370Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown140816370Functor& functor, uint32_t count, uint32_t itemSize);

template <class Event>
class BSTEventSource;

class BSTransformDeltaEvent;

// A BSTArray<BSTEventSource<BSTransformDeltaEvent>*> on the heap allocator.  src: PC_PDB_2019 0x140816370
class Unknown140816370 {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140816370
    Unknown140816370* BSTArray_ctor(const Unknown140816370& aCopy);

    BSTEventSource<BSTransformDeltaEvent>* const* begin() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* first = nullptr;
        if (base.size) {
            first = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data);
        }
        return first;
    }
    BSTEventSource<BSTransformDeltaEvent>* const* end() const
    {
        BSTEventSource<BSTransformDeltaEvent>* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BSTEventSource<BSTransformDeltaEvent>* const*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140816370Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
    }

    void Add(BSTEventSource<BSTransformDeltaEvent>* const& item)
    {
        Unknown140816370Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSTEventSource<BSTransformDeltaEvent>*));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<BSTEventSource<BSTransformDeltaEvent>**>(allocator.data) + index) BSTEventSource<BSTransformDeltaEvent>*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown140816370* Unknown140816370::BSTArray_ctor(const Unknown140816370& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    BSTEventSource<BSTransformDeltaEvent>* const* item = aCopy.begin();
    BSTEventSource<BSTransformDeltaEvent>* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_140816370

// @f4 0x140816450
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140816460 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140816460

// @f4 0x1408171a0
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1408171b0 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSourceBSTransformDeltaEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1408171b0

// @f4 0x140818730
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140818740 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140818740

// @f4 0x140818790
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1408187a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1408187a0

// @f4 0x140818bf0
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818c00

// @f4 0x140818c30
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140818c40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140818c40

// @f4 0x140819000
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140819010 {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSourceBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140819010

// @f4 0x14081a3c0
// BSTArray<BSTEventSource<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14081a3d0 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_14081a3d0

// @f4 0x14081a520
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_14081a530 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_14081a530

// @f4 0x14081af60
// BSTArray<BSTEventSink<BSTransformDeltaEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_14081af70 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14081af70
