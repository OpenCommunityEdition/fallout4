#pragma once
#include "scaleform/kernel/heapmh/heapmh_allocbitset2.h"
#include "scaleform/kernel/sf_list.h"

namespace Scaleform { class MemoryHeapMH; class SysAlloc; }
namespace Scaleform { namespace HeapMH { struct NodeMH; struct PageInfoMH; struct PageMH; }}

namespace Scaleform {

namespace HeapMH {

class AllocEngineMH {
public:
    typedef Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH> PageListType;
    AllocEngineMH(Scaleform::SysAlloc *, Scaleform::MemoryHeapMH *, unsigned __int64, unsigned __int64);
    ~AllocEngineMH();
    bool IsValid() const { return true; }
    void FreeAll();
    unsigned __int64 SetLimit(unsigned __int64 aiValue) {
        Limit = aiValue;
        return aiValue;
    }
    void SetLimitHandler(void *apBuffer) { pLimHandler = apBuffer; }
    void * Alloc(unsigned __int64, unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * Alloc(unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * ReallocInPage(Scaleform::HeapMH::PageMH *, void *, unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * ReallocInNode(Scaleform::HeapMH::NodeMH *, void *, unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * ReallocGeneral(Scaleform::HeapMH::PageMH *, void *, unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * Realloc(void *, unsigned __int64, bool);
    void Free(void *, bool);
    void Free(Scaleform::HeapMH::NodeMH *, void *, bool);
    void Free(Scaleform::HeapMH::PageMH *, void *, bool);
    void GetPageInfo(Scaleform::HeapMH::NodeMH *, Scaleform::HeapMH::PageInfoMH *) const;
    void GetPageInfo(Scaleform::HeapMH::PageMH *, Scaleform::HeapMH::PageInfoMH *) const;
    void GetPageInfoWithSize(Scaleform::HeapMH::NodeMH *, const void *, Scaleform::HeapMH::PageInfoMH *) const;
    void GetPageInfoWithSize(Scaleform::HeapMH::PageMH *, const void *, Scaleform::HeapMH::PageInfoMH *) const;
    unsigned __int64 GetFootprint() const { return Footprint; }
    unsigned __int64 GetUsedSpace() const { return UsedSpace; }
    unsigned __int64 GetUsableSize(void *);
private:
    Scaleform::HeapMH::PageMH * allocPageLocked(bool *);
    Scaleform::HeapMH::PageMH * allocPageUnlocked(bool *);
    void * allocDirect(unsigned __int64, unsigned __int64, bool *, Scaleform::HeapMH::PageInfoMH *);
    void freePage(Scaleform::HeapMH::PageMH *, bool);
    void * allocFromPage(unsigned __int64, unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * allocFromPage(unsigned __int64, Scaleform::HeapMH::PageInfoMH *, bool);
    void * reallocInNodeNoLock(Scaleform::HeapMH::NodeMH *, void *, unsigned __int64, Scaleform::HeapMH::PageInfoMH *);
    Scaleform::SysAlloc * pSysAlloc;  // 0x0
    Scaleform::MemoryHeapMH * pHeap;  // 0x8
    unsigned __int64 MinAlignSize;  // 0x10
    Scaleform::HeapMH::AllocBitSet2MH Allocator;  // 0x18
    Scaleform::List<Scaleform::HeapMH::PageMH, Scaleform::HeapMH::PageMH> Pages;  // 0x220
    unsigned __int64 Footprint;  // 0x230
    unsigned __int64 UsedSpace;  // 0x238
    unsigned __int64 Limit;  // 0x240
    void * pLimHandler;  // 0x248
    unsigned __int64 UseCount;  // 0x250
};

}  // namespace HeapMH

}  // namespace Scaleform
