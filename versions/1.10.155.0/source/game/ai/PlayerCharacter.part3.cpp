#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <time.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <new>
#include <stddef.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <float.h>
#include <cstdint>
#include <atomic>
#include "BSScrapArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "hkPlanarPrelude.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include "hkMultiMap.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140ec9f10
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::Add<hknpBSMouseSpringAction *>   bstarray.inl:629
namespace f4m_140ec9f20 {
// A reference-counted object's count word: the count sits in the low half and the handle
// flag word above it.  src: reasoned name
union RefWord {
    uint32_t raw;
    struct {
        uint16_t count;
        uint16_t handleFlags;
    };
};

struct RefObject {
    void* typeInfo;  // 0x00
    RefWord word;    // 0x08
};

// The dynamic array of object pointers, held as a heap allocator block plus the element count.
struct RefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_15(RefObject* object);
};

// Appends a pointer to the array, taking a handle reference on the object first.
uint32_t RefObjectArray::BSTArray_Add_15(RefObject* object) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(RefObject*));
    if (index != (uint32_t)-1) {
        RefObject** slot = static_cast<RefObject**>(data) + index;
        if (slot) {
            if (object != 0 && object->word.handleFlags != 0) {
                uint32_t old, next;
                do {
                    old = object->word.raw;
                    next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
                } while (_InterlockedCompareExchange((long*)&object->word.raw, next, old) != (long)old);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace f4m_140ec9f20

// @f4 0x140eca150
// AddUnique<MagicItem *,BSTSmallArrayHeapAllocator<32> >   bstarrayalg.h:351
namespace f4m_140eca160 {
// addr: 0x140eca160
// src: public symbol PC_PDB_2019 0x140eca160
// AddUnique for a small array of MagicItem pointers: find the value, append it when absent

class MagicItem;

class BSTSmallArrayHeapAllocator_140eca160
{
public:
    uint32_t uiCapacity; // 0x00, high bit set while the local buffer is in use
    union
    {
        MagicItem** pHeapBuffer; // 0x08
        MagicItem* LocalBuffer[4];
    };
};

class BSTArray_140eca160 : public BSTSmallArrayHeapAllocator_140eca160
{
public:
    // BSTArray::Add
    uint32_t BSTArray_Add_17(MagicItem* const& arValue);

    uint32_t uiSize; // 0x28
};

uint32_t AddUnique_f(BSTArray_140eca160& arArray, MagicItem* const& arValue)
{
    uint32_t uiFound = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.uiSize && uiFound == (uint32_t)-1; ++i)
    {
        MagicItem* const* pBuffer = (arArray.uiCapacity & 0x80000000) ? arArray.LocalBuffer : arArray.pHeapBuffer;
        if (pBuffer[i] == arValue)
            uiFound = i;
    }
    uint32_t uiIndex = uiFound;
    if (uiIndex == (uint32_t)-1)
        uiIndex = arArray.BSTArray_Add_17(arValue);
    return uiIndex;
}
}   // namespace f4m_140eca160

// @f4 0x140ecd640
// Find<MagicItem *,ArrayEqualFunctor<MagicItem *,MagicItem *>,BSTSmallArrayHeapAllocator<32>,MagicItem *>   bstarrayalg.h:197
namespace f4m_140ecd650 {
uint32_t Find_77(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 40);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140ecd650

// @f4 0x140ecd6a0
// Find<MagicItem *,BSTSmallArrayHeapAllocator<32>,MagicItem *>   bstarrayalg.h:220
namespace f4m_140ecd6b0 {
typedef uint64_t _Elem_140ecd6b0;
struct _SmallArr_140ecd6b0 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_140ecd6b0 inlineBuf[1];
        _Elem_140ecd6b0* heapPtr;
    };
    uint8_t pad10[0x18];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_140ecd6b0* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey_140ecd6b0(_SmallArr_140ecd6b0* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace f4m_140ecd6b0

// @f4 0x140ed5f50
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:43
namespace f4m_140ed5f60 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_44(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140ed5f60

// @f4 0x140ed60e0
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140ed60f0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_53(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140ed60f0

// @f4 0x140ed8260
// BSTSmallArray<MagicItem *,4>::BSTSmallArray<MagicItem *,4>   bstsmallarray.inl:129
namespace f4m_140ed8270 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140ed8270

// @f4 0x140ed9a20
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::~BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >   bstarray.inl:155
namespace f4m_140ed9a30 {
// BSTArray_dtor_45: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140ed9a30 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140ed9a30 {
    void BSTArray_dtor_45();

    SmallArrayAllocator_140ed9a30 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140ed9a30::BSTArray_dtor_45()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140ed9a30

// @f4 0x140ed9c40
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140ed9c50 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_53(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140ed9c50

// @f4 0x140edc6e0
// hkRefPtr<hknpBSMouseSpringAction>::~hkRefPtr<hknpBSMouseSpringAction>   hkrefptr.inl:61
namespace f4m_140edc6f0 {
class hkClass;

class hkReferencedObject140edc6f0 {
public:
    virtual ~hkReferencedObject140edc6f0();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields140edc6f0 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields140edc6f0 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_140edc6f0(hkReferencedObject140edc6f0*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject140edc6f0* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_140edc6f0

// @f4 0x140eded70
// hkRefPtr<hknpBSMouseSpringAction>::`scalar deleting destructor'
namespace f4m_140eded80 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_140eded80 {
    hkRefPtr_140eded80& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_140eded80& hkRefPtr_140eded80::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace f4m_140eded80

// @f4 0x140edff60
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::Add   bstarray.inl:584
namespace f4m_140edff70 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140edff70;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140edff70> SmallPointerAllocator_140edff70;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140edff70 : public SmallPointerStorage_140edff70
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_17(SmallPointerArray_140edff70* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140edff70 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140edff70

// @f4 0x140ee0b20
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::AddUninitialized   bstarray.inl:731
namespace f4m_140ee0b30 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140ee0b30

// @f4 0x140ee0c60
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140ee0c70 {
struct HkRefPtrHknpBSMouseSpringAction;  // hkRefPtr<hknpBSMouseSpringAction>

// BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>
struct HkRefPtrHknpBSMouseSpringActionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHknpBSMouseSpringActionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hknpBSMouseSpringAction>) */);
}
}   // namespace f4m_140ee0c70

// @f4 0x140ee1a70
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::Clear   bstarray.inl:1188
namespace f4m_140ee1a80 {
// BSTArray_Clear_4: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140ee1a80 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_140ee1a80 {
    void BSTArray_Clear_4(bool a_freeMemory);

    SmallArrayAllocator_140ee1a80 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140ee1a80::BSTArray_Clear_4(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140ee1a80

// @f4 0x140ee1c20
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140ee1c30 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140ee1c30

// @f4 0x140ee26a0
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::DestructItems   bstarray.inl:1452
namespace f4m_140ee26b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_42()
{
}
}   // namespace f4m_140ee26b0

// @f4 0x140ee2750
// BSTArray<hkRefPtr<hknpBSMouseSpringAction>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140ee2760 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_140ee2760 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_140ee2760(hkRefPtrArray_140ee2760* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_140ee2760

// @f4 0x140ee4560
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::MoveItems   bstarray.inl:1478
namespace f4m_140ee4570 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_140ee4570(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x28)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_140ee4570

// @f4 0x140ef27d0
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::Remove   bstarray.inl:1040
namespace f4m_140ef27e0 {
typedef void* ArrayElement;

void BSTArrayBase_MoveItems(uint32_t* size, ArrayElement* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t elementSize);

struct SmallPointerArray
{
    uint32_t capacityAndFlags;
    union
    {
        ArrayElement entriesInline[4];
        ArrayElement* entriesHeap;
    };
    uint32_t size;

    ArrayElement* Entries()
    {
        const uint32_t inlineStorage = 0x80000000u;
        return capacityAndFlags & inlineStorage ? entriesInline : entriesHeap;
    }

    void BSTArray_Remove_3(uint32_t first, uint32_t count);
};

void SmallPointerArray::BSTArray_Remove_3(uint32_t first, uint32_t count)
{
    if (count == size)
    {
        if (Entries())
            size = 0;
    }
    else
    {
        const uint32_t tailLength = size - first - count;
        BSTArrayBase_MoveItems(&size, Entries(), first, first + count,
                     tailLength, sizeof(ArrayElement));
        size -= count;
    }
}
}   // namespace f4m_140ef27e0

// @f4 0x140ef2cf0
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::RemoveAt   bstarray.inl:1076
namespace f4m_140ef2d00 {
class MagicItem;

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2d00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32 > >::RemoveAt(BSTArrayIterator<MagicItem*>);
}   // namespace f4m_140ef2d00

// @f4 0x140ef3de0
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::RemoveFast   bstarray.inl:1121
namespace f4m_140ef3df0 {
class MagicItem;

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32> > MagicItemArray;
typedef BSTArrayIterator<MagicItem*> MagicItemIterator;

template<>
// src: PC_PDB_2019 0x140ef3df0
MagicItemIterator MagicItemArray::RemoveFast(MagicItemIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(MagicItem*));
    --size;
    return MagicItemIterator(*this, index);
}
}   // namespace f4m_140ef3df0

// @f4 0x140ef3ea0
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::RemoveFast   bstarray.inl:1146
namespace f4m_140ef3eb0 {
struct SmallArray_140ef3eb0
{
    uint32_t flags;             // 0x00: bit 31 = elements live inline at 0x08
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[32];
    };
    BSTArrayBase base;          // 0x28

    void* Data() { return (flags & 0x80000000) ? (void*)inlineData : heapData; }

    void BSTArray_RemoveFast_39(uint32_t index, uint32_t count);
};

void SmallArray_140ef3eb0::BSTArray_RemoveFast_39(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    uint32_t total = count;
    uint32_t remaining = size - index - count;
    if (remaining < count)
        count = remaining;
    uint32_t src = size - count;
    base.MoveItems(Data(), index, src, count, 8);
    base.size -= total;
}
}   // namespace f4m_140ef3eb0

// @f4 0x140efa540
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::begin   bstarray.inl:286
namespace f4m_140efa550 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x18];
    uint32_t unknown028;
};

uint64_t* BSTArray_begin_49(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown028 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140efa550

// @f4 0x140efaee0
// BSTArray<MagicItem *,BSTSmallArrayHeapAllocator<32> >::end   bstarray.inl:308
namespace f4m_140efaef0 {
struct SmallBufferArray {
    uint32_t flags;
    uint32_t unk04;
    char* data;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t index;
};

void** BSTArray_end_49(SmallBufferArray* a1, void** out) {
    uint32_t n = a1->index;
    if (n == 0) {
        *out = nullptr;
        return out;
    }
    char* p;
    if (a1->flags & 0x80000000u) {
        p = reinterpret_cast<char*>(&a1->data);
    } else {
        p = a1->data;
    }
    size_t idx = n;
    p += idx * 8;
    *out = p;
    return out;
}
}   // namespace f4m_140efaef0

// @f4 0x140efafc0
// hkRefPtr<hkbFootIkDriver>::val   hkrefptr.inl:127
namespace f4m_140efafd0 {
__int64 hkRefPtr_val(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140efafd0

// @f4 0x140efafd0
// hkRefPtr<hknpBSMouseSpringAction>::val   hkrefptr.inl:127
namespace f4m_140efafe0 {
__int64 hkRefPtr_val_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140efafe0
