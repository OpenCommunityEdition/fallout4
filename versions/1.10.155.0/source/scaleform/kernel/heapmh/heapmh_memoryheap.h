#pragma once
#include "scaleform/kernel/sf_memoryheap.h"

namespace Scaleform { class StatBag; class SysAllocPaged; struct AllocInfo; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}
namespace Scaleform { namespace HeapMH { class AllocEngineMH; class DebugStorageMH; struct NodeMH; struct PageInfoMH; struct PageMH; }}

namespace Scaleform {

class MemoryHeapMH : public Scaleform::MemoryHeap {
    MemoryHeapMH();
    virtual ~MemoryHeapMH() {}
public:
    virtual void CreateArena(unsigned __int64, Scaleform::SysAllocPaged *);
    virtual void DestroyArena(unsigned __int64);
    virtual bool ArenaIsEmpty(unsigned __int64);
    virtual Scaleform::MemoryHeap * CreateHeap(const char *, const Scaleform::MemoryHeap::HeapDesc &);
    virtual void SetLimitHandler(Scaleform::MemoryHeap::LimitHandler *);
    virtual void SetLimit(unsigned __int64);
    virtual void AddRef();
    virtual void Release();
    virtual void * Alloc(unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *);
    virtual void * Alloc(unsigned __int64, const Scaleform::AllocInfo *);
    virtual void * Realloc(void *, unsigned __int64);
    virtual void Free(void *);
    virtual void * AllocAutoHeap(const void *, unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *);
    virtual void * AllocAutoHeap(const void *, unsigned __int64, const Scaleform::AllocInfo *);
    virtual Scaleform::MemoryHeap * GetAllocHeap(const void *);
    virtual unsigned __int64 GetUsableSize(const void *);
    virtual void * AllocSysDirect(unsigned __int64);
    virtual void FreeSysDirect(void *, unsigned __int64);
    virtual bool GetStats(Scaleform::StatBag *);
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetTotalFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
    virtual unsigned __int64 GetTotalUsedSpace() const;
    virtual void GetRootStats(Scaleform::MemoryHeap::RootStats *);
    virtual void VisitMem(Scaleform::Heap::MemVisitor *, unsigned int);
    virtual void VisitRootSegments(Scaleform::Heap::SegVisitor *);
    virtual void VisitHeapSegments(Scaleform::Heap::SegVisitor *) const;
    virtual void SetTracer(Scaleform::MemoryHeap::HeapTracer *);
private:
    virtual void destroyItself();
    virtual void ultimateCheck();
    virtual void releaseCachedMem();
    virtual bool dumpMemoryLeaks();
    virtual void checkIntegrity() const;
    virtual void getUserDebugStats(Scaleform::MemoryHeap::RootStats *) const;
    void * allocMem(Scaleform::HeapMH::PageInfoMH *, const void *, unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *, bool);
    void * allocMem(Scaleform::HeapMH::PageInfoMH *, const void *, unsigned __int64, const Scaleform::AllocInfo *, bool);
    void * allocMem(unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *, bool);
    void * allocMem(unsigned __int64, const Scaleform::AllocInfo *, bool);
    void * reallocMem(Scaleform::HeapMH::NodeMH *, void *, unsigned __int64, bool);
    void * reallocMem(Scaleform::HeapMH::PageMH *, void *, unsigned __int64, bool);
    void freeLocked(void *, bool);
    void freeMem(Scaleform::HeapMH::NodeMH *, void *, bool);
    void freeMem(Scaleform::HeapMH::PageMH *, void *, bool);
    Scaleform::HeapMH::AllocEngineMH * pEngine;  // 0xc8
    Scaleform::HeapMH::DebugStorageMH * pDebugStorage;  // 0xd0
};

}  // namespace Scaleform
