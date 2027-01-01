#pragma once
#include "scaleform/kernel/heappt/heappt_bookkeeper.h"
#include "scaleform/kernel/heappt/heappt_starter.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { class MemoryHeapPT; class SysAllocPaged; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}
namespace Scaleform { namespace HeapPT { class Granulator; }}

namespace Scaleform {

namespace HeapPT {

class SysAllocGranulator : public Scaleform::SysAllocPaged {
public:
    SysAllocGranulator(Scaleform::SysAllocPaged *);
    SysAllocGranulator();
    void Init(Scaleform::SysAllocPaged *);
    virtual void GetInfo(Scaleform::SysAllocPaged::Info *) const;
    virtual void * Alloc(unsigned __int64, unsigned __int64);
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    virtual bool Free(void *, unsigned __int64, unsigned __int64);
    virtual void * AllocSysDirect(unsigned __int64, unsigned __int64, unsigned __int64 *, unsigned __int64 *);
    virtual bool FreeSysDirect(void *, unsigned __int64, unsigned __int64);
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
    virtual void VisitMem(Scaleform::Heap::MemVisitor *) const;
    virtual void VisitSegments(Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned __int64) const;
    virtual unsigned __int64 GetBase() const;
    virtual unsigned __int64 GetSize() const;
private:
    Scaleform::HeapPT::Granulator * pGranulator;  // 0x8
    unsigned __int64 SysDirectThreshold;  // 0x10
    unsigned __int64 MaxHeapGranularity;  // 0x18
    unsigned __int64 MinAlign;  // 0x20
    unsigned __int64 MaxAlign;  // 0x28
    unsigned __int64 SysDirectFootprint;  // 0x30
    unsigned __int64 PrivateData[32];  // 0x38
};

class SysAllocWrapper : public Scaleform::SysAllocPaged {
public:
    SysAllocWrapper(Scaleform::SysAllocPaged *);
    virtual void GetInfo(Scaleform::SysAllocPaged::Info *) const;
    virtual void * Alloc(unsigned __int64, unsigned __int64);
    virtual bool Free(void *, unsigned __int64, unsigned __int64);
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    void * AllocSysDirect(unsigned __int64);
    virtual void * AllocSysDirect(unsigned __int64, unsigned __int64, unsigned __int64 *, unsigned __int64 *);
    void FreeSysDirect(void *, unsigned __int64);
    virtual bool FreeSysDirect(void *, unsigned __int64, unsigned __int64);
    virtual void VisitMem(Scaleform::Heap::MemVisitor *) const;
    virtual void VisitSegments(Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned __int64) const;
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
private:
    Scaleform::HeapPT::SysAllocGranulator Allocator;  // 0x8
    Scaleform::SysAllocPaged * pSrcAlloc;  // 0x140
    Scaleform::SysAllocPaged * pSysAlloc;  // 0x148
    unsigned __int64 SysGranularity;  // 0x150
    unsigned __int64 MinAlign;  // 0x158
    unsigned __int64 UsedSpace;  // 0x160
};

class HeapRoot {
public:
    HeapRoot(Scaleform::SysAllocPaged *);
    ~HeapRoot();
    void CreateArena(unsigned __int64, Scaleform::SysAllocPaged *);
    int DestroyArena(unsigned __int64);
    void DestroyAllArenas();
    bool ArenaIsEmpty(unsigned __int64);
    Scaleform::SysAllocPaged * GetSysAlloc(unsigned __int64);
    Scaleform::HeapPT::Starter * GetStarter();
    Scaleform::HeapPT::Bookkeeper * GetBookkeeper() { return &AllocBookkeeper; }
    Scaleform::MemoryHeapPT * CreateHeap(const char *, Scaleform::MemoryHeapPT *, const Scaleform::MemoryHeap::HeapDesc &);
    void DestroyHeap(Scaleform::MemoryHeapPT *);
    Scaleform::LockSafe * GetLock() { return &RootLock; }
    void VisitSegments(Scaleform::Heap::SegVisitor *) const;
    void * AllocSysDirect(unsigned __int64);
    void FreeSysDirect(void *, unsigned __int64);
    void GetStats(Scaleform::MemoryHeap::RootStats *) const;
private:
    Scaleform::HeapPT::SysAllocWrapper AllocWrapper;  // 0x0
    Scaleform::HeapPT::Starter AllocStarter;  // 0x168
    Scaleform::HeapPT::Bookkeeper AllocBookkeeper;  // 0x230
    Scaleform::LockSafe RootLock;  // 0x888
    Scaleform::SysAllocPaged ** pArenas;  // 0x8b0
    unsigned __int64 NumArenas;  // 0x8b8
};

}  // namespace HeapPT

}  // namespace Scaleform
