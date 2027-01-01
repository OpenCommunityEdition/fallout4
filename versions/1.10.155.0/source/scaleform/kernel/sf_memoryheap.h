#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"

namespace Scaleform { class MemoryHeap; class StatBag; class StringBuffer; class SysAlloc; class SysAllocPaged; struct AllocInfo; struct MemItem; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}

namespace Scaleform {

enum StatHeap {
    StatHeap_Summary = 16,
    StatHeap_TotalFootprint,
    StatHeap_LocalFootprint,
    StatHeap_ChildFootprint,
    StatHeap_ChildHeaps,
    StatHeap_LocalUsedSpace,
    StatHeap_SysDirectSpace,
    StatHeap_Bookkeeping,
    StatHeap_DebugInfo,
    StatHeap_Segments,
    StatHeap_Granularity,
    StatHeap_DynamicGranularity,
    StatHeap_Reserve,
};

class MemoryHeap : public Scaleform::ListNode<Scaleform::MemoryHeap> {
public:
    enum MemReportType {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed,
    };
    enum HeapFlags {
        Heap_ThreadUnsafe = 1,
        Heap_FastTinyBlocks,
        Heap_FixedGranularity = 4,
        Heap_Root = 8,
        Heap_NoDebugInfo = 16,
        Heap_UserDebug = 0x1000,
    };
    enum RootHeapParameters {
        RootHeap_MinAlign = 16,
        RootHeap_Granularity = 0x4000,
        RootHeap_Reserve = 0x4000,
        RootHeap_Threshold = 0x40000,
        RootHeap_Limit = 0,
    };
    struct HeapDesc {
        HeapDesc(unsigned int flags, unsigned __int64 minAlign, unsigned __int64 granularity, unsigned __int64 reserve, unsigned __int64 threshold, unsigned __int64 limit, unsigned __int64 heapId, unsigned __int64 arena);
        void Clear();
        unsigned int Flags;  // 0x0
        unsigned __int64 MinAlign;  // 0x8
        unsigned __int64 Granularity;  // 0x10
        unsigned __int64 Reserve;  // 0x18
        unsigned __int64 Threshold;  // 0x20
        unsigned __int64 Limit;  // 0x28
        unsigned __int64 HeapId;  // 0x30
        unsigned __int64 Arena;  // 0x38
    };
    struct RootHeapDesc : public Scaleform::MemoryHeap::HeapDesc {
        RootHeapDesc();
    };
    struct HeapInfo {
        Scaleform::MemoryHeap::HeapDesc Desc;  // 0x0
        Scaleform::MemoryHeap * pParent;  // 0x40
        char * pName;  // 0x48
    };
    struct HeapVisitor {
        virtual ~HeapVisitor();
        virtual void Visit(Scaleform::MemoryHeap *, Scaleform::MemoryHeap *) = 0;
    };
    struct LimitHandler {
        virtual ~LimitHandler();
        virtual bool OnExceedLimit(Scaleform::MemoryHeap *, unsigned __int64) = 0;
        virtual void OnFreeSegment(Scaleform::MemoryHeap *, unsigned __int64) = 0;
        LimitHandler();
        bool IsInsideAlloc() const;
        int AllocCount;  // 0x8
    };
    struct HeapTracer {
        virtual ~HeapTracer();
        virtual void OnCreateHeap(const Scaleform::MemoryHeap *) = 0;
        virtual void OnDestroyHeap(const Scaleform::MemoryHeap *) = 0;
        virtual void OnAlloc(const Scaleform::MemoryHeap *, unsigned __int64, unsigned __int64, unsigned int, const void *) = 0;
        virtual void OnRealloc(const Scaleform::MemoryHeap *, const void *, unsigned __int64, const void *) = 0;
        virtual void OnFree(const Scaleform::MemoryHeap *, const void *) = 0;
    };
    struct RootStats {
        unsigned __int64 SysMemFootprint;  // 0x0
        unsigned __int64 SysMemUsedSpace;  // 0x8
        unsigned __int64 PageMapFootprint;  // 0x10
        unsigned __int64 PageMapUsedSpace;  // 0x18
        unsigned __int64 BookkeepingFootprint;  // 0x20
        unsigned __int64 BookkeepingUsedSpace;  // 0x28
        unsigned __int64 DebugInfoFootprint;  // 0x30
        unsigned __int64 DebugInfoUsedSpace;  // 0x38
        unsigned __int64 UserDebugFootprint;  // 0x40
        unsigned __int64 UserDebugUsedSpace;  // 0x48
    };
    typedef Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap> ChildListType;
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(unsigned __int64, Scaleform::SysAllocPaged *) = 0;
    virtual void DestroyArena(unsigned __int64) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64) = 0;
    virtual Scaleform::MemoryHeap * CreateHeap(const char *, const Scaleform::MemoryHeap::HeapDesc &) = 0;
    virtual void SetLimitHandler(Scaleform::MemoryHeap::LimitHandler *) = 0;
    virtual void SetLimit(unsigned __int64) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void * Alloc(unsigned __int64, const Scaleform::AllocInfo *) = 0;
    virtual void * Alloc(unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *) = 0;
    virtual void * Realloc(void *, unsigned __int64) = 0;
    virtual void Free(void *) = 0;
    virtual void * AllocAutoHeap(const void *, unsigned __int64, const Scaleform::AllocInfo *) = 0;
    virtual void * AllocAutoHeap(const void *, unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *) = 0;
    virtual Scaleform::MemoryHeap * GetAllocHeap(const void *) = 0;
    virtual unsigned __int64 GetUsableSize(const void *) = 0;
    virtual void * AllocSysDirect(unsigned __int64) = 0;
    virtual void FreeSysDirect(void *, unsigned __int64) = 0;
    virtual bool GetStats(Scaleform::StatBag *) = 0;
    virtual unsigned __int64 GetFootprint() const = 0;
    virtual unsigned __int64 GetTotalFootprint() const = 0;
    virtual unsigned __int64 GetUsedSpace() const = 0;
    virtual unsigned __int64 GetTotalUsedSpace() const = 0;
    virtual void GetRootStats(Scaleform::MemoryHeap::RootStats *) = 0;
    virtual void VisitMem(Scaleform::Heap::MemVisitor *, unsigned int) = 0;
    virtual void VisitRootSegments(Scaleform::Heap::SegVisitor *) = 0;
    virtual void VisitHeapSegments(Scaleform::Heap::SegVisitor *) const = 0;
    virtual void SetTracer(Scaleform::MemoryHeap::HeapTracer *) = 0;
protected:
    virtual void destroyItself() = 0;
    virtual void ultimateCheck() = 0;
    virtual void releaseCachedMem() = 0;
    virtual bool dumpMemoryLeaks() = 0;
    virtual void checkIntegrity() const = 0;
    virtual void getUserDebugStats(Scaleform::MemoryHeap::RootStats *) const = 0;
    MemoryHeap();
public:
    static void InitPT(Scaleform::SysAllocPaged *);
    static void InitMH(Scaleform::SysAlloc *);
    static void CleanUpPT();
    static void CleanUpMH();
    static Scaleform::MemoryHeap * CreateRootHeapPT(const Scaleform::MemoryHeap::HeapDesc &);
    static Scaleform::MemoryHeap * CreateRootHeapPT();
    static Scaleform::MemoryHeap * CreateRootHeapMH(const Scaleform::MemoryHeap::HeapDesc &);
    static Scaleform::MemoryHeap * CreateRootHeapMH();
    static bool ReleaseRootHeapPT();
    static bool ReleaseRootHeapMH();
    Scaleform::MemoryHeap * CreateHeap(const char *, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    void GetHeapInfo(Scaleform::MemoryHeap::HeapInfo *) const;
    const char * GetName() const;
    unsigned __int64 GetId() const;
    Scaleform::MemoryHeap * GetParentHeap() const;
    unsigned int GetFlags() const;
    unsigned __int64 GetGranularity() const;
    unsigned __int64 GetLimit() const;
    bool IsThreadSafe() const;
    void ReleaseOnFree(void *);
    void AssignToCurrentThread();
    void MemReport(Scaleform::MemItem *, Scaleform::MemoryHeap::MemReportType);
    void MemReport(Scaleform::StringBuffer &, Scaleform::MemoryHeap::MemReportType, bool);
    bool DumpMemoryLeaks();
    void UltimateCheck();
    void VisitChildHeaps(Scaleform::MemoryHeap::HeapVisitor *);
    void LockAndVisit(Scaleform::MemoryHeap::HeapVisitor *);
    void CheckIntegrity();
    void ReleaseCachedMem();
    int CheckRead(int) const;
protected:
    unsigned __int64 SelfSize;  // 0x18
    volatile unsigned int RefCount;  // 0x20
    unsigned __int64 OwnerThreadId;  // 0x28
    void * pAutoRelease;  // 0x30
    Scaleform::MemoryHeap::HeapInfo Info;  // 0x38
    Scaleform::List<Scaleform::MemoryHeap, Scaleform::MemoryHeap> ChildHeaps;  // 0x88
    Scaleform::Lock HeapLock;  // 0x98
    bool UseLocks;  // 0xc0
    bool TrackDebugInfo;  // 0xc1
};

}  // namespace Scaleform
