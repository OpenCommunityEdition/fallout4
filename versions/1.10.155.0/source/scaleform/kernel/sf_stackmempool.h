#pragma once
#include <stddef.h>
#include "scaleform/kernel/sf_types.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_array.h"

namespace Scaleform {

// What StackMemPool does with the memory that it takes from the heap: release it with Free, or with the pool.
struct MemPoolImmediateFree {
    MemPoolImmediateFree(MemoryHeap *pheap) : pHeap(pheap) { }

    void *Alloc(size_t nbytes, size_t align) { return pHeap ? Memory::AllocInHeap(pHeap, nbytes, align) : Memory::Alloc(nbytes, align); }
    void Free(void *ptr) { Memory::Free(ptr); }

private:
    MemoryHeap *pHeap;
};

struct MemPoolPostponeFree {
    MemPoolPostponeFree(MemoryHeap *pheap) : pHeap(pheap) { }
    ~MemPoolPostponeFree() {
        const UPInt size = AllocatedMem.GetSize();
        for (UPInt i = 0; i < size; ++i)
            Memory::Free(AllocatedMem[i]);
    }

    void *Alloc(size_t nbytes, size_t align) {
        void *ptr = pHeap ? Memory::AllocInHeap(pHeap, nbytes, align) : Memory::Alloc(nbytes, align);
        if (ptr)
            AllocatedMem.PushBack(ptr);
        return ptr;
    }
    static void Free(void *) { }

private:
    MemoryHeap *pHeap;
    Array<void *> AllocatedMem;
};

// A pool for short-lived objects that begins with a buffer in itself. Memory of the buffer is not used again after Free.
template <int S = 512, int Align = sizeof(double), typename FreePolicy = MemPoolImmediateFree>
class StackMemPool : private FreePolicy {
public:
    StackMemPool(MemoryHeap *pheap = NULL) : FreePolicy(pheap) {
        BuffPtr = AlignMem(Buff);
        BuffSize = S - (BuffPtr - Buff);
    }

    void *Alloc(size_t nbytes) {
        if (nbytes <= BuffSize) {
            void *tmp = BuffPtr;
            BuffPtr = AlignMem(BuffPtr + nbytes);
            const size_t offset = BuffPtr - Buff;
            BuffSize = offset < S ? S - offset : 0;
            return tmp;
        }
        return FreePolicy::Alloc(nbytes, Align);
    }

    void Free(void *ptr) {
        if (ptr < Buff || ptr >= Buff + S)
            FreePolicy::Free(ptr);
    }

private:
    static char *AlignMem(char *ptr) { return (char *)((((size_t)ptr - 1) & ~((size_t)Align - 1)) + Align); }

    char Buff[S];
    char *BuffPtr;
    size_t BuffSize;
};

}  // namespace Scaleform

template <int S, int A>
inline void *operator new(size_t nbytes, Scaleform::StackMemPool<S, A, Scaleform::MemPoolImmediateFree> &pool) {
    return pool.Alloc(nbytes);
}

template <int S, int A>
inline void operator delete(void *ptr, Scaleform::StackMemPool<S, A, Scaleform::MemPoolImmediateFree> &pool) {
    pool.Free(ptr);
}
