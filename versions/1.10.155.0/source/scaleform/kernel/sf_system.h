#pragma once
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { class SysAllocBase; }

namespace Scaleform {

class System {
public:
    System(const Scaleform::MemoryHeap::HeapDesc & rootHeapDesc, Scaleform::SysAllocBase * psysAlloc) { Init(rootHeapDesc, psysAlloc); }
    System(Scaleform::SysAllocBase * psysAlloc) {
        Scaleform::MemoryHeap::HeapDesc kHeapDesc(0, 16, 0x4000, 0x4000, 0x40000, 0, 1, 0);
        Init(kHeapDesc, psysAlloc);
    }
    ~System() { Destroy(); }
    static void Init(Scaleform::SysAllocBase * psysAlloc) {
        Scaleform::MemoryHeap::HeapDesc kHeapDesc(0, 16, 0x4000, 0x4000, 0x40000, 0, 1, 0);
        Init(kHeapDesc, psysAlloc);
    }
    static void Init(const Scaleform::MemoryHeap::HeapDesc &, Scaleform::SysAllocBase *);
    static void Destroy();
    static bool HasMemoryLeaks;
};

}  // namespace Scaleform
