#pragma once
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_list.h"

namespace Scaleform {

class StatBag;
class StringBuffer;
class SysAlloc;
class SysAllocPaged;
struct AllocInfo;
struct MemItem;

namespace Heap {
class MemVisitor;
class SegVisitor;
}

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

class MemoryHeap : public ListNode<MemoryHeap> {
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
        HeapDesc(unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024, UPInt reserve = 8 * 1024,
                 UPInt threshold = ~UPInt(0), UPInt limit = 0, UPInt heapId = 0, UPInt arena = 0)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve), Threshold(threshold), Limit(limit),
              HeapId(heapId), Arena(arena) { }

        void Clear() {
            Flags = 0;
            MinAlign = Granularity = Reserve = Threshold = Limit = HeapId = Arena = 0;
        }

        unsigned Flags;
        UPInt MinAlign;
        UPInt Granularity;
        UPInt Reserve;
        UPInt Threshold;
        UPInt Limit;
        UPInt HeapId;
        UPInt Arena;
    };

    // The heap with id 1 is the global one.
    struct RootHeapDesc : public HeapDesc {
        RootHeapDesc()
            : HeapDesc(0, RootHeap_MinAlign, RootHeap_Granularity, RootHeap_Reserve, RootHeap_Threshold, RootHeap_Limit, 1) { }
    };

    struct HeapInfo {
        HeapDesc Desc;
        MemoryHeap *pParent;
        char *pName;
    };

    struct HeapVisitor {
        virtual ~HeapVisitor() { }
        virtual void Visit(MemoryHeap *, MemoryHeap *) = 0;
    };

    struct LimitHandler {
        LimitHandler() : AllocCount(0) { }
        virtual ~LimitHandler() { }

        virtual bool OnExceedLimit(MemoryHeap *, UPInt) = 0;
        virtual void OnFreeSegment(MemoryHeap *, UPInt) = 0;

        bool IsInsideAlloc() const { return AllocCount > 0; }

        int AllocCount;
    };

    struct HeapTracer {
        virtual ~HeapTracer() { }
        virtual void OnCreateHeap(const MemoryHeap *) = 0;
        virtual void OnDestroyHeap(const MemoryHeap *) = 0;
        virtual void OnAlloc(const MemoryHeap *, UPInt, UPInt, unsigned, const void *) = 0;
        virtual void OnRealloc(const MemoryHeap *, const void *, UPInt, const void *) = 0;
        virtual void OnFree(const MemoryHeap *, const void *) = 0;
    };

    struct RootStats {
        UPInt SysMemFootprint;
        UPInt SysMemUsedSpace;
        UPInt PageMapFootprint;
        UPInt PageMapUsedSpace;
        UPInt BookkeepingFootprint;
        UPInt BookkeepingUsedSpace;
        UPInt DebugInfoFootprint;
        UPInt DebugInfoUsedSpace;
        UPInt UserDebugFootprint;
        UPInt UserDebugUsedSpace;
    };

    typedef List<MemoryHeap, MemoryHeap> ChildListType;

protected:
    virtual ~MemoryHeap() { };

public:
    virtual void CreateArena(UPInt, SysAllocPaged *) = 0;
    virtual void DestroyArena(UPInt) = 0;
    virtual bool ArenaIsEmpty(UPInt) = 0;
    virtual MemoryHeap *CreateHeap(const char *, const HeapDesc &) = 0;
    virtual void SetLimitHandler(LimitHandler *) = 0;
    virtual void SetLimit(UPInt) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void *Alloc(UPInt, const AllocInfo *info = 0) = 0;
    virtual void *Alloc(UPInt, UPInt, const AllocInfo *info = 0) = 0;
    virtual void *Realloc(void *, UPInt) = 0;
    virtual void Free(void *) = 0;
    virtual void *AllocAutoHeap(const void *, UPInt, const AllocInfo *info = 0) = 0;
    virtual void *AllocAutoHeap(const void *, UPInt, UPInt, const AllocInfo *info = 0) = 0;
    virtual MemoryHeap *GetAllocHeap(const void *) = 0;
    virtual UPInt GetUsableSize(const void *) = 0;
    virtual void *AllocSysDirect(UPInt) = 0;
    virtual void FreeSysDirect(void *, UPInt) = 0;
    virtual bool GetStats(StatBag *) = 0;
    virtual UPInt GetFootprint() const = 0;
    virtual UPInt GetTotalFootprint() const = 0;
    virtual UPInt GetUsedSpace() const = 0;
    virtual UPInt GetTotalUsedSpace() const = 0;
    virtual void GetRootStats(RootStats *) = 0;
    virtual void VisitMem(Heap::MemVisitor *, unsigned) = 0;
    virtual void VisitRootSegments(Heap::SegVisitor *) = 0;
    virtual void VisitHeapSegments(Heap::SegVisitor *) const = 0;
    virtual void SetTracer(HeapTracer *) = 0;

protected:
    virtual void destroyItself() = 0;
    virtual void ultimateCheck() = 0;
    virtual void releaseCachedMem() = 0;
    virtual bool dumpMemoryLeaks() = 0;
    virtual void checkIntegrity() const = 0;
    virtual void getUserDebugStats(RootStats *) const = 0;
    MemoryHeap();

public:
    static void InitPT(SysAllocPaged *);
    static void InitMH(SysAlloc *);
    static void CleanUpPT();
    static void CleanUpMH();
    static MemoryHeap *CreateRootHeapPT(const HeapDesc &);
    static MemoryHeap *CreateRootHeapPT();
    static MemoryHeap *CreateRootHeapMH(const HeapDesc &);
    static MemoryHeap *CreateRootHeapMH();
    static bool ReleaseRootHeapPT();
    static bool ReleaseRootHeapMH();

    MemoryHeap *CreateHeap(const char *name, unsigned flags = 0, UPInt minAlign = 16, UPInt granularity = 8 * 1024,
                           UPInt reserve = 8 * 1024, UPInt threshold = ~UPInt(0), UPInt limit = 0, UPInt heapId = 0, UPInt arena = 0) {
        HeapDesc desc(flags, minAlign, granularity, reserve, threshold, limit, heapId, arena);
        return CreateHeap(name, desc);
    }

    void GetHeapInfo(HeapInfo *) const;

    const char *GetName() const { return Info.pName; }
    UPInt GetId() const { return Info.Desc.HeapId; }
    MemoryHeap *GetParentHeap() const { return Info.pParent; }
    unsigned GetFlags() const { return Info.Desc.Flags; }
    UPInt GetGranularity() const { return Info.Desc.Granularity; }
    UPInt GetLimit() const { return Info.Desc.Limit; }
    bool IsThreadSafe() const { return UseLocks; }

    void ReleaseOnFree(void *);
    void AssignToCurrentThread();
    void MemReport(MemItem *, MemReportType);
    void MemReport(StringBuffer &, MemReportType, bool);
    bool DumpMemoryLeaks();
    void UltimateCheck();
    void VisitChildHeaps(HeapVisitor *);
    void LockAndVisit(HeapVisitor *);
    void CheckIntegrity();
    void ReleaseCachedMem();
    int CheckRead(int) const;

protected:
    UPInt SelfSize;
    volatile unsigned RefCount;
    UPInt OwnerThreadId;
    void *pAutoRelease;
    HeapInfo Info;
    List<MemoryHeap, MemoryHeap> ChildHeaps;
    Lock HeapLock;
    bool UseLocks;
    bool TrackDebugInfo;
};

}  // namespace Scaleform
