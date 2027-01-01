#pragma once
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { namespace Heap { class MemVisitor; }}
namespace Scaleform { namespace HeapPT { class AllocLite; }}

namespace Scaleform {

class SysAllocStatic : public Scaleform::SysAllocPaged {
public:
    SysAllocStatic(unsigned __int64);
    SysAllocStatic(void *, unsigned __int64, void *, unsigned __int64, void *, unsigned __int64, void *, unsigned __int64);
    void AddMemSegment(void *, unsigned __int64);
    virtual void GetInfo(Scaleform::SysAllocPaged::Info *) const;
    virtual void * Alloc(unsigned __int64, unsigned __int64);
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    virtual bool Free(void *, unsigned __int64, unsigned __int64);
    virtual void VisitMem(Scaleform::Heap::MemVisitor *) const;
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
    virtual unsigned __int64 GetBase() const;
    virtual unsigned __int64 GetSize() const;
private:
    unsigned __int64 MinSize;  // 0x8
    unsigned __int64 NumSegments;  // 0x10
    Scaleform::HeapPT::AllocLite * pAllocator;  // 0x18
    unsigned __int64 PrivateData[8];  // 0x20
    unsigned __int64 Segments[4][8];  // 0x60
    unsigned __int64 TotalSpace;  // 0x160
};

}  // namespace Scaleform
