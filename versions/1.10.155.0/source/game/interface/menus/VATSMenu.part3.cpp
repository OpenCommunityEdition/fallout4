#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include <type_traits>
#include "Setting.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <memory>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstring>
#include "NiPointer.h"

// @f4 0x140be2b10
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::BSTArray<float,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:43
namespace f4m_140be2b20 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140be2b20

// @f4 0x140be2fb0
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::BSTArray<bool,BSTSmallArrayHeapAllocator<26> >   bstarray.inl:56
namespace f4m_140be2fc0 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28090[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTArray_ctor_11(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x28));
    out1.f0 = DAT_142d28090;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x28), &out1, arg1, 1);
    return arg0;
}
}   // namespace f4m_140be2fc0

// @f4 0x140be3260
// BSTSmallArray<float,16>::BSTSmallArray<float,16>   bstsmallarray.inl:129
namespace f4m_140be3270 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace f4m_140be3270

// @f4 0x140be3430
// BSTSmallArray<bool,26>::BSTSmallArray<bool,26>   bstsmallarray.inl:141
namespace f4m_140be3440 {
void BSTArrayBase_ctor(char*);
void BSTArrayBase_InitialReserve(char*, void*, uint32_t, uint32_t);
extern char DAT_142d28090[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSmallArray_ctor_7(char* arg0, uint32_t arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    *reinterpret_cast<uint32_t*>(arg0) = 0x80000000;
    BSTArrayBase_ctor((arg0 + 0x28));
    out1.f0 = DAT_142d28090;
    out1.f8 = arg0;
    BSTArrayBase_InitialReserve((arg0 + 0x28), &out1, arg1, 1);
    return arg0;
}
}   // namespace f4m_140be3440

// @f4 0x140be3e80
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::~BSTArray<float,BSTSmallArrayHeapAllocator<64> >   bstarray.inl:155
namespace f4m_140be3e90 {
// Destructor of a small-buffer array: frees its storage when it has any, clears the count, then runs the
// BSTArrayBase destructor. The top bit of the first field selects the inline storage at +8.
// src: reasoned name unknown; kept as the placeholder.

struct SmallArray140be3e90 {
    uint32_t flags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[0x40];
    } storage;
    BSTArrayBase base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray140be3e90* array);   // frees the storage
void BSTArrayBase_dtor(BSTArrayBase* base);           // BSTArrayBase's destructor

void BSTArray_dtor(SmallArray140be3e90* array)
{
    void* data = (array->flags & 0x80000000) ? static_cast<void*>(array->storage.local) : array->storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_140be3e90

// @f4 0x140be3ec0
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_140be3ed0 {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace f4m_140be3ed0

// @f4 0x140be40f0
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::~BSTArray<bool,BSTSmallArrayHeapAllocator<26> >   bstarray.inl:155
namespace f4m_140be4100 {
// BSTArray_dtor_8: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be4100 {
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

struct SmallArray_140be4100 {
    void BSTArray_dtor_8();

    SmallArrayAllocator_140be4100 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be4100::BSTArray_dtor_8()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_140be4100

// @f4 0x140be57b0
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::Add   bstarray.inl:584
namespace f4m_140be57c0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140be57c0 {
    BSTSmallArrayHeapAllocator<0x40> allocator;  // 00
    BSTArrayBase base;                        // 48

    uint32_t BSTArray_Add_11(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140be57c0::BSTArray_Add_11(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140be57c0

// @f4 0x140be5ad0
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::AddUninitialized   bstarray.inl:731
namespace f4m_140be5ae0 {
// BSTArray_AddUninitialized: adds one uninitialised 4-byte element to a small array with 0x40 bytes of inline
// storage and returns its index.

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity() const { return header & 0x7fffffff; }

    uint32_t header;
    unsigned char storage[N];
    unsigned char pad[0x4];
};

struct SmallUIntArray
{
    uint32_t BSTArray_AddUninitialized();

    BSTSmallArrayHeapAllocator<0x40> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::BSTArray_AddUninitialized()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40> > functor(&allocator);
    return base.AddUninitialized(functor, allocator.capacity(), sizeof(uint32_t));
}
}   // namespace f4m_140be5ae0

// @f4 0x140be5cc0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> >::Allocate   bstarray.h:838
namespace f4m_140be5cd0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 26); }
}   // namespace f4m_140be5cd0

// @f4 0x140be5cd0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896> >::Allocate   bstarray.h:838
namespace f4m_140be5ce0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_2(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 896); }
}   // namespace f4m_140be5ce0

// @f4 0x140be5ce0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168> >::Allocate   bstarray.h:838
namespace f4m_140be5cf0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_3(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 168); }
}   // namespace f4m_140be5cf0

// @f4 0x140be5cf0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >::Allocate   bstarray.h:838
namespace f4m_140be5d00 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate_4(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 2944); }
}   // namespace f4m_140be5d00

// @f4 0x140be5d00
// BSTSmallArrayHeapAllocator<26>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d10 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x1a);
}
}   // namespace f4m_140be5d10

// @f4 0x140be5d10
// BSTSmallArrayHeapAllocator<896>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d20 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_2(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0x380);
}
}   // namespace f4m_140be5d20

// @f4 0x140be5d20
// BSTSmallArrayHeapAllocator<168>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d30 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_3(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xa8);
}
}   // namespace f4m_140be5d30

// @f4 0x140be5d30
// BSTSmallArrayHeapAllocator<2944>::Allocate   bstsmallarray.inl:36
namespace f4m_140be5d40 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate_4(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xb80);
}
}   // namespace f4m_140be5d40

// @f4 0x140be5e70
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::Clear   bstarray.inl:1188
namespace f4m_140be5e80 {
// BSTArray_Clear_3: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be5e80 {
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
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
};

struct SmallArray_140be5e80 {
    void BSTArray_Clear_3(bool a_freeMemory);

    SmallArrayAllocator_140be5e80 allocator;  // 00
    BSTArrayBase              base;       // 48
};

void SmallArray_140be5e80::BSTArray_Clear_3(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140be5e80

// @f4 0x140be5eb0
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140be5ec0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_4(bool enable);
};

void NiCamera::BSTArray_Clear_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140be5ec0

// @f4 0x140be6210
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::Clear   bstarray.inl:1188
namespace f4m_140be6220 {
// BSTArray_Clear_6: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140be6220 {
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

struct SmallArray_140be6220 {
    void BSTArray_Clear_6(bool a_freeMemory);

    SmallArrayAllocator_140be6220 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140be6220::BSTArray_Clear_6(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140be6220

// @f4 0x140be63a0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> >::Deallocate   bstarray.h:847
namespace f4m_140be63b0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63b0

// @f4 0x140be63b0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<896> >::Deallocate   bstarray.h:847
namespace f4m_140be63c0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate_2();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate_2()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63c0

// @f4 0x140be63c0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<168> >::Deallocate   bstarray.h:847
namespace f4m_140be63d0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate_3();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate_3()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63d0

// @f4 0x140be63d0
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<2944> >::Deallocate   bstarray.h:847
namespace f4m_140be63e0 {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_Deallocate_4();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_Deallocate_4()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace f4m_140be63e0

// @f4 0x140be63e0
// BSTSmallArrayHeapAllocator<26>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be63f0 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be63f0

// @f4 0x140be63f0
// BSTSmallArrayHeapAllocator<896>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be6400 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate_2(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be6400

// @f4 0x140be6400
// BSTSmallArrayHeapAllocator<168>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be6410 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate_3(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be6410

// @f4 0x140be6410
// BSTSmallArrayHeapAllocator<2944>::Deallocate   bstsmallarray.inl:59
namespace f4m_140be6420 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate_4(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_140be6420

// @f4 0x140be6420
// BSTArray<float,BSTSmallArrayHeapAllocator<64> >::DestructItems   bstarray.inl:1452
namespace f4m_140be6430 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_3()
{
}
}   // namespace f4m_140be6430

// @f4 0x140be6430
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140be6440 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_4()
{
}
}   // namespace f4m_140be6440

// @f4 0x140be6880
// BSTArray<BSTTuple<float,bool>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140be6890 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140be6890 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140be6890::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140be6890

// @f4 0x140be6a00
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::InitialReserve   bstarray.inl:1486
namespace f4m_140be6a10 {
// A heap block with room for N bytes of inline storage.  src: RTTI (class key and template argument)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    union {
        void* heap;
        char local[N];
    } storage;
};

// A byte array with 26 bytes of inline storage.
struct BSTSmallByteArray : BSTSmallArrayHeapAllocator<26> {
    BSTArrayBase base;
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize);

// src: reasoned name (grows the small byte array to hold at least capacity items)
void BSTSmallByteArray_Reserve(BSTSmallByteArray* array, uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<26> > functor(array);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 1);
}
}   // namespace f4m_140be6a10

// @f4 0x140be8800
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<8> >::SetSize   bstarray.inl:380
namespace f4m_140be8810 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<uint, BSTSmallArrayHeapAllocator<8>>
struct UintArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall8::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140be8810

// @f4 0x140be89d0
// BSTArray<bool,BSTSmallArrayHeapAllocator<26> >::SetSize   bstarray.inl:380
namespace f4m_140be89e0 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<bool, BSTSmallArrayHeapAllocator<26>>
struct BoolArraySmall26 : BSTSmallArrayHeapAllocator<26>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BoolArraySmall26::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 1  /* sizeof(bool) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 1  /* sizeof(bool) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140be89e0
