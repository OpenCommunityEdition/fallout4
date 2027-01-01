#pragma once
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { class SysAllocBase; }

namespace Scaleform {

class System {
public:
    System(const Scaleform::MemoryHeap::HeapDesc & rootHeapDesc, Scaleform::SysAllocBase * psysAlloc);
    System(Scaleform::SysAllocBase * psysAlloc);
    ~System();
    static void Init(Scaleform::SysAllocBase * psysAlloc);
    static void Init(const Scaleform::MemoryHeap::HeapDesc &, Scaleform::SysAllocBase *);
    static void Destroy();
    static bool HasMemoryLeaks;
};

}  // namespace Scaleform
