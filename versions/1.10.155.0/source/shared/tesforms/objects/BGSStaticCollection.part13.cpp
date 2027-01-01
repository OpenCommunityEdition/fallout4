#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <functional>
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <xmmintrin.h>

// @f4 0x140301780
// hkAllocateStack<hknpBodyCinfo>   hkmemoryrouter.h:372
namespace f4m_140301790 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    char* slabStart;
    char* previousSlab;
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

char* hkAllocateStack_f(int32_t entryCount)
{
    ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (entryCount * 96 + 127) & -128;
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}
}   // namespace f4m_140301790

// @f4 0x1403017e0
// hkDeallocateStack<hknpBodyCinfo>   hkmemoryrouter.h:385
namespace f4m_1403017f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hknpBodyCinfo {
    uint8_t data[96];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpBodyCinfo>(hknpBodyCinfo* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpBodyCinfo)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_1403017f0

// @f4 0x140302e50
// hkRefPtr<hkLocalFrame>::operator=   hkrefptr.inl:73
namespace f4m_140302e60 {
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

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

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

    void hkRefPtr_op_assign(const PackedRefPointer& other);
};

// Copy assignment: takes a reference on the new object, then drops the old one.
void PackedRefPointer::hkRefPtr_op_assign(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace f4m_140302e60
