#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <type_traits>
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "BSExtraData.h"
#include <atomic>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x140a97330
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::ConstructItems<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> > co   bstarray.inl:1352
namespace f4m_140a97340 {
class BGSInventoryItem {
public:
    class Stack;
};
class ScrapHeap;
template<class T, unsigned N>
class BSTSmallArray {
public:
    BSTSmallArray(const BSTSmallArray&);
private:
    unsigned capacityAndFlags;
    union { T* heap; T local[N]; };
    unsigned size;
};
typedef BSTSmallArray<unsigned short, 4> StackIndices;
extern void BSTArray_ctor(StackIndices*, const StackIndices&) throw();
template<>
inline StackIndices::BSTSmallArray(const StackIndices& other) { BSTArray_ctor(this, other); }

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<const BGSInventoryItem::Stack*, StackIndices> StackEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x140a97340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<StackEntry, BSScrapArrayAllocator>::ConstructItems<const StackEntry&>(
    unsigned, unsigned, const StackEntry&);
}   // namespace f4m_140a97340

// @f4 0x140a99fc0
// BSScrapArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> > >::BSScrapArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> > >   bsscraparray.inl:23
namespace f4m_140a99fd0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a99fd0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a99fd0* BSScrapArray_ctor_2();
};

extern void BSTArrayBase_ctor(void*);

Cls140a99fd0* Cls140a99fd0::BSScrapArray_ctor_2()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a99fd0

// @f4 0x140a9a290
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapA   bstarray.inl:43
namespace f4m_140a9a2a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a9a2a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a9a2a0* BSTArray_ctor_13();
};

extern void BSTArrayBase_ctor(void*);

Cls140a9a2a0* Cls140a9a2a0::BSTArray_ctor_13()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140a9a2a0

// @f4 0x140a9b5c0
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >   bsttuple.h:31
namespace f4m_140a9b5d0 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSTArray_ctor(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BSTTuple_ctor(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSTArray_ctor(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace f4m_140a9b5d0

// @f4 0x140a9b5f0
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >   bsttuple.h:29
namespace f4m_140a9b600 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0xc];
	Member18 k18;
};
void BSTArrayBase_ctor(void* apThis);

Object* BSTTuple_ctor_2(Object* apThis)
{
	apThis->u8 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_140a9b600

// @f4 0x140a9c550
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::~BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrap   bstarray.inl:155
namespace f4m_140a9c560 {
// src: PC_PDB_2019 0x140a9c560
// BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::~BSTArray() (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its small
// array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template class BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>;
}   // namespace f4m_140a9c560

// @f4 0x140a9d4e0
// BSTSmallArray<unsigned short,4>::~BSTSmallArray<unsigned short,4>
namespace f4m_140a9d4f0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140a9d4f0

// @f4 0x140a9d590
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::~BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
namespace f4m_140a9d5a0 {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Inner* inner);
void BSTArrayBase_dtor(uint32_t* value);

void BSTTuple_dtor(Object* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        inner->value = 0;
    }
    BSTArrayBase_dtor(&inner->value);
}
}   // namespace f4m_140a9d5a0

// @f4 0x140a9faa0
// BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >::`scalar deleting destructor'
namespace f4m_140a9fab0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallPointerAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

// Heap object holding a small pointer array.
struct PointerListHolder
{
    void* owner;
    SmallPointerArray items;  // 0x08

    PointerListHolder* BSTTuple_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
PointerListHolder* PointerListHolder::BSTTuple_scalar_deleting_destructor(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a9fab0

// @f4 0x140aa0710
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140aa0720 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140aa0720Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown140aa0720Stack;
class Unknown140aa0720Indices;

// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&)  src: f4decomp_symbols.json
void BSTArray_ctor(Unknown140aa0720Indices* array, const Unknown140aa0720Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: up to four indices kept in place, more on the heap.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown140aa0720Indices {
public:
    Unknown140aa0720Indices(const Unknown140aa0720Indices& other) { BSTArray_ctor(this, &other); }

    uint32_t capacityAndFlag;
    void* heapOrLocal;
    BSTArrayBase base;
};

// An inventory stack and the indices that belong to it.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown140aa0720Tuple {
    Unknown140aa0720Tuple(const Unknown140aa0720Tuple& other) : first(other.first), second(other.second) {}

    const Unknown140aa0720Stack* first;
    Unknown140aa0720Indices second;
};

// A BSScrapArray of stack/index pairs.
class Unknown140aa0720Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a copy of aValue and returns its index.
    // src: PC_PDB_2019 0x140aa0720 (BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_Add_13(const Unknown140aa0720Tuple& aValue);
};

uint32_t Unknown140aa0720Array::BSTArray_Add_13(const Unknown140aa0720Tuple& aValue)
{
    Unknown140aa0720Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown140aa0720Tuple));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140aa0720Tuple*>(pBuffer) + index) Unknown140aa0720Tuple(aValue);
    }
    return index;
}
}   // namespace f4m_140aa0720

// @f4 0x140aa0d50
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140aa0d60 {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace f4m_140aa0d60

// @f4 0x140aa1360
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140aa1370 {
// src: PC_PDB_2019 0x140aa1370
// void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::Clear(bool abFreeMemory) (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its
// small array) and, when asked, frees the scrap storage.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>::Clear(
    bool abFreeMemory);
}   // namespace f4m_140aa1370

// @f4 0x140aa1b50
// BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140aa1b60 {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* allocator;
    void* data;
    unsigned capacity;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<8>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSInventoryItem {
public:
    class Stack;
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > StackEntry;

template<>
// src: PC_PDB_2019 0x140aa1b60
void BSTArray<StackEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    StackEntry* next = static_cast<StackEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~StackEntry();
}
}   // namespace f4m_140aa1b60
