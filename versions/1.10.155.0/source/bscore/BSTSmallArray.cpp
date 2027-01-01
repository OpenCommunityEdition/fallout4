#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <string.h>
#include <new>
#include <random>
#include <utility>

// @f4 0x141b11990
// BSTSmallArrayHeapAllocatorCore::Allocate   bstsmallarray.cpp:22
namespace f4m_141b119a0 {
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        void* pHeapBuffer;
        char cInternalBuffer[8];
    } Buffer;
};

// src: PC_PDB_2019 0x141b119a0
bool BSTSmallArrayHeapAllocatorCore::Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    bool bResult = true;
    if (auiMinNewSize * auiElemSize <= auiActualInternalBufferSize)
    {
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
    }
    else
    {
        unsigned int uiNewSize = (16 + auiElemSize - 1) / auiElemSize;
        if (auiMinNewSize > uiNewSize)
            uiNewSize = auiMinNewSize;
        const unsigned int uiBytes = uiNewSize * auiElemSize;
        void* pBuffer = MemoryManager::Instance().Allocate(uiBytes, 0, false);
        Buffer.pHeapBuffer = pBuffer;
        if (pBuffer)
        {
            uiAllocSize = uiNewSize;
            uiUsingInternalBuffer = 0;
        }
        else
        {
            bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_141b119a0

// @f4 0x141b11a50
// BSTSmallArrayHeapAllocatorCore::Reallocate   bstsmallarray.cpp:69
namespace f4m_141b11a60 {
void ourFree(void* memory);

// src: PC_PDB_2019 (BSCore/BSTSmallArray.cpp)
class BSTSmallArrayHeapAllocatorCore
{
public:
    bool Allocate(unsigned int auiMinNewSizeInItems, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);
    bool Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize);

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char cInternal[8];
        void* pExternal;
    } Buffer;
};

// src: PC_PDB_2019 0x141b11a60
bool BSTSmallArrayHeapAllocatorCore::Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize, unsigned int auiActualInternalBufferSize)
{
    if (!uiAllocSize)
        return Allocate(auiMinNewSizeInItems, auiElemSize, auiActualInternalBufferSize);

    char* pOldBuffer = reinterpret_cast<char*>(&Buffer);
    if (!uiUsingInternalBuffer)
        pOldBuffer = static_cast<char*>(Buffer.pExternal);

    char* pNewBuffer;
    if (auiMinNewSizeInItems * auiElemSize <= auiActualInternalBufferSize)
    {
        pNewBuffer = reinterpret_cast<char*>(&Buffer);
        uiAllocSize = auiActualInternalBufferSize / auiElemSize;
        uiUsingInternalBuffer = 1;
    }
    else
    {
        unsigned int uiNewSize = (auiElemSize + 15) / auiElemSize;
        unsigned int uiMinSize = auiMinNewSizeInItems > uiNewSize ? auiMinNewSizeInItems : uiNewSize;
        uiNewSize = uiMinSize > uiAllocSize * 2 ? uiMinSize : uiAllocSize * 2;
        pNewBuffer = static_cast<char*>(MemoryManager::Instance().Allocate(uiNewSize * auiElemSize, 0, false));
        if (!pNewBuffer)
            return false;
        uiAllocSize = uiNewSize;
        uiUsingInternalBuffer = 0;
    }

    if (auiFrontCopyCount && pOldBuffer != pNewBuffer)
    {
        unsigned int uiFrontBytes = auiElemSize * auiFrontCopyCount;
        memmove_s(pNewBuffer, uiFrontBytes, pOldBuffer, uiFrontBytes);
    }
    if (auiBackCopyCount && (pOldBuffer != pNewBuffer || auiShiftCount))
    {
        unsigned int uiBackBytes = auiElemSize * auiBackCopyCount;
        memmove_s(pNewBuffer + auiElemSize * (auiFrontCopyCount + auiShiftCount), uiBackBytes,
                  pOldBuffer + auiElemSize * auiFrontCopyCount, uiBackBytes);
    }

    // Q14: split the external-pointer update across both free/no-free paths with explicit returns
    char* pInternalBuffer = reinterpret_cast<char*>(&Buffer);
    if (pOldBuffer != pInternalBuffer)
    {
        ourFree(pOldBuffer);
        if (pNewBuffer != pInternalBuffer)
        {
            Buffer.pExternal = pNewBuffer;
            return true;
        }
        return true;
    }
    else if (pNewBuffer != pInternalBuffer)
    {
        Buffer.pExternal = pNewBuffer;
        return true;
    }
    return true;
}
}   // namespace f4m_141b11a60

// @f4 0x141b11bd0
// BSTSmallArrayHeapAllocatorCore::Deallocate   bstsmallarray.cpp:157
namespace f4m_141b11be0 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* apThis)
{
	if (!(apThis->u0 & 0x80000000))
	{
	unsigned __int64 v0 = apThis->u8;
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0x80000000;
	return;
	}
	apThis->u0 = 0x80000000;
}
}   // namespace f4m_141b11be0

// @f4 0x141b11c40
// BSTSmallArrayHeapAllocatorCore::Adopt   bstsmallarray.cpp:176
namespace f4m_141b11c50 {
struct InlineBuffer;

void ourFree_f(void* data);
void BSTSmallArrayHeapAllocatorCore_Reallocate(InlineBuffer* buffer, uint32_t count, size_t size, uint32_t alignment,
                   uint32_t options, uint32_t stride, uint32_t inlineCapacity);
void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineBuffer* buffer);

struct InlineBuffer
{
    static const uint32_t usingInlineStorage = 0x80000000u;

    uint32_t capacityAndFlags;
    union
    {
        void* allocation;
        uint64_t inlineStorage;
    };

    void* Data() { return (capacityAndFlags & usingInlineStorage) ? &inlineStorage : allocation; }

    void BSTSmallArrayHeapAllocatorCore_Adopt(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity);
};

void InlineBuffer::BSTSmallArrayHeapAllocatorCore_Adopt(InlineBuffer& source, uint32_t count, uint32_t stride, uint32_t inlineCapacity)
{
    if (!(source.capacityAndFlags & usingInlineStorage) && count * stride > inlineCapacity)
    {
        if (!(capacityAndFlags & usingInlineStorage))
            ourFree_f(allocation);
        capacityAndFlags = source.capacityAndFlags & ~usingInlineStorage;
        allocation = source.allocation;
        source.capacityAndFlags = usingInlineStorage;
    }
    else
    {
        BSTSmallArrayHeapAllocatorCore_Reallocate(this, count, 0, 0, 0, stride, inlineCapacity);
        memcpy(Data(), source.Data(), count * stride);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&source);
    }
}
}   // namespace f4m_141b11c50

// @f4 0x141b123a0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::ConstructItems<float const &>   bstarray.inl:1352
namespace f4m_141b123b0 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() {
        if (capacity & 0x80000000u)
            return storage.local;
        return storage.heap;
    }
};
template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x141b123b0
void BSTArray<float, BSTSmallArrayHeapAllocator<12> >::ConstructItems<const float&>(
    unsigned aiStartIndex, unsigned aiCount, const float& aP0) {
    float* next = static_cast<float*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) float(aP0);
}
}   // namespace f4m_141b123b0

// @f4 0x141b12440
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::BSTArray<float,BSTSmallArrayHeapAllocator<12> >   bstarray.inl:43
namespace f4m_141b12450 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_141b12450

// @f4 0x141b12490
// BSTSmallArray<float,3>::BSTSmallArray<float,3>   bstsmallarray.inl:129
namespace f4m_141b124a0 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_141b124a0

// @f4 0x141b124d0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::~BSTArray<float,BSTSmallArrayHeapAllocator<12> >   bstarray.inl:155
namespace f4m_141b124e0 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b124e0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141b124e0 {
    void BSTArray_dtor();

    SmallArrayAllocator_141b124e0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b124e0::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141b124e0

// @f4 0x141b12520
// BSTSmallArray<float,3>::~BSTSmallArray<float,3>
namespace f4m_141b12530 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b12530 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141b12530 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_141b12530 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b12530::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_141b12530

// @f4 0x141b12580
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> >::`scalar deleting destructor'
namespace f4m_141b12590 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b12590

// @f4 0x141b125d0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::Add   bstarray.inl:602
namespace f4m_141b125e0 {
// BSTArray_Add: BSTSmallArray<uint32_t, 3>::push_back: makes room for one more element
// (inline buffer or heap block) and copies the value in. Returns the new index.

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t Capacity() const { return capacityAndFlag & 0x7fffffff; }
    void* Buffer() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(storage.local) : storage.heap; }

    uint32_t capacityAndFlag;
    unsigned char pad04[0x4];
    union
    {
        void* heap;
        unsigned char local[N];
    } storage;
};

struct SmallUIntArray
{
    uint32_t BSTArray_Add(const uint32_t& a_value);

    BSTSmallArrayHeapAllocator<12> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::BSTArray_Add(const uint32_t& a_value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.Capacity(), sizeof(uint32_t));
    new (static_cast<uint32_t*>(allocator.Buffer()) + index) uint32_t(a_value);
    return index;
}
}   // namespace f4m_141b125e0

// @f4 0x141b12640
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::AddN   bstarray.inl:714
namespace f4m_141b12650 {
// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    void* data;
    uint32_t localTail;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTSmallArray of 4-byte items with 12 bytes of inline storage.
class BSTSmallArrayU32 : public BSTSmallArrayHeapAllocator<12>, public BSTArrayBase {
public:
    uint32_t Append(const uint32_t* items, uint32_t count);
};

void BSTArray_ConstructItems(BSTSmallArrayU32* array, uint32_t index, uint32_t count, const uint32_t* items);

// Reasoned name: grows the array by count items, copies them in at the end and returns the index of the first one,
// or -1 if the block could not grow.
uint32_t BSTSmallArrayU32::Append(const uint32_t* items, uint32_t count)
{
    uint32_t index = size;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, capacity & 0x7FFFFFFF, index + count, sizeof(uint32_t)))
        return (uint32_t)-1;
    BSTArray_ConstructItems(this, size, count, items);
    size += count;
    return index;
}
}   // namespace f4m_141b12650

// @f4 0x141b126e0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::AddUninitialized   bstarray.inl:731
namespace f4m_141b126f0 {
extern const void* const DAT_142e0ad38[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4_141b126f0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142e0ad38, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x18)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_141b126f0

// @f4 0x141b12720
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> >::Allocate   bstarray.h:838
namespace f4m_141b12730 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 12); }
}   // namespace f4m_141b12730

// @f4 0x141b12730
// BSTSmallArrayHeapAllocator<12>::Allocate   bstsmallarray.inl:36
namespace f4m_141b12740 {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xc);
}
}   // namespace f4m_141b12740

// @f4 0x141b12740
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::Clear   bstarray.inl:1188
namespace f4m_141b12750 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b12750 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_141b12750 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_141b12750 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b12750::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141b12750

// @f4 0x141b12780
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> >::Deallocate   bstarray.h:847
namespace f4m_141b12790 {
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
}   // namespace f4m_141b12790

// @f4 0x141b12790
// BSTSmallArrayHeapAllocator<12>::Deallocate   bstsmallarray.inl:59
namespace f4m_141b127a0 {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace f4m_141b127a0

// @f4 0x141b127a0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::DestructItems   bstarray.inl:1452
namespace f4m_141b127b0 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_141b127b0

// @f4 0x141b127b0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::Insert   bstarray.inl:763
namespace f4m_141b127c0 {
// BSTArrayBase::InsertUninitialized (not declared in BSTArray.h yet).
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData,
                   uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// Inline storage of N bytes; the high bit of the capacity word says the elements are in the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacityAndFlag & 0x80000000) ? static_cast<void*>(Local) : pHeap; }
    uint32_t GetCapacity() const { return uiCapacityAndFlag & 0x7FFFFFFF; }

    uint32_t uiCapacityAndFlag;
    union {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(unsigned int aiIndex, T&& amValue);

private:
    bool InsertUninitialized(unsigned int aiIndex)
    {
        return BSTArrayBase_InsertUninitialized(reinterpret_cast<BSTArrayBase*>(&this->size), BSTArrayAllocatorFunctor<Allocator>(this),
                             this->GetBuffer(), this->GetCapacity(), aiIndex, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141b127c0
template <>
bool BSTArray<float, BSTSmallArrayHeapAllocator<12> >::Insert(unsigned int aiIndex, float&& amValue)
{
    const bool bInserted = InsertUninitialized(aiIndex);
    if (bInserted)
        new (&static_cast<float*>(GetBuffer())[aiIndex]) float(std::move(amValue));
    return bInserted;
}
}   // namespace f4m_141b127c0

// @f4 0x141b12850
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::InsertUninitialized   bstarray.inl:1024
namespace f4m_141b12860 {
// Grows the array at self + 0x18 by one item.  src: traced callee
extern "C" void BSTArrayBase_InsertUninitialized(void* base, void* functor, void* data, uint32_t size, uint32_t a2, uint32_t itemSize);

// The small-buffer allocator; only its address is used here.  src: RTTI (template argument $0M = 12)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* m_pData;
};

// Appends one item to the small array.  src: reasoned name
void BSTArray_InsertUninitialized(char* self, uint32_t a2)
{
    uint32_t flags = *(uint32_t*)self;
    uint32_t size = flags & 0x7fffffffu;
    void* data = (flags & 0x80000000u) ? self + 8 : *(void**)(self + 8);

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor((BSTSmallArrayHeapAllocator<12>*)self);

    BSTArrayBase_InsertUninitialized(self + 0x18, &functor, data, size, a2, 4);
}
}   // namespace f4m_141b12860

// @f4 0x141b128a0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::MoveItems   bstarray.inl:1478
namespace f4m_141b128b0 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        float Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    char pad[0x8];
    BSTArrayBase Base;
};

// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::MoveItems  // src: PDB 1.10.155
void BSTArray_MoveItems(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    pThis->Base.MoveItems(pBuffer, aiDestIndex, aiSrcIndex, aiCount, 4u);
}
}   // namespace f4m_141b128b0

// @f4 0x141b12940
// BSTSmallArrayHeapAllocator<12>::Reallocate   bstsmallarray.inl:50
namespace f4m_141b12950 {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
};

// Moves the items into a block with room for minCount (local or on the heap).  src: modding community (Buffout 4 PDB)
template <>
bool BSTSmallArrayHeapAllocator<12>::Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, 12);
}
}   // namespace f4m_141b12950

// @f4 0x141b12970
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::Remove   bstarray.inl:1040
namespace f4m_141b12980 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x4);
    entries->size -= count;
}
}   // namespace f4m_141b12980

// @f4 0x141b129f0
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::RemoveFast   bstarray.inl:1146
namespace f4m_141b12a00 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        float Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    char pad[0x8];
    BSTArrayBase Base;
};

// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::RemoveFast  // src: PDB 1.10.155
void BSTArray_RemoveFast(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace f4m_141b12a00

// @f4 0x141b12a60
// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::SetAllocSize   bstarray.inl:451
namespace f4m_141b12a70 {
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
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<float, BSTSmallArrayHeapAllocator<12>>
struct FloatArraySmall12 : BSTSmallArrayHeapAllocator<12>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void FloatArraySmall12::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(float) */);
}
}   // namespace f4m_141b12a70
