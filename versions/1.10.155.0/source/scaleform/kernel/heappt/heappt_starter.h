#pragma once
#include "scaleform/kernel/heappt/heappt_granulator.h"

namespace Scaleform { class SysAllocPaged; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}

namespace Scaleform {

namespace HeapPT {

class Starter {
public:
    Starter(Scaleform::SysAllocPaged *, unsigned __int64, unsigned __int64);
    Scaleform::SysAllocPaged * GetSysAlloc();
    void * Alloc(unsigned __int64, unsigned __int64);
    void Free(void *, unsigned __int64, unsigned __int64);
    void VisitMem(Scaleform::Heap::MemVisitor *) const;
    void VisitSegments(Scaleform::Heap::SegVisitor *) const;
    unsigned __int64 GetFootprint() const { return Allocator.GetFootprint(); }
    unsigned __int64 GetUsedSpace() const;
private:
    Scaleform::HeapPT::Granulator Allocator;  // 0x0
};

}  // namespace HeapPT

}  // namespace Scaleform
