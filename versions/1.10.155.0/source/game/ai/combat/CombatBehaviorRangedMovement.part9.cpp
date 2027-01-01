#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <cstdint>
#include "ActorState.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x141190e00
// CombatBehaviorStack::Allocate<CombatBehaviorChangeResourcePriority,BSFixedString,enum CombatBehaviorResource::PRIORITY>   combatbehaviorstack.inl:99
namespace f4m_141190e10 {
// Appends a 16-byte record to the byte buffer: makes room (CombatBehaviorStack_CheckBuffer), returns a reference (buffer, offset) to
// the new record and constructs it in place from `source` and `value` (CombatBehaviorChangeResourcePriority_ctor, skipped for a null address
// like a placement new). Real names unknown.

struct Source141190e10;

struct Record141190e10
{
    void CombatBehaviorChangeResourcePriority_ctor(Source141190e10* source, uint32_t value);   // constructor

    char data[0x10];
};

struct ByteBuffer141190e10;

struct RecordRef141190e10
{
    ByteBuffer141190e10* buffer;   // 00
    uint32_t offset;               // 08
};

struct ByteBuffer141190e10
{
    RecordRef141190e10 Append(Source141190e10* source, const uint32_t& value);
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // reserves `size` bytes

    char* data;         // 00
    uint32_t unk08;     // 08
    uint32_t size;      // 0c
};

RecordRef141190e10 ByteBuffer141190e10::Append(Source141190e10* source, const uint32_t& value)
{
    uint32_t newSize = size + sizeof(Record141190e10);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordRef141190e10 ref;
    ref.buffer = this;
    ref.offset = size;
    size = newSize;
    Record141190e10* record = (Record141190e10*)(data + ref.offset);
    if (record)
        record->CombatBehaviorChangeResourcePriority_ctor(source, value);
    return ref;
}
}   // namespace f4m_141190e10

// @f4 0x1411916e0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::ConstructItems<NiPoint3 const &>   bstarray.inl:1352
namespace f4m_1411916f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1411916f0
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_1411916f0

// @f4 0x141191e30
// CombatBehaviorStack::Deallocate<CombatBehaviorChangeResourcePriority>   combatbehaviorstack.inl:138
namespace f4m_141191e40 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_3(PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}
}   // namespace f4m_141191e40

// @f4 0x141192470
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarray.inl:43
namespace f4m_141192480 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* BSTArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_141192480

// @f4 0x1411924a0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:43
namespace f4m_1411924b0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* BSTArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x68);
    return self;
}
}   // namespace f4m_1411924b0

// @f4 0x141192500
// BSTSmallArray<BSTTuple<NiPoint3,float>,5>::BSTSmallArray<BSTTuple<NiPoint3,float>,5>   bstsmallarray.inl:129
namespace f4m_141192510 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* BSTSmallArray_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace f4m_141192510

// @f4 0x141192530
// BSTSmallArray<NiPoint3,8>::BSTSmallArray<NiPoint3,8>   bstsmallarray.inl:129
namespace f4m_141192540 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* BSTSmallArray_ctor_2(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x68);
    return self;
}
}   // namespace f4m_141192540

// @f4 0x141192c20
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::~BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >   bstarray.inl:155
namespace f4m_141192c30 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141192c30 {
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
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141192c30 {
    void BSTArray_dtor();

    SmallArrayAllocator_141192c30 allocator;  // 00
    BSTArrayBase              base;       // 58
};

void SmallArray_141192c30::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141192c30

// @f4 0x141192c60
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::~BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >   bstarray.inl:155
namespace f4m_141192c70 {
// The count and storage core of a small-array allocator with an inline buffer.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        NiPoint3 InternalBuffer[8];
        void* pExternal;
    } Buffer;
};

// A small array: the allocator followed by the element count.  src: PDB 1.10.155
struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    BSTArrayBase Base;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* pCore);
void BSTArrayBase_dtor(BSTArrayBase* pBase);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >  // src: PDB 1.10.155
void BSTArray_dtor_2(BSTSmallArrayExtendedBuffer* pThis)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer)
        pBuffer = pThis->Core.Buffer.InternalBuffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&pThis->Core);
        pThis->Base.size = 0;
    }
    BSTArrayBase_dtor(&pThis->Base);
}
}   // namespace f4m_141192c70

// @f4 0x141193980
// CombatBehaviorChangeResourcePriority::`scalar deleting destructor'
namespace f4m_141193990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CombatBehaviorChangeResourcePriority_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141193990

// @f4 0x141193de0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::Add   bstarray.inl:584
namespace f4m_141193df0 {
struct Functor_141193df0 {
    void* m_o0;
    void* m_o8;
};

struct Elem_141193df0 {
    uint32_t m_o0;
    uint32_t m_o4;
    uint32_t m_o8;
};

struct Obj_141193df0 {
    uint32_t m_o0;
    uint8_t m_o4[0x4];
    Elem_141193df0* m_o8;
    uint8_t m_o10[0x58];
    uint8_t m_o68;
};

extern void* DAT_142d08be0;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSTArray_Add_2(Obj_141193df0* arg1, Elem_141193df0* arg2) {
    Functor_141193df0 functor;
    functor.m_o0 = &DAT_142d08be0;
    functor.m_o8 = arg1;
    uint32_t idx = BSTArrayBase_AddUninitialized(&arg1->m_o68, &functor, arg1->m_o0 & 0x7FFFFFFF, 0xc);
    if (idx != 0xFFFFFFFF) {
        Elem_141193df0* base = (arg1->m_o0 & 0x80000000)
            ? reinterpret_cast<Elem_141193df0*>(&arg1->m_o8)
            : arg1->m_o8;
        Elem_141193df0* dst = &base[idx];
        if (dst) {
            dst->m_o0 = arg2->m_o0;
            dst->m_o4 = arg2->m_o4;
            dst->m_o8 = arg2->m_o8;
        }
    }
    return idx;
}
}   // namespace f4m_141193df0

// @f4 0x141193eb0
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::AddUninitialized   bstarray.inl:731
namespace f4m_141193ec0 {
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
class Array : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace f4m_141193ec0

// @f4 0x141193f40
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::Clear   bstarray.inl:1188
namespace f4m_141193f50 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

class SmallArray_141193f50 : public BSTSmallArrayHeapAllocator<0x50>
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();       // allocator Deallocate
    void BSTArray_Clear(bool freeMemory);

    BSTArrayBase base;          // 0x58
};

// Empties the array, optionally freeing its heap block.
void SmallArray_141193f50::BSTArray_Clear(bool freeMemory)
{
    if (GetData())
    {
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_141193f50

// @f4 0x141193f80
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::Clear   bstarray.inl:1188
namespace f4m_141193f90 {
// BSTArray_Clear_2: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141193f90 {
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
};

struct SmallArray_141193f90 {
    void BSTArray_Clear_2(bool a_freeMemory);

    SmallArrayAllocator_141193f90 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_141193f90::BSTArray_Clear_2(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141193f90

// @f4 0x141193ff0
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::DestructItems   bstarray.inl:1452
namespace f4m_141194000 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141194000

// @f4 0x141194000
// BSTArray<NiPoint3,BSTSmallArrayHeapAllocator<96> >::DestructItems   bstarray.inl:1452
namespace f4m_141194010 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_2()
{
}
}   // namespace f4m_141194010

// @f4 0x141195b90
// BSTArray<BSTTuple<NiPoint3,float>,BSTSmallArrayHeapAllocator<80> >::Swap   bstarray.inl:1300
namespace f4m_141195ba0 {
// 16-byte element of the small array.
struct PairEntry {
    void* first;
    void* second;
};

void BSTArrayInternal_SwapElements(void* a, void* b, void* temp, uint32_t size);

// Small array whose first element lives inline while bit 31 of capacity is set.
struct SmallPairArray {
    uint32_t capacity;   // 0x00
    uint32_t pad04;
    union {
        PairEntry* heap;
        PairEntry local[1];
    };   // 0x08

    uint32_t IsLocal() const { return capacity >> 31; }
    PairEntry* GetData() { return IsLocal() ? local : heap; }

    void BSTArray_Swap(uint32_t a, uint32_t b);
};

// Swaps two elements through a temporary.
void SmallPairArray::BSTArray_Swap(uint32_t a, uint32_t b)
{
    PairEntry temp;
    BSTArrayInternal_SwapElements(&GetData()[a], &GetData()[b], &temp, sizeof(PairEntry));
}
}   // namespace f4m_141195ba0

// @f4 0x141195be0
// BSTArrayInternal::SwapItems<BSTTuple<NiPoint3,float>,16>::Swap   bstarray.inl:1231
namespace f4m_141195bf0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_141195bf0
