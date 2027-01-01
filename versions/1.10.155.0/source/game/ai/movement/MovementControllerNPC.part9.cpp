#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "Actor.h"
#include <type_traits>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x140f2b990
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::ConstructItems<OptWarpToMessage const &>   bstarray.inl:1352
namespace f4m_140f2b9a0 {
// Stand-in for the element's leading member; its copy constructor is BSPathingLocation_ctor.
class Block_FUN_142488de0
{
public:
    Block_FUN_142488de0(const Block_FUN_142488de0& other) throw();

    char data[0x30];
};

struct Quad_140f2b9a0
{
    uint32_t a, b, c, d;
    Quad_140f2b9a0(const Quad_140f2b9a0& o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
};

struct Element_140f2b9a0
{
    Block_FUN_142488de0 block;   // 0x00
    Quad_140f2b9a0 extra;        // 0x30
};

struct ElementArray_140f2b9a0
{
    void* allocator;             // 0x00
    Element_140f2b9a0* data;     // 0x08
};

template <class T>
inline void ConstructCopies_140f2b9a0(T* items, uint32_t count, const T& value)
{
    if (count)
    {
        uint64_t n = count;
        do
        {
            new (items) T(value);
            ++items;
        } while (--n);
    }
}

// Copy-constructs count elements from the value, starting at the index.
void BSTArray_ConstructItems(ElementArray_140f2b9a0* array, uint32_t index, uint32_t count, const Element_140f2b9a0* value)
{
    ConstructCopies_140f2b9a0(&array->data[index], count, *value);
}
}   // namespace f4m_140f2b9a0

// @f4 0x140f2ca20
// BSScrapArray<OptWarpToMessage>::BSScrapArray<OptWarpToMessage>   bsscraparray.inl:23
namespace f4m_140f2ca30 {
struct InitializedOwner140f2ca30 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140f2ca30* BSScrapArray_ctor(InitializedOwner140f2ca30* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140f2ca30

// @f4 0x140f2ca80
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::BSTArray<OptWarpToMessage,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140f2ca90 {
struct InitializedOwner140f2ca90 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner140f2ca90* BSTArray_ctor(InitializedOwner140f2ca90* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_140f2ca90

// @f4 0x140f2cab0
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140f2cac0 {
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
}   // namespace f4m_140f2cac0

// @f4 0x140f2d150
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::~BSTArray<OptWarpToMessage,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140f2d160 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor_2(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace f4m_140f2d160

// @f4 0x140f2d1b0
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::~BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140f2d1c0 {
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_3(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140f2d1c0

// @f4 0x140f2e520
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_140f2e530 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSPathingLocation_ctor(void* a1, const void* a2);

struct Functor_140f2e530 {
    void* m_o0;
    void* m_o8;
};

struct Elem_140f2e530 {
    uint8_t m_o0[0x30];
    uint32_t m_o30;
    uint32_t m_o34;
    uint32_t m_o38;
    uint32_t m_o3c;
};

struct Array_140f2e530 {
    void* m_o0;
    Elem_140f2e530* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t BSTArray_Add_4(Array_140f2e530* a1, const Elem_140f2e530* a2) {
    Functor_140f2e530 functor;
    functor.m_o0 = &DAT_142c49db8;
    functor.m_o8 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized(&a1->m_o18, &functor, a1->m_o10, 0x40);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != 0xffffffff) {
        Elem_140f2e530* elem = a1->m_o8 + idx;
        if (elem) {
            BSPathingLocation_ctor(elem, a2);
            elem->m_o30 = a2->m_o30;
            elem->m_o34 = a2->m_o34;
            elem->m_o38 = a2->m_o38;
            elem->m_o3c = a2->m_o3c;
        }
    }
    return idx;
}
}   // namespace f4m_140f2e530

// @f4 0x140f2e720
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f2e730 {
struct OptWarpToMessage;  // OptWarpToMessage
class ScrapHeap;

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>
struct OptWarpToMessageArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OptWarpToMessageArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(OptWarpToMessage) */);
}
}   // namespace f4m_140f2e730

// @f4 0x140f2e760
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f2e770 {
struct OptWarpToMessage;  // OptWarpToMessage

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>
struct OptWarpToMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OptWarpToMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(OptWarpToMessage) */);
}
}   // namespace f4m_140f2e770

// @f4 0x140f2e820
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f2e830 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140f2e830

// @f4 0x140f2e890
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140f2e8a0 {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140f2e8a0

// @f4 0x140f2ee40
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f2ee50 {
// OptWarpToMessage (64 bytes)
struct OptWarpToMessage {
    // OptWarpToMessage::~OptWarpToMessage  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>
struct OptWarpToMessageArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void OptWarpToMessageArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    OptWarpToMessage* item = &static_cast<OptWarpToMessage*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace f4m_140f2ee50

// @f4 0x140f2ee80
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140f2ee90 {
// OptWarpToMessage (64 bytes)
struct OptWarpToMessage {
    // OptWarpToMessage::~OptWarpToMessage  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[64];
};

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>
struct OptWarpToMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void OptWarpToMessageArray::DestructItems(uint32_t start, uint32_t count)
{
    OptWarpToMessage* item = &static_cast<OptWarpToMessage*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace f4m_140f2ee90

// @f4 0x140f2f4d0
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140f2f4e0 {
// BSScrapArrayAllocator  // src: PDB 1.10.155
class ScrapHeap;
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct OptWarpToMessageArrayFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142c49db8[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, OptWarpToMessageArrayFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct OptWarpToMessageArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::InitialReserve  // src: PDB 1.10.155
bool BSTArray_InitialReserve(OptWarpToMessageArray* this_, unsigned int aiReserveSize)
{
    OptWarpToMessageArrayFunctor functor;
    functor.__vftable = (const void*)DAT_142c49db8;
    functor.pAllocator = &this_->allocator;
    return BSTArrayBase_InitialReserve(&this_->base, &functor, aiReserveSize, 0x40u);
}
}   // namespace f4m_140f2f4e0

// @f4 0x140f2f5f0
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140f2f600 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace f4m_140f2f600

// @f4 0x140f30150
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140f30160 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 64);
}
}   // namespace f4m_140f30160

// @f4 0x140f301d0
// BSTArray<OptWarpToMessage,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f301e0 {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_3(void*, uint32_t, uint32_t);
void __fastcall BSPathingLocation_dtor(void*);
}

struct ArrElem {
    uint8_t data[0x40];
    __forceinline ~ArrElem() {
        BSPathingLocation_dtor(this);
    }
};

struct ArrAlloc {
    void* scrapHeap;
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140f301e0
    bool BSTArray_SetSize_4(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize_4(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_3(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140f301e0

// @f4 0x140f302c0
// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140f302d0 {
// A location on the navmesh, 48 bytes with an out-of-line destructor (size and destructor from the
// PDB class facts; its fields are left opaque here because their types are not in the shared headers).
// src: PC_PDB_2019 0x1424891c0
class BSPathingLocation {
public:
	~BSPathingLocation();

private:
	uint64_t pData[6];
};

// A queued warp request: a pathing location, a point and a value, matching the parameter types of its
// Add and ConstructItems overloads (member order, names and the 64-byte size are inferred).
struct OptWarpToMessage {
	BSPathingLocation Location;
	NiPoint3 Point;
	uint32_t uiValue;
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x140f302d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> OptWarpToMessageArray;

// BSTArray<OptWarpToMessage,BSTArrayHeapAllocator>::DestructItems (a private member in the PDB): the
// shared symbol map binds its address under a different class name, so it is called by placeholder
// as a free function taking the array.
void BSTArray_DestructItems_4(OptWarpToMessageArray* apArray, uint32_t aiStartIndex, uint32_t aiCount);

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x140f302d0
template <>
bool OptWarpToMessageArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		OptWarpToMessage* pItems = static_cast<OptWarpToMessage*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~OptWarpToMessage();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(OptWarpToMessage));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(OptWarpToMessage));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		BSTArray_DestructItems_4(this, aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace f4m_140f302d0
