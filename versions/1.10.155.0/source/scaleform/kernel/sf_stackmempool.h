#pragma once
#include "scaleform/kernel/sf_array.h"

namespace Scaleform { class MemoryHeap; struct ArrayDefaultPolicy; }

namespace Scaleform {

struct MemPoolImmediateFree {
    MemPoolImmediateFree(Scaleform::MemoryHeap *);
    void * Alloc(unsigned __int64, unsigned __int64);
    void Free(void *);
private:
    Scaleform::MemoryHeap * pHeap;  // 0x0
};

struct MemPoolPostponeFree {
    MemPoolPostponeFree(Scaleform::MemoryHeap *);
    ~MemPoolPostponeFree();
    void * Alloc(unsigned __int64, unsigned __int64);
    static void Free(void *);
private:
    Scaleform::MemoryHeap * pHeap;  // 0x0
    Scaleform::Array<void *, 2, Scaleform::ArrayDefaultPolicy> AllocatedMem;  // 0x8
};

template <int T, int U, class V>
class StackMemPool : private V {
    // TODO StackMemPool: DEPENDENT StackMemPool(Scaleform::MemoryHeap *)
    // TODO Alloc: DEPENDENT * Alloc(DEPENDENT)
    // TODO Free: DEPENDENT Free(DEPENDENT *)
    // TODO AlignMem: DEPENDENT * AlignMem(DEPENDENT *)
    // TODO Buff: its type differs between instantiations, such as ?
    // TODO BuffPtr: its type differs between instantiations, such as ?
    // TODO BuffSize: its type differs between instantiations, such as unsigned __int64
};

}  // namespace Scaleform
