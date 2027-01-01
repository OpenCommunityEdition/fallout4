#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <atomic>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPathingLocation.h"
#include <float.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <math.h>
#include "TESForm.h"
#include <new>
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x141014400
// BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >::Add<unsigned char,float>   bstarray.inl:641
namespace f4m_141014410 {
// src: PC_PDB_2019 0x141014410

template <class T, class U>
struct BSTTuple
{
    BSTTuple(T aFirst, U aSecond) : first(aFirst), second(aSecond) {}

    T first;
    U second;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;    // 0x00
    uint32_t local : 1;        // 0x00

    union
    {
        void* heap;            // 0x08
        char stack[N];         // 0x08
    };

    uint32_t GetCapacity() const { return capacity; }
    void* GetData() { return local ? stack : heap; }
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U, class V>
    unsigned int Add(U aFirst, V aSecond)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(T));
        if (index != uint32_t(-1))
        {
            T* pEntry = static_cast<T*>(allocator.GetData()) + index;
            if (pEntry)
            {
                new (pEntry) T(aFirst, aSecond);
            }
        }
        return index;
    }

    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x208
};

typedef BSTTuple<unsigned char, float> ByteFloatPair;
typedef BSTArray<ByteFloatPair, BSTSmallArrayHeapAllocator<512>> ByteFloatArray;

template unsigned int ByteFloatArray::Add<unsigned char, float>(unsigned char aFirst, float aSecond);
}   // namespace f4m_141014410

// @f4 0x1410145d0
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::Add<bhkCollisionQueryResultHandle,float>   bstarray.inl:641
namespace f4m_1410145e0 {
struct Key_1410145e0
{
    uint64_t value;
};

struct Item_1410145e0
{
    Key_1410145e0 key;
    float weight;
    uint32_t pad;
};

struct Array_1410145e0 : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // 0x10
};

uint32_t BSTArray_Add_3(Array_1410145e0* array, Key_1410145e0 key, float weight)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Item_1410145e0));
    if (index != 0xffffffff)
    {
        Item_1410145e0* slot = (Item_1410145e0*)array->data + index;
        if (slot)
        {
            slot->key = key;
            slot->weight = weight;
        }
    }
    return index;
}
}   // namespace f4m_1410145e0

// @f4 0x141017d50
// BSTArray<float,BSTSmallArrayHeapAllocator<24> >::BSTArray<float,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:43
namespace f4m_141017d60 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace f4m_141017d60

// @f4 0x141017d80
// BSTArray<float,BSTSmallArrayHeapAllocator<128> >::BSTArray<float,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:43
namespace f4m_141017d90 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x88);
    return apArg1;
}
}   // namespace f4m_141017d90

// @f4 0x141017db0
// BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >::BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >   bstarray.inl:43
namespace f4m_141017dc0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x208);
    return apArg1;
}
}   // namespace f4m_141017dc0

// @f4 0x141017de0
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141017df0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_141017df0

// @f4 0x141018260
// BSTSmallArray<float,32>::BSTSmallArray<float,32>   bstsmallarray.inl:129
namespace f4m_141018270 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_2(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x88);
    return apArg1;
}
}   // namespace f4m_141018270

// @f4 0x141018290
// BSTSmallArray<BSTTuple<unsigned char,float>,64>::BSTSmallArray<BSTTuple<unsigned char,float>,64>   bstsmallarray.inl:129
namespace f4m_1410182a0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_3(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x208);
    return apArg1;
}
}   // namespace f4m_1410182a0

// @f4 0x141018e70
// BSTArray<float,BSTSmallArrayHeapAllocator<24> >::~BSTArray<float,BSTSmallArrayHeapAllocator<24> >   bstarray.inl:155
namespace f4m_141018e80 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141018e80 {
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141018e80 {
    void BSTArray_dtor();

    SmallArrayAllocator_141018e80 allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray_141018e80::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141018e80

// @f4 0x141018eb0
// BSTArray<float,BSTSmallArrayHeapAllocator<128> >::~BSTArray<float,BSTSmallArrayHeapAllocator<128> >   bstarray.inl:155
namespace f4m_141018ec0 {
// BSTArray_dtor_2: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141018ec0 {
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141018ec0 {
    void BSTArray_dtor_2();

    SmallArrayAllocator_141018ec0 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141018ec0::BSTArray_dtor_2()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141018ec0

// @f4 0x141018ef0
// BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >::~BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >   bstarray.inl:155
namespace f4m_141018f00 {
// BSTArray_dtor_3: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141018f00 {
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141018f00 {
    void BSTArray_dtor_3();

    SmallArrayAllocator_141018f00 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_141018f00::BSTArray_dtor_3()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141018f00

// @f4 0x141018f30
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141018f40 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBhkCollisionQueryResultHandleFloatArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141018f40

// @f4 0x14101c320
// BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >::AddUninitialized   bstarray.inl:731
namespace f4m_14101c330 {
struct BSTTupleUcharFloat;  // BSTTuple<uchar,float>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<uchar,float>, BSTSmallArrayHeapAllocator<512>>
struct BSTTupleUcharFloatArraySmall512 : BSTSmallArrayHeapAllocator<512>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUcharFloatArraySmall512::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uchar,float>) */);
}
}   // namespace f4m_14101c330

// @f4 0x14101c360
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14101c370 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBhkCollisionQueryResultHandleFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
}
}   // namespace f4m_14101c370

// @f4 0x14101c9a0
// BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >::Clear   bstarray.inl:1188
namespace f4m_14101c9b0 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14101c9b0 {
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
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
    uint64_t buffer188;  // 188
    uint64_t buffer190;  // 190
    uint64_t buffer198;  // 198
    uint64_t buffer1A0;  // 1A0
    uint64_t buffer1A8;  // 1A8
    uint64_t buffer1B0;  // 1B0
    uint64_t buffer1B8;  // 1B8
    uint64_t buffer1C0;  // 1C0
    uint64_t buffer1C8;  // 1C8
    uint64_t buffer1D0;  // 1D0
    uint64_t buffer1D8;  // 1D8
    uint64_t buffer1E0;  // 1E0
    uint64_t buffer1E8;  // 1E8
    uint64_t buffer1F0;  // 1F0
    uint64_t buffer1F8;  // 1F8
    uint64_t buffer200;  // 200
};

struct SmallArray_14101c9b0 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_14101c9b0 allocator;  // 00
    BSTArrayBase              base;       // 208
};

void SmallArray_14101c9b0::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14101c9b0

// @f4 0x14101c9e0
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14101c9f0 {
struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBhkCollisionQueryResultHandleFloatArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14101c9f0

// @f4 0x14101ddc0
// BSTArray<BSTTuple<unsigned char,float>,BSTSmallArrayHeapAllocator<512> >::DestructItems   bstarray.inl:1452
namespace f4m_14101ddd0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14101ddd0

// @f4 0x14101ddd0
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14101dde0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_14101dde0

// @f4 0x141020630
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_141020640 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141020640

// @f4 0x141021be0
// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_141021bf0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_141021bf0

// @f4 0x142ab7ea0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab7eb0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab7eb0

// @f4 0x142ab7ec0
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142ab7ed0 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142ab7ed0

// @f4 0x142ab7ee0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab7ef0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab7ef0

// @f4 0x142ab7f00
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142ab7f10 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142ab7f10

// @f4 0x142ab7f20
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ab7f30 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142ab7f30
