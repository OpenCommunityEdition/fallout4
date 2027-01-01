#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141506b60
// hkLifoAllocator::hkLifoAllocator   hklifoallocator.cpp:40
namespace f4m_141506b70 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

extern unsigned char DAT_142dbd288[];

Object* hkLifoAllocator_ctor(Object* apArg1, int apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dbd288;
    return apArg1;
}
}   // namespace f4m_141506b70

// @f4 0x141506b80
// hkLifoAllocator::init   hklifoallocator.cpp:46
namespace f4m_141506b90 {
struct Allocator_141506b90
{
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct Range_141506b90
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Object_141506b90
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Result_141506b90
{
    uint64_t unk00;
    Object_141506b90* buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Allocator_141506b90* allocator;
};

void hkLifoAllocator_init(Result_141506b90* result, uint64_t a, uint64_t b, Allocator_141506b90* allocator)
{
    Object_141506b90* buffer = (Object_141506b90*)allocator->unk08(0x28);

    if (buffer != 0)
    {
        buffer->unk00 = 0;
        buffer->unk08 = 0;
        buffer->unk0c = 0x80000000;
        buffer->unk10 = 0;
        buffer->unk18 = 0;
        buffer->unk1c = 0x80000000;
        buffer->unk20 = 0;
    }
    else
    {
        buffer = 0;
    }

    result->unk38 = a;
    result->unk40 = b;
    result->buffer = buffer;
    result->unk18 = 0;
    result->unk20 = 0;
    result->unk28 = 0;
    result->unk30 = 0;
    result->allocator = allocator;
}
}   // namespace f4m_141506b90

// @f4 0x141506c20
// hkLifoAllocator::quit   hklifoallocator.cpp:60
namespace f4m_141506c30 {
// src: PC_PDB_2019 0x141506c30

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate(hkMemoryAllocator& a) {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            a.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct Slab {
    void* m_a;
    void* m_b;
    void* m_c;
};

struct Implementation {
    hkArrayBase<Slab> m_slabs;
    hkArrayBase<void*> m_active;
    void* m_unk20;
};

class hkLifoAllocator {
public:
    void quit(hkMemoryAllocator* const allocators[3]);

    void* m_unk00;
    Implementation* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonCachedSlab;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

void hkLifoAllocator::quit(hkMemoryAllocator* const allocators[3]) {
    if (m_cur) {
        m_internalAllocator->blockFree(*m_impl->m_active.m_data, m_slabSize);
    }
    if (m_cachedEmptySlab) {
        m_internalAllocator->blockFree(m_cachedEmptySlab, m_slabSize);
    }
    Implementation* impl = m_impl;
    impl->m_active.clearAndDeallocate(*m_internalAllocator);
    impl = m_impl;
    impl->m_slabs.clearAndDeallocate(*m_internalAllocator);
    m_internalAllocator->blockFree(m_impl, sizeof(Implementation));
    m_impl = 0;
    if (allocators) {
        hkMemoryAllocator** out = const_cast<hkMemoryAllocator**>(allocators);
        out[0] = m_slabAllocator;
        out[1] = m_largeAllocator;
        out[2] = m_internalAllocator;
    }
}
}   // namespace f4m_141506c30

// @f4 0x141506d30
// hkLifoAllocator::blockAlloc   hklifoallocator.cpp:94
namespace f4m_141506d40 {
class hkLifoAllocator
{
public:
    virtual void* blockAlloc(int numBytesIn);

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506d40
void* hkLifoAllocator::blockAlloc(int numBytesIn)
{
    char* cur = (char*)m_cur;
    int aligned = (numBytesIn + 15) & ~15;
    char* newCur = cur + aligned;
    if (aligned > m_slabSize || newCur > (char*)m_end)
        return allocateFromNewSlab(aligned);
    m_cur = newCur;
    return cur;
}
}   // namespace f4m_141506d40

// @f4 0x141506d70
// hkLifoAllocator::blockFree   hklifoallocator.cpp:99
namespace f4m_141506d80 {
struct Object_141506d80
{
    uint8_t unk00[0x10];
    int32_t size;               
    uint8_t unk14[0x18 - 0x14];
    void* end;                  
    uint8_t unk20[0x28 - 0x20];
    void* unk28;                
};

void hkLifoAllocator_slowBlockFree(Object_141506d80* allocator, void* ptr, uint32_t size);

void hkLifoAllocator_blockFree(Object_141506d80* allocator, void* ptr, uint32_t size)
{
    int32_t alignedSize = (int32_t)((size + 0xF) & 0xFFFFFFF0);

    if ((int32_t)size <= allocator->size)
    {
        if ((char*)ptr + alignedSize == (char*)allocator->end && allocator->unk28 != ptr)
        {
            allocator->end = ptr;
            return;
        }
    }

    hkLifoAllocator_slowBlockFree(allocator, ptr, (uint32_t)alignedSize);
}
}   // namespace f4m_141506d80

// @f4 0x141506db0
// hkLifoAllocator::bufAlloc   hklifoallocator.cpp:104
namespace f4m_141506dc0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* v1();
    virtual void* v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
    inline void* blockAlloc(int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        char* p = (char*)m_cur;
        char* next = p + rounded;
        if (rounded <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(rounded);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506dc0
void* hkLifoAllocator::bufAlloc(int& reqNumBytesInOut)
{
    int numBytes = (reqNumBytesInOut + 15) & ~15;
    reqNumBytesInOut = numBytes;
    return blockAlloc(numBytes);
}
}   // namespace f4m_141506dc0

// @f4 0x141506df0
// hkLifoAllocator::bufFree   hklifoallocator.cpp:110
namespace f4m_141506e00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};

// src: PC_PDB_2019 0x141506e00
void hkLifoAllocator::bufFree(void* p, int numBytes) {
    fastBlockFree(p, numBytes);
}
}   // namespace f4m_141506e00

// @f4 0x141506e30
// hkLifoAllocator::bufRealloc   hklifoallocator.cpp:115
namespace f4m_141506e40 {
class Allocator_141506e40 {
public:
    virtual void unk00();
    virtual void* unk08(uint32_t size);
    virtual void unk10(void* base, uint32_t size);

    uint64_t field08;
    uint64_t field10;
    uint64_t committed;
    uint64_t capacity;
};

void hkMemUtil_memCpy(void* destination, const void* source, uint32_t size);

void* hkLifoAllocator_bufRealloc(Allocator_141506e40* allocator, void* base, uint32_t offset, uint32_t* used)
{
    uint32_t alignedOffset = (offset + 0xf) & 0xfffffff0;
    uint32_t alignedUsed = (*used + 0xf) & 0xfffffff0;

    *used = alignedUsed;

    int64_t offsetEnd = (int64_t)(int)alignedOffset + (int64_t)base;
    if ((uint64_t)offsetEnd == allocator->committed &&
        (uint64_t)((int64_t)(int)alignedUsed + (int64_t)base) <= allocator->capacity)
    {
        allocator->committed = (uint64_t)((int64_t)(int)alignedUsed + (int64_t)base);
        return base;
    }

    void* block = allocator->unk08(alignedUsed);
    uint32_t copySize = *used;
    if ((int)alignedOffset < (int)copySize)
        copySize = alignedOffset;
    hkMemUtil_memCpy(block, base, copySize);
    allocator->unk10(base, alignedOffset);
    return block;
}
}   // namespace f4m_141506e40

// @f4 0x141506f10
// hkLifoAllocator::allocateFromNewSlab   hklifoallocator.cpp:146
namespace f4m_141506f20 {
struct Checkpoint_506f20 {
    void* m_cur;
    void* m_next;
    int m_idx;
    int m_pad;
};

struct Impl_506f20 {
    hkArrayBase<Checkpoint_506f20> m_checkpoints;
    hkArrayBase<void*> m_activePointers;
    int m_numExternalAllocations;
};

struct Lifo_141506f20 {
    void* m_vtable;
    Impl_506f20* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;

    void* hkLifoAllocator_allocateFromNewSlab(int nbytes);
};

void* Lifo_141506f20::hkLifoAllocator_allocateFromNewSlab(int nbytes) {
    if (nbytes > m_slabSize) {
        m_impl->m_numExternalAllocations++;
        return m_largeAllocator->blockAlloc(nbytes);
    }
    void* slab;
    if (m_cachedEmptySlab) {
        slab = m_cachedEmptySlab;
        m_cachedEmptySlab = 0;
    } else {
        if (m_impl->m_activePointers.getSize() < 2) {
            slab = m_internalAllocator->blockAlloc(m_slabSize);
        } else {
            m_impl->m_numExternalAllocations++;
            slab = m_slabAllocator->blockAlloc(m_slabSize);
        }
    }
    if (m_impl->m_activePointers.getSize() != 0) {
        Checkpoint_506f20& cp = m_impl->m_checkpoints._expandOne(*m_internalAllocator);
        cp.m_next = slab;
        cp.m_cur = m_cur;
        cp.m_idx = m_impl->m_activePointers.getSize() - 1;
        m_firstNonLifoEnd = slab;
    }
    m_end = (char*)slab + m_slabSize;
    m_cur = (char*)slab + nbytes;
    m_impl->m_activePointers._pushBack(*m_internalAllocator, slab);
    return slab;
}
}   // namespace f4m_141506f20

// @f4 0x141507180
// hkLifoAllocator::slowBlockFree   hklifoallocator.cpp:301
namespace f4m_141507190 {
// src: PC_PDB_2019 0x141507190

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytesIn) = 0;
    virtual void blockFree(void* p, int numBytesIn) = 0;
};

struct LifoImplementation
{
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t reserved2;
    uint64_t reserved3;
    uint32_t m_numExternalAllocations; // 0x20
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    LifoImplementation* m_impl;            // 0x08
    const int m_slabSize;                  // 0x10
    void* m_cur;                           // 0x18
    void* m_end;                           // 0x20
    void* m_firstNonLifoEnd;               // 0x28
    void* m_cachedEmptySlab;               // 0x30
    hkMemoryAllocator* m_slabAllocator;    // 0x38
    hkMemoryAllocator* m_largeAllocator;   // 0x40
    hkMemoryAllocator* m_internalAllocator;// 0x48

    void slowBlockFree(void* p, int numBytesIn); // src: PC_PDB_2019 0x141507190
};

void hkLifoAllocator_popNonLifoFrees(hkLifoAllocator* allocator);                       // popNonLifoFrees
void hkLifoAllocator_insertNonLifoFree(hkLifoAllocator* allocator, void* p, int aligned); // insertNonLifoFree

void hkLifoAllocator::slowBlockFree(void* p, int numBytesIn)
{
    if (p == nullptr)
        return;

    if (numBytesIn <= m_slabSize)
    {
        int aligned = (numBytesIn + 15) & 0xfffffff0;
        if (static_cast<char*>(p) + aligned == m_cur)
        {
            m_cur = p;
            hkLifoAllocator_popNonLifoFrees(this);
        }
        else
        {
            hkLifoAllocator_insertNonLifoFree(this, p, aligned);
        }
    }
    else
    {
        --m_impl->m_numExternalAllocations;
        m_largeAllocator->blockFree(p, numBytesIn);
    }
}
}   // namespace f4m_141507190

// @f4 0x1415071d0
// hkLifoAllocator::insertNonLifoFree   hklifoallocator.cpp:240
namespace f4m_1415071e0 {
// src: PC_PDB_2019 0x1415071e0

struct hkLifoFreeBlock {
    void* m_start;
    void* m_end;
    int m_slabIndex;
    int m_pad;
};

struct hkLifoImpl {
    hkArrayBase<hkLifoFreeBlock> m_blocks;
    hkArrayBase<void*> m_sortedSlabs;
};

class hkLifoAllocatorAccess : public hkLifoAllocator {
public:
    void hkLifoAllocator_insertNonLifoFree(void* pstart, int nbytes);
};

// src: PC_PDB_2019 0x1415071e0
void hkLifoAllocatorAccess::hkLifoAllocator_insertNonLifoFree(void* pstart, int nbytes)
{
    int slabIndex = -1;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs.getSize() - 1; i >= 0; --i) {
        uintptr_t delta = (uintptr_t)pstart - (uintptr_t)reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs[i];
        if (delta < (uintptr_t)(intptr_t)m_slabSize) {
            slabIndex = i;
            break;
        }
    }

    void* pend = (char*)pstart + nbytes;
    int insertIndex = 0;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() - 1; i >= 0; --i) {
        hkLifoFreeBlock& block = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks[i];
        if (block.m_slabIndex == slabIndex) {
            if (pstart == block.m_end) {
                block.m_end = pend;
                goto updateTail;
            }
            if (pend == block.m_start) {
                block.m_start = pstart;
                goto updateTail;
            }
            if (pstart > block.m_start) {
                insertIndex = i + 1;
                break;
            }
        } else if (block.m_slabIndex < slabIndex) {
            insertIndex = i + 1;
            break;
        }
    }

    {
        hkLifoFreeBlock* newBlock = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks._expandAt(*m_internalAllocator, insertIndex, 1);
        newBlock->m_start = pstart;
        newBlock->m_end = pend;
        newBlock->m_slabIndex = slabIndex;
    }

updateTail:
    if (reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() != 0) {
        m_firstNonLifoEnd = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.back().m_end;
    } else {
        m_firstNonLifoEnd = 0;
    }
}
}   // namespace f4m_1415071e0

// @f4 0x141507520
// hkLifoAllocator::`scalar deleting destructor'
namespace f4m_141507530 {
void hkMemoryAllocator_dtor(void*);

void* hkLifoAllocator_scalar_deleting_destructor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace f4m_141507530

// @f4 0x141507540
// hkArrayBase<void *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141507550 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


// src: PC_PDB_2019 0x141507550
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<void*>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141507550

// @f4 0x1415075a0
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1415075b0 {
// src: PC_PDB_2019 0x1415075b0

struct hkMemoryAllocator_1415075b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415075b0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415075b0(hkArrayBase_1415075b0* self, hkMemoryAllocator_1415075b0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415075b0

// @f4 0x1415075f0
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandAt   hkarray.inl:418
namespace f4m_141507600 {
class hkMemoryAllocator;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

namespace hkLifoAllocator
{
    namespace Implementation
    {
        struct NonLifoFree
        {
            void* start;
            void* end;
            int slabIndex;
        };
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hkLifoAllocator::Implementation::NonLifoFree* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert);
};

// src: PC_PDB_2019 0x141507600
template <>
hkLifoAllocator::Implementation::NonLifoFree* hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
{
    typedef hkLifoAllocator::Implementation::NonLifoFree NonLifoFree;
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int numToMove = oldSize - index;
    if (newSize > capacity && (m_capacityAndFlags & 0x3fffffff) < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(NonLifoFree));
    }
    hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numToMove * sizeof(NonLifoFree));
    m_size = newSize;
    return m_data + index;
}
}   // namespace f4m_141507600

// @f4 0x1415076a0
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandOne   hkarray.inl:361
namespace f4m_1415076b0 {
// src: PC_PDB_2019 0x1415076b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkLifoAllocator
{
	namespace Implementation
	{
		struct NonLifoFree
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415076b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>;
}   // namespace f4m_1415076b0

// @f4 0x1415076f0
// hkArrayBase<void *>::_pushBack   hkarray.inl:274
namespace f4m_141507700 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141507700
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<void*>::_pushBack(hkMemoryAllocator& alloc, void* const& t);
}   // namespace f4m_141507700

// @f4 0x141507740
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_reserve   hkarray.inl:76
namespace f4m_141507750 {
struct HashSlot_141507750
{
    uint32_t value;
};

struct HashTable_141507750
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141507750* slot, void* key, HashTable_141507750* table, int capacity, int mode);

HashSlot_141507750* hkArrayBase_reserve(HashTable_141507750* table, HashSlot_141507750* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141507750

// @f4 0x1415077e0
// hkLifoAllocator::getAllocatedSize   hklifoallocator.h:48
namespace f4m_1415077f0 {
int hkLifoAllocator_getAllocatedSize(__int64, __int64, int p)
{
    return p;
}
}   // namespace f4m_1415077f0

// @f4 0x1415077f0
// hkArrayBase<void *>::getCapacity   hkarray.inl:47
namespace f4m_141507800 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141507800

// @f4 0x141507800
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::getCapacity   hkarray.inl:47
namespace f4m_141507810 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_getCapacity_2(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141507810

// @f4 0x141507810
// hkLifoAllocator::getMemoryStatistics   hklifoallocator.h:47
namespace f4m_141507820 {
class hkMemoryAllocator
{
public:
    struct MemoryStatistics;
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const;
};

// src: PC_PDB_2019 0x141507820
void hkLifoAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const
{
}
}   // namespace f4m_141507820

// @f4 0x141507820
// hkArrayBase<void *>::getSize   hkarray.inl:41
namespace f4m_141507830 {
// src: PC_PDB_2019 0x141507830  void hkArrayBase<void*>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_141507830

// @f4 0x141507830
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::getSize   hkarray.inl:41
namespace f4m_141507840 {
// src: PC_PDB_2019 0x141507840  int hkArrayBase<void*>::hkArrayBase_getSize_2() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_141507840

// @f4 0x141507840
// hkArrayBase<void *>::isEmpty   hkarray.inl:59
namespace f4m_141507850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkArrayBase_isEmpty(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m8 == 0);
    return apArg2;
}
}   // namespace f4m_141507850

// @f4 0x141507850
// hkArrayBase<void *>::popBack   hkarray.inl:266
namespace f4m_141507860 {
// src: PC_PDB_2019 0x141507860  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_141507860

// @f4 0x141507860
// hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack   hkarray.inl:266
namespace f4m_141507870 {
// src: PC_PDB_2019 0x141507870  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::hkArrayBase_popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void hkArrayBase_popBack(int numToRemove);
};

void hkArrayBase::hkArrayBase_popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_141507870
