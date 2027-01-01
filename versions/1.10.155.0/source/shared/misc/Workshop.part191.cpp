#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <atomic>

// @f4 0x14023a1d0
// hkLocalArray<hkAabb>::~hkLocalArray<hkAabb>   hklocalarray.h:54
namespace f4m_14023a1e0 {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long slot);
extern "C" void hkLifoAllocator_slowBlockFree(void *pool, char *top, int aligned);

// A dynamic array of 32-byte elements: the buffer, its element count and the block count the buffer was reserved for.
struct ArrayStub
{
    char *data;
    unsigned int unk08;
    int flags;
    char *end;
    int size;

    void hkLocalArray_dtor_2();
};

// Per-thread scratch pool: the block still on offer and the two addresses that describe the last grant.
struct ScratchStub
{
    void *unk00;
    void *unk08;
    int unk10;
    int unk14;
    char *unk18;
    void *unk20;
    char *unk28;
};

// A global object whose first entry is its function table; the game calls it through that table.
struct MemMgrStub
{
    void (**vft)();
};

typedef void (__fastcall *FreeFn)(MemMgrStub *self, void *block, unsigned int bytes);

extern "C" int hkMemoryRouter_s_memoryRouter;
extern MemMgrStub hkContainerHeapAllocator_s_alloc;

// Drops the array's contents: gives the buffer back to the scratch pool when it is the last thing the pool handed
// out, otherwise to the memory manager, and leaves the array empty with its buffer marked as not owned.
void ArrayStub::hkLocalArray_dtor_2()
{
    char *end = this->end;

    if (end == this->data)
        this->unk08 = 0;

    // Pool grants are whole 128-byte blocks; the buffer's end is rounded up to a 16-byte boundary.
    int bytes = (this->size * 32 + 127) & ~127;
    ScratchStub *pool = (ScratchStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & ~15;

    if (bytes <= pool->unk10 && end + aligned == pool->unk18 && pool->unk28 != end)
        pool->unk18 = end;
    else
        hkLifoAllocator_slowBlockFree(pool, end, aligned);

    this->unk08 = 0;

    // The block count sits in the low 30 bits of the flags; the sign bit says the buffer is not ours to free.
    if (this->flags >= 0)
        ((FreeFn)hkContainerHeapAllocator_s_alloc.vft[4])(&hkContainerHeapAllocator_s_alloc, this->data, (this->flags & 0x3fffffff) * 32);

    this->data = 0;
    this->flags = (int)0x80000000;
}
}   // namespace f4m_14023a1e0

// @f4 0x14023a3b0
// hkRefPtr<hknpTriangleShape>::~hkRefPtr<hknpTriangleShape>   hkrefptr.inl:61
namespace f4m_14023a3c0 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_dtor_2();
};

// Copies the other pointer, // Drops the reference and clears the pointer.
void PackedRefPointer::hkRefPtr_dtor_2()
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = 0;
}
}   // namespace f4m_14023a3c0
