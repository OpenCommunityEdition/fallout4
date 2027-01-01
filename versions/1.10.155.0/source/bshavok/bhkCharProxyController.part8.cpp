#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>

// @f4 0x141dc6620
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::DeferredHkObjectInteractionsCmd const &>   bstarray.inl:1352
namespace f4m_141dc6630 {
void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(void* element, void* context);

struct Element
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ElementArray
{
    Element* data;
};

void BSTArray_ConstructItems(ElementArray* array, uint32_t start, uint32_t count, void* context)
{
    Element* element = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (element != 0)
            bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(element, context);
        ++element;
    }
}
}   // namespace f4m_141dc6630

// @f4 0x141dc74b0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_141dc74c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_Add_3(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_141dc74c0

// @f4 0x141dc7580
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_141dc7590 {
// src: PC_PDB_2019 0x141dc7590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c496c8[];
extern uint8_t DAT_142c6b140[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);
void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor(uint8_t*, uint8_t*);

uint32_t BSTArray_Add_5(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint32_t t0;
    uint32_t r1;
    t0 = *(uint32_t*)(self + 0x8);
    *(uint64_t*)((uint8_t*)l18 + 0x8) = (uint64_t)self;
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c6b140;
    r1 = BSTArrayBase_AddUninitialized((uint8_t*)((uint64_t)self + (uint64_t)0x10), ((uint8_t*)l18), t0, 0x18);
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c496c8;
    if ((r1 != 0xffffffffu)) {
        if (((*(uint64_t*)(self) + (((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)2)) * (uint64_t)8)) != (uint64_t)0)) {
            bhkCharProxyManager_DeferredHkObjectInteractionsCmd_ctor((uint8_t*)(*(uint64_t*)(self) + (((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)2)) * (uint64_t)8)), a1);
        }
    }
    return r1;
}
}   // namespace f4m_141dc7590

// @f4 0x141dc7680
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add   bstarray.inl:584
namespace f4m_141dc7690 {
namespace bhkCharProxyManager {
// A trigger-volume event command: 24 bytes.
struct TriggerVolumeEventCmd {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
}

// The heap block of a 16-byte-aligned BSTArray: data and capacity, the array's first subobject.
struct AlignedBlock141dc7690 : BSTArrayHeapAllocator {
};

// A 16-byte-aligned heap array allocator: its block is the array's first subobject, its functor is the
// allocator-side helper AddUninitialized grows through.  src: RTTI (vtable ??_7AllocatorFunctor@?$BSTAlignedHeapArrayAllocator@$0BA@@@6B@)
template <int Alignment>
struct BSTAlignedHeapArrayAllocator {
    typedef AlignedBlock141dc7690 Allocator;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* apAllocator) : allocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    uint32_t Add(const T& item);
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
// src: PC_PDB_2019 0x141dc7690
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& item)
{
    uint32_t currentCapacity = capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, currentCapacity, sizeof(T));
    if (index != (uint32_t)-1) {
        new (&static_cast<T*>(data)[index]) T(item);
    }
    return index;
}

template uint32_t BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(
    const bhkCharProxyManager::TriggerVolumeEventCmd& item);
}   // namespace f4m_141dc7690

// @f4 0x141dc77a0
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dc77b0 {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpBodyPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpBody*));
}
}   // namespace f4m_141dc77b0

// @f4 0x141dc77e0
// BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dc77f0 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x50);
    return result2;
}
}   // namespace f4m_141dc77f0

// @f4 0x141dc7820
// BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dc7830 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_2(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x18);
    return result2;
}
}   // namespace f4m_141dc7830

// @f4 0x141dc7860
// BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dc7870 {
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_AddUninitialized_3(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = BSTArrayBase_AddUninitialized((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace f4m_141dc7870

// @f4 0x141dc78a0
// BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd,BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141dc78b0 {
// Aligned heap allocator (16-byte alignment); the array's element data lives in front of the count.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;             // 0x00
    uint32_t capacity;      // 0x08
};

class AlignedArray_141dc78b0 : public BSTAlignedHeapArrayAllocator<16>
{
public:
    BSTArrayBase base;      // 0x10
};

uint32_t BSTArray_AddUninitialized_4(AlignedArray_141dc78b0* array)
{
    uint32_t capacity = array->capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(array);
    return array->base.AddUninitialized(functor, capacity, 0x18);
}
}   // namespace f4m_141dc78b0

// @f4 0x141dc8700
// BSTArray<hknpBody const *,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141dc8710 {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void HknpBodyPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(HknpBody*));
}
}   // namespace f4m_141dc8710
